#!/usr/bin/env python3
"""Build-time dialogue wrap validator for src/scripts.c.

Mirrors the exact 18-column x 3-row word-wrap algorithm in src/dialogue.c and
src/conv_view.c, and fails with a non-zero exit code if any dialogue string
would truncate or overflow, or if any speaker nameplate exceeds 14 characters.
"""

import re
import sys
from pathlib import Path

WIN_W = 20
MAX_ROWS = 3
MAX_SPEAKER_LEN = 14
SUPPORTED_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 .,!?':-&\"/ >*()")

ENTRY_RE = re.compile(
    r'\{\s*"((?:[^"\\]|\\.)*)"\s*,\s*PORTRAIT_[A-Z0-9_]+\s*,\s*"((?:[^"\\]|\\.)*)"\s*\}',
    re.DOTALL,
)


def unescape_c_str(s: str) -> str:
    return (
        s.replace(r'\"', '"')
        .replace(r'\\', '\\')
        .replace(r"\'", "'")
    )


def simulate_wrap(text: str):
    """Exact mirror of draw_page() / draw_conv_dialogue_box()."""
    lines = ["", "", ""]
    line_idx = 0
    col = 1
    pos = 0
    n = len(text)
    truncated_word = False

    while pos < n and line_idx < MAX_ROWS:
        if col == 1:
            while pos < n and text[pos] == " ":
                pos += 1
        if pos >= n:
            break

        wlen = 0
        while pos + wlen < n and text[pos + wlen] != " ":
            wlen += 1

        if col > 1 and col + wlen > WIN_W - 1:
            line_idx += 1
            col = 1
            if line_idx >= MAX_ROWS:
                break

        word = text[pos : pos + wlen]
        avail = (WIN_W - 1) - col
        if wlen > avail:
            truncated_word = True
            lines[line_idx] += word[:avail]
            col += avail
        else:
            lines[line_idx] += word
            col += wlen
        pos += wlen

        if pos < n and text[pos] == " ":
            if col < WIN_W - 1:
                lines[line_idx] += " "
                col += 1
            pos += 1

    # Skip trailing spaces
    while pos < n and text[pos] == " ":
        pos += 1

    overflow = pos < n or truncated_word
    remaining = text[pos:] if pos < n else ""
    return overflow, lines, remaining


def main() -> int:
    scripts_path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("src/scripts.c")
    src = scripts_path.read_text(encoding="utf-8")

    errors = []
    total = 0

    for m in ENTRY_RE.finditer(src):
        total += 1
        lineno = src.count("\n", 0, m.start()) + 1
        speaker = unescape_c_str(m.group(1))
        text = unescape_c_str(m.group(2))

        if len(speaker) > MAX_SPEAKER_LEN:
            errors.append(
                f"{scripts_path}:{lineno}: speaker '{speaker}' ({len(speaker)} chars) "
                f"exceeds {MAX_SPEAKER_LEN}-char nameplate limit"
            )

        bad_chars = sorted({c for c in (speaker + text) if c not in SUPPORTED_CHARS})
        if bad_chars:
            errors.append(
                f"{scripts_path}:{lineno}: unsupported font character(s) {bad_chars!r} in \"{text}\""
            )

        overflow, wrapped, remaining = simulate_wrap(text)
        if overflow:
            preview = " | ".join(r.rstrip() for r in wrapped)
            errors.append(
                f"{scripts_path}:{lineno}: text overflows 18x3 box:\n"
                f"  text:      \"{text}\"\n"
                f"  rendered:  [{preview}]\n"
                f"  truncated: \"{remaining}\""
            )

    if errors:
        print(f"FAIL: {len(errors)} dialogue wrap error(s) in {scripts_path}:", file=sys.stderr)
        for err in errors:
            print(err, file=sys.stderr)
        return 1

    print(f"OK: {total} dialogue pages in {scripts_path} fit within 18x3 box (0 overflows).")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
