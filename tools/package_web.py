#!/usr/bin/env python3
"""Package the Korndy & Mr. Porky: Stick Together web player.

Copies build/stick-together.gbc into web/stick-together.gbc (building with
`make` if missing or when --build is passed) and creates
build/stick-together-web.zip ready for 1-click upload to itch.io.
"""

from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD_DIR = ROOT / "build"
ROM_SRC = BUILD_DIR / "stick-together.gbc"
WEB_DIR = ROOT / "web"
ROM_DST = WEB_DIR / "stick-together.gbc"
ZIP_OUT = BUILD_DIR / "stick-together-web.zip"

REQUIRED_WEB_FILES = [
    "index.html",
    "style.css",
    "player.js",
    "gbc-shell.webp",
    "emulator/binjgb.js",
    "emulator/binjgb.wasm",
]


def build_rom() -> None:
    env = os.environ.copy()
    if "GBDK_HOME" not in env:
        default_gbdk = Path.home() / "gbdk"
        if default_gbdk.exists():
            env["GBDK_HOME"] = str(default_gbdk)
    print(f"Building ROM with make (GBDK_HOME={env.get('GBDK_HOME', 'default')})...")
    subprocess.run(["make"], cwd=ROOT, env=env, check=True)


def package_web(force_build: bool = False) -> Path:
    if force_build or not ROM_SRC.exists():
        build_rom()

    if not ROM_SRC.exists():
        raise FileNotFoundError(f"Expected ROM at {ROM_SRC} after build")

    for rel in REQUIRED_WEB_FILES:
        if not (WEB_DIR / rel).exists():
            raise FileNotFoundError(f"Missing required web player file: web/{rel}")

    shutil.copy2(ROM_SRC, ROM_DST)
    print(f"Copied {ROM_SRC.relative_to(ROOT)} -> {ROM_DST.relative_to(ROOT)} ({ROM_DST.stat().st_size:,} bytes)")

    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    files_to_zip = sorted(
        p for p in WEB_DIR.rglob("*")
        if p.is_file() and p.name != ".DS_Store" and not p.name.startswith(".")
    )

    with zipfile.ZipFile(ZIP_OUT, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=9) as zf:
        for file_path in files_to_zip:
            arcname = file_path.relative_to(WEB_DIR).as_posix()
            zf.write(file_path, arcname)

    print(f"Created {ZIP_OUT.relative_to(ROOT)} ({len(files_to_zip)} files, {ZIP_OUT.stat().st_size:,} bytes)")
    return ZIP_OUT


def main() -> int:
    parser = argparse.ArgumentParser(description="Package Stick Together web player for itch.io / GitHub Pages.")
    parser.add_argument("--build", action="store_true", help="Always run `make` before packaging.")
    args = parser.parse_args()

    try:
        package_web(force_build=args.build)
    except Exception as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
