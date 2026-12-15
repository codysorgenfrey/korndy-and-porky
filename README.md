# Korndy & Mr. Porky: Stick Together

![Korndy & Mr. Porky: Stick Together Box Art](assets/concept-art/box-art-stick-together.png)

A Game Boy Color (`.gbc`) open-world comedy adventure RPG built with **GBDK-2020 (C)**, targeting both emulators and real GBC hardware (CGB color palettes, MBC5 banking, SRAM battery saves).

Explore **Quilvane** and its sterile corporate Dark World flip **Baseline™** as **Korndy** (part human, part corn, fueled by loud heavy-metal music, blinding corniness, and on-demand popping launches) and **Mr. Porky** (an absurdly jacked, completely silent, unkillable pig armed with cardiac-arrest **Porkers**) — no monster-catching or turn-based battles, just sprawling overworld puzzles, dark/grotesque slapstick, set-piece boss fights, and wild plot twists.

## Building & Running

### Prerequisites
- **[GBDK-2020](https://github.com/gbdk-2020/gbdk-2020)** installed at `~/gbdk` (or override with `GBDK_HOME=/path/to/gbdk`)
- A Game Boy Color emulator such as **[SameBoy](https://sameboy.github.io/)** (macOS default for `make run`: `/Applications/SameBoy.app`) or a GBC flashcart for real hardware

### Commands
```bash
# Build build/stick-together.gbc
make

# Clean and rebuild from scratch
make clean && make

# Launch build/stick-together.gbc in SameBoy (macOS)
make run
```

### Controls (Milestone 1 — Burrowen Prototype)
- **D-Pad:** Walk around Burrowen (your partner follows behind you)
- **A:** Interact / talk / advance dialogue
- **SELECT:** Swap lead character between **Korndy** and **Mr. Porky**
- **START:** Start game from the Title Screen

## Documentation

- [Story Bible & Game Design Foundation](docs/story-bible.md)
- [World & Plot Blueprint (8-Region Open World)](docs/world-and-plot.md)
- [Act 1 — Backstory & Burrowen Opening Blueprint](docs/act1-opening.md)

## Repository Structure

```text
assets/
  concept-art/       # Character concept art sheets, turnarounds & box/cartridge art
docs/
  story-bible.md     # Working Story Bible, cast, mechanics & GBC technical notes
  world-and-plot.md  # Modular 8-region open-world blueprint & 4-Act progression
  act1-opening.md    # Finalized Act 1 opening script, Burrowen loop & mechanics
src/                 # GBDK-2020 C source code, tiles, sprites, maps, audio & dialogue
build/               # Compiled .gbc ROM output (build/stick-together.gbc)
Makefile             # GBDK-2020 build & SameBoy launch targets
```

