"use strict";

(function () {
  const ROM_URL = "./stick-together.gbc";
  const CGB_COLOR_CURVE = 2; // Gambatte / Gameboy Online vibrant CGB curve
  const AUDIO_SAMPLE_RATE = 44100;
  const AUDIO_FRAMES = 4096;
  const AUDIO_LATENCY_SEC = 0.1;
  const MAX_UPDATE_SEC = 5 / 60;
  const CPU_TICKS_PER_SECOND = 4194304;
  const EVENT_NEW_FRAME = 1;
  const EVENT_AUDIO_BUFFER_FULL = 2;
  const EVENT_UNTIL_TICKS = 4;
  const DPAD_DEADZONE = 0.2;

  const landingView = document.getElementById("landing-view");
  const playerView = document.getElementById("player-view");
  const btnPlayDemo = document.getElementById("btn-play-demo");
  const btnBackInfo = document.getElementById("btn-back-info");

  const canvas = document.getElementById("screen");
  const screenFrame = document.getElementById("screen-frame");
  const statusOverlay = document.getElementById("status-overlay");
  const powerLed = document.getElementById("power-led");
  const btnSound = document.getElementById("btn-sound");
  const btnReset = document.getElementById("btn-reset");
  const dpadEl = document.getElementById("dpad");

  const dpadArrows = {
    up: document.getElementById("dpad-up"),
    down: document.getElementById("dpad-down"),
    left: document.getElementById("dpad-left"),
    right: document.getElementById("dpad-right"),
  };

  function makeWasmBuffer(module, ptr, size) {
    return new Uint8Array(module.HEAP8.buffer, ptr, size);
  }

  let sharedAudioCtx = null;

  function ensureSharedAudioContext() {
    if (!sharedAudioCtx) {
      const AudioCtx = window.AudioContext || window.webkitAudioContext;
      if (!AudioCtx) return null;
      sharedAudioCtx = new AudioCtx();
    }
    if (sharedAudioCtx.state === "suspended") {
      sharedAudioCtx.resume().catch(() => {});
    }
    return sharedAudioCtx;
  }

  class WebAudioOut {
    constructor(module, emuPtr) {
      this.module = module;
      this.buffer = makeWasmBuffer(
        module,
        module._get_audio_buffer_ptr(emuPtr),
        module._get_audio_buffer_capacity(emuPtr)
      );
      this.ctx = null;
      this.gainNode = null;
      this.muted = true;
      this.startSec = 0;
    }

    ensureContext() {
      const ctx = ensureSharedAudioContext();
      if (!ctx) return false;
      if (this.ctx !== ctx || !this.gainNode) {
        this.ctx = ctx;
        this.gainNode = this.ctx.createGain();
        this.gainNode.gain.value = this.muted ? 0 : 0.55;
        this.gainNode.connect(this.ctx.destination);
      }
      return true;
    }

    setMuted(muted) {
      this.muted = muted;
      if (!muted) {
        this.ensureContext();
        this.startSec = 0;
      }
      if (this.gainNode && this.ctx) {
        this.gainNode.gain.setValueAtTime(muted ? 0 : 0.55, this.ctx.currentTime);
      }
    }

    pushBuffer() {
      if (this.muted || !this.ctx || this.ctx.state !== "running") return;
      const nowSec = this.ctx.currentTime;
      const nowPlusLatency = nowSec + AUDIO_LATENCY_SEC;
      this.startSec = this.startSec || nowPlusLatency;

      if (this.startSec >= nowSec) {
        const audioBuf = this.ctx.createBuffer(2, AUDIO_FRAMES, AUDIO_SAMPLE_RATE);
        const ch0 = audioBuf.getChannelData(0);
        const ch1 = audioBuf.getChannelData(1);
        for (let i = 0; i < AUDIO_FRAMES; i++) {
          ch0[i] = (this.buffer[2 * i] - 128) / 128;
          ch1[i] = (this.buffer[2 * i + 1] - 128) / 128;
        }
        const src = this.ctx.createBufferSource();
        src.buffer = audioBuf;
        src.connect(this.gainNode);
        src.start(this.startSec);
        this.startSec += AUDIO_FRAMES / AUDIO_SAMPLE_RATE;
      } else {
        this.startSec = nowPlusLatency;
      }
    }

    destroy() {
      if (this.gainNode) {
        try { this.gainNode.disconnect(); } catch (_) {}
        this.gainNode = null;
      }
      this.ctx = null;
      this.buffer = null;
    }
  }

  class GbcPlayer {
    constructor(module, romBuffer) {
      this.module = module;
      this.romBuffer = romBuffer;
      this.ctx2d = canvas.getContext("2d", { alpha: false });
      this.imageData = this.ctx2d.createImageData(canvas.width, canvas.height);
      this.emuPtr = 0;
      this.romPtr = 0;
      this.joypadPtr = 0;
      this.frameBuf = null;
      this.audio = null;
      this.rafId = null;
      this.paused = false;
      this.lastRafSec = 0;
      this.leftoverTicks = 0;
      this.frameCount = 0;
      this.soundUnlocked = false;
      this.userMuted = false;

      this.joyState = {
        up: false,
        down: false,
        left: false,
        right: false,
        a: false,
        b: false,
        start: false,
        select: false,
      };

      this.initEmulator();
      this.startLoop();
    }

    initEmulator() {
      const size = (this.romBuffer.byteLength + 0x7fff) & ~0x7fff;
      this.romPtr = this.module._malloc(size);
      makeWasmBuffer(this.module, this.romPtr, size)
        .fill(0)
        .set(new Uint8Array(this.romBuffer));

      this.emuPtr = this.module._emulator_new_simple(
        this.romPtr,
        size,
        AUDIO_SAMPLE_RATE,
        AUDIO_FRAMES,
        CGB_COLOR_CURVE
      );
      if (this.emuPtr === 0) {
        throw new Error("Failed to initialize GBC emulator with ROM.");
      }

      this.joypadPtr = this.module._joypad_new();
      this.module._emulator_set_default_joypad_callback(this.emuPtr, this.joypadPtr);

      this.frameBuf = makeWasmBuffer(
        this.module,
        this.module._get_frame_buffer_ptr(this.emuPtr),
        this.module._get_frame_buffer_size(this.emuPtr)
      );
      this.audio = new WebAudioOut(this.module, this.emuPtr);
      if (this.soundUnlocked && !this.userMuted) {
        this.audio.setMuted(false);
      }
      this.lastRafSec = 0;
      this.leftoverTicks = 0;
    }

    reset() {
      this.releaseAllButtons();
      if (this.audio) {
        this.audio.destroy();
        this.audio = null;
      }
      if (this.emuPtr) {
        this.module._emulator_delete(this.emuPtr);
        this.emuPtr = 0;
      }
      if (this.joypadPtr) {
        this.module._joypad_delete(this.joypadPtr);
        this.joypadPtr = 0;
      }
      if (this.romPtr) {
        this.module._free(this.romPtr);
        this.romPtr = 0;
      }
      this.initEmulator();
    }

    unlockSoundOnFirstInteraction() {
      if (this.soundUnlocked) return;
      this.soundUnlocked = true;
      if (!this.userMuted && this.audio) {
        this.audio.setMuted(false);
        updateSoundButton(true);
      }
    }

    toggleSound() {
      this.soundUnlocked = true;
      this.userMuted = !this.userMuted;
      if (this.audio) {
        this.audio.setMuted(this.userMuted);
      }
      updateSoundButton(!this.userMuted);
    }

    setButton(name, pressed) {
      if (!this.emuPtr || !(name in this.joyState)) return;
      const value = Boolean(pressed);
      this.joyState[name] = value;

      switch (name) {
        case "up":     this.module._set_joyp_up(this.emuPtr, value); break;
        case "down":   this.module._set_joyp_down(this.emuPtr, value); break;
        case "left":   this.module._set_joyp_left(this.emuPtr, value); break;
        case "right":  this.module._set_joyp_right(this.emuPtr, value); break;
        case "a":      this.module._set_joyp_A(this.emuPtr, value); break;
        case "b":      this.module._set_joyp_B(this.emuPtr, value); break;
        case "start":  this.module._set_joyp_start(this.emuPtr, value); break;
        case "select": this.module._set_joyp_select(this.emuPtr, value); break;
      }

      if (name in dpadArrows && dpadArrows[name]) {
        dpadArrows[name].classList.toggle("active", value);
      }
    }

    releaseAllButtons() {
      for (const name of Object.keys(this.joyState)) {
        if (this.joyState[name]) {
          this.setButton(name, false);
        }
      }
    }

    runUntil(targetTicks) {
      while (true) {
        const event = this.module._emulator_run_until_f64(this.emuPtr, targetTicks);
        if (event & EVENT_NEW_FRAME) {
          this.imageData.data.set(this.frameBuf);
          this.ctx2d.putImageData(this.imageData, 0, 0);
          this.frameCount++;
        }
        if (event & EVENT_AUDIO_BUFFER_FULL) {
          this.audio.pushBuffer();
        }
        if (event & EVENT_UNTIL_TICKS) {
          break;
        }
      }
    }

    pause() {
      if (this.paused) return;
      this.paused = true;
      this.releaseAllButtons();
      if (this.rafId !== null) {
        cancelAnimationFrame(this.rafId);
        this.rafId = null;
      }
      if (this.audio && this.audio.ctx && this.audio.ctx.state === "running") {
        this.audio.ctx.suspend().catch(() => {});
      }
    }

    resume() {
      if (!this.paused) return;
      this.paused = false;
      this.lastRafSec = 0;
      this.leftoverTicks = 0;
      if (this.audio && !this.userMuted && this.soundUnlocked) {
        this.audio.setMuted(false);
      }
      this.startLoop();
    }

    startLoop() {
      if (this.rafId !== null) return;
      const tick = (nowMs) => {
        if (this.paused) {
          this.rafId = null;
          return;
        }
        this.rafId = requestAnimationFrame(tick);
        if (!this.emuPtr) return;

        const nowSec = nowMs / 1000;
        const deltaSec = Math.max(nowSec - (this.lastRafSec || nowSec), 0);
        const deltaTicks = Math.min(deltaSec, MAX_UPDATE_SEC) * CPU_TICKS_PER_SECOND;
        const currentTicks = this.module._emulator_get_ticks_f64(this.emuPtr);
        const runUntilTicks = currentTicks + deltaTicks - this.leftoverTicks;

        this.runUntil(runUntilTicks);

        this.leftoverTicks = (this.module._emulator_get_ticks_f64(this.emuPtr) - runUntilTicks) | 0;
        this.lastRafSec = nowSec;
      };
      this.rafId = requestAnimationFrame(tick);
    }
  }

  function updateSoundButton(isOn) {
    btnSound.setAttribute("aria-pressed", String(isOn));
    btnSound.querySelector(".tool-icon").textContent = isOn ? "\uD83D\uDD0A" : "\uD83D\uDD07";
    btnSound.querySelector(".tool-label").textContent = isOn ? "Sound: On" : "Sound: Off";
  }

  const KEY_MAP = {
    ArrowUp: "up",
    KeyW: "up",
    ArrowDown: "down",
    KeyS: "down",
    ArrowLeft: "left",
    KeyA: "left",
    ArrowRight: "right",
    KeyD: "right",
    KeyZ: "a",
    KeyJ: "a",
    KeyX: "b",
    KeyK: "b",
    Enter: "start",
    ShiftLeft: "select",
    ShiftRight: "select",
  };

  function bindInputs(player) {
    // Keyboard controls (only active while player view is visible)
    window.addEventListener("keydown", (event) => {
      if (playerView.classList.contains("hidden") || player.paused) return;
      const joy = KEY_MAP[event.code];
      if (!joy) return;
      player.unlockSoundOnFirstInteraction();
      player.setButton(joy, true);
      const btn = document.querySelector(`[data-joy="${joy}"]`);
      if (btn) btn.classList.add("pressed");
      event.preventDefault();
    });

    window.addEventListener("keyup", (event) => {
      if (playerView.classList.contains("hidden")) return;
      const joy = KEY_MAP[event.code];
      if (!joy) return;
      player.setButton(joy, false);
      const btn = document.querySelector(`[data-joy="${joy}"]`);
      if (btn) btn.classList.remove("pressed");
      event.preventDefault();
    });

    window.addEventListener("blur", () => {
      player.releaseAllButtons();
      document.querySelectorAll(".pressed").forEach((el) => el.classList.remove("pressed"));
    });

    // Action & meta buttons (Pointer Events handle both touch & mouse cleanly with multi-touch)
    document.querySelectorAll("[data-joy]").forEach((btn) => {
      const joy = btn.getAttribute("data-joy");
      const activePointers = new Set();

      const press = (e) => {
        e.preventDefault();
        player.unlockSoundOnFirstInteraction();
        activePointers.add(e.pointerId);
        if (btn.setPointerCapture) {
          try { btn.setPointerCapture(e.pointerId); } catch (_) {}
        }
        btn.classList.add("pressed");
        player.setButton(joy, true);
      };

      const release = (e) => {
        if (!activePointers.has(e.pointerId)) return;
        e.preventDefault();
        activePointers.delete(e.pointerId);
        if (activePointers.size === 0) {
          btn.classList.remove("pressed");
          player.setButton(joy, false);
        }
      };

      btn.addEventListener("pointerdown", press);
      btn.addEventListener("pointerup", release);
      btn.addEventListener("pointercancel", release);
    });

    // Multi-touch slideable D-Pad
    let dpadPointerId = null;

    const updateDpadFromPoint = (clientX, clientY) => {
      const rect = dpadEl.getBoundingClientRect();
      const nx = (2 * (clientX - rect.left)) / rect.width - 1;
      const ny = (2 * (clientY - rect.top)) / rect.height - 1;

      const left = nx < -DPAD_DEADZONE && Math.abs(nx) >= Math.abs(ny) * 0.55;
      const right = nx > DPAD_DEADZONE && Math.abs(nx) >= Math.abs(ny) * 0.55;
      const up = ny < -DPAD_DEADZONE && Math.abs(ny) >= Math.abs(nx) * 0.55;
      const down = ny > DPAD_DEADZONE && Math.abs(ny) >= Math.abs(nx) * 0.55;

      player.setButton("left", left);
      player.setButton("right", right);
      player.setButton("up", up);
      player.setButton("down", down);
    };

    const clearDpad = () => {
      dpadPointerId = null;
      player.setButton("left", false);
      player.setButton("right", false);
      player.setButton("up", false);
      player.setButton("down", false);
    };

    dpadEl.addEventListener("pointerdown", (e) => {
      e.preventDefault();
      player.unlockSoundOnFirstInteraction();
      dpadPointerId = e.pointerId;
      if (dpadEl.setPointerCapture) {
        try { dpadEl.setPointerCapture(e.pointerId); } catch (_) {}
      }
      updateDpadFromPoint(e.clientX, e.clientY);
    });

    dpadEl.addEventListener("pointermove", (e) => {
      if (e.pointerId !== dpadPointerId) return;
      e.preventDefault();
      updateDpadFromPoint(e.clientX, e.clientY);
    });

    dpadEl.addEventListener("pointerup", (e) => {
      if (e.pointerId !== dpadPointerId) return;
      e.preventDefault();
      clearDpad();
    });

    dpadEl.addEventListener("pointercancel", (e) => {
      if (e.pointerId !== dpadPointerId) return;
      clearDpad();
    });

    // Toolbar buttons
    btnSound.addEventListener("click", () => {
      player.toggleSound();
      canvas.focus();
    });

    btnReset.addEventListener("click", () => {
      player.unlockSoundOnFirstInteraction();
      player.reset();
      canvas.focus();
    });
  }

  let playerInstance = null;
  let bootPromise = null;

  async function ensurePlayerBooted() {
    if (playerInstance) return playerInstance;
    if (bootPromise) return bootPromise;

    screenFrame.dataset.status = "loading";
    statusOverlay.textContent = "Loading cartridge\u2026";
    statusOverlay.classList.remove("hidden");

    bootPromise = (async () => {
      try {
        const [module, romResp] = await Promise.all([
          Binjgb({ locateFile: (path) => "./emulator/" + path }),
          fetch(ROM_URL),
        ]);

        if (!romResp.ok) {
          throw new Error(`Could not load ROM (${romResp.status})`);
        }

        const romBuffer = await romResp.arrayBuffer();
        const player = new GbcPlayer(module, romBuffer);
        bindInputs(player);

        powerLed.classList.add("on");
        statusOverlay.classList.add("hidden");
        screenFrame.dataset.status = "running";
        playerInstance = player;
        window.__stickTogetherPlayer = player;
        return player;
      } catch (err) {
        console.error("Failed to boot Stick Together web player:", err);
        statusOverlay.textContent = "Error loading cartridge: " + err.message;
        screenFrame.dataset.status = "error";
        bootPromise = null;
        throw err;
      }
    })();

    return bootPromise;
  }

  function showPlayerView() {
    ensureSharedAudioContext();
    landingView.classList.add("hidden");
    playerView.classList.remove("hidden");
    window.scrollTo({ top: 0, behavior: "instant" });

    ensurePlayerBooted()
      .then((player) => {
        player.unlockSoundOnFirstInteraction();
        player.resume();
        canvas.focus();
      })
      .catch(() => {});
  }

  function showLandingView() {
    if (playerInstance) {
      playerInstance.pause();
    }
    playerView.classList.add("hidden");
    landingView.classList.remove("hidden");
    window.scrollTo({ top: 0, behavior: "instant" });
  }

  btnPlayDemo.addEventListener("click", showPlayerView);
  btnBackInfo.addEventListener("click", showLandingView);
})();
