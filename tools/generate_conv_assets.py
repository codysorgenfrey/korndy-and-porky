#!/usr/bin/env python3
"""
Generate Game Boy Color 56x56 multi-palette perspective conversation art
and stage tiles for Korndy & Mr. Porky: Stick Together.

Outputs:
  - assets/conv/conv_stage.png        (64x16 = 16 stage/platform tiles)
  - assets/conv/conv_korndy_back.png  (56x56 = 49 tiles, 7x7)
  - assets/conv/conv_porky_back.png   (56x56 = 49 tiles, 7x7)
  - assets/conv/conv_pillowhead.png   (56x56 = 49 tiles, 7x7)
  - assets/conv/conv_tv.png           (56x56 = 49 tiles, 7x7)
  - assets/conv/conv_hedgehog.png     (56x56 = 49 tiles, 7x7)
  - src/conv_art_meta.h               (RGB555 palettes & 7x7 tile attribute maps)

Optionally pass --preview to save 4x full 160x144 GBC screen previews to /tmp/.
"""

import os
import sys
from collections import deque
from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CONV_DIR = os.path.join(ROOT, "assets", "conv")

# Grayscale 4-color PNG palette so png2asset maps indices 0..3 deterministically
GRAY_PAL = [255, 255, 255, 170, 170, 170, 85, 85, 85, 0, 0, 0] + [0] * (252 * 3)


def rgb555_to_888(r5, g5, b5):
    return (r5 * 255 // 31, g5 * 255 // 31, b5 * 255 // 31)


def pal555_to_888(pal555):
    return [rgb555_to_888(*c) for c in pal555]


# --- CGB Palettes (RGB555 tuples) ---
# Color 0 of stage & characters is bright warm-cream RGB(31,31,29) matching PAL_UI
BG0 = (31, 31, 29)

PAL_UI_555 = [
    (31, 31, 29), (24, 21, 15), (7, 13, 24), (2, 2, 5),
]
PAL_STAGE_555 = [
    BG0, (25, 30, 21), (17, 25, 13), (10, 17, 8),
]

PAL_KORNDY_555 = [
    [BG0, (31, 27, 6),  (23, 15, 4),  (4, 2, 2)],   # Pal 2: golden corn cob, blonde hair, corn suit
    [BG0, (31, 23, 17), (23, 15, 4),  (4, 2, 2)],   # Pal 3: unused backup
]

PAL_PORKY_555 = [
    [BG0, (31, 22, 20), (24, 13, 13), (4, 2, 2)],   # Pal 2: muscular pink back & ears
    [BG0, (16, 16, 12), (9, 9, 6),    (3, 2, 2)],   # Pal 3: dark olive cargo joggers
]

PAL_PILLOWHEAD_555 = [
    [BG0,          (31, 20, 5),  (27, 9, 3),   (4, 2, 2)],   # Pal 4: orange-gold head + burnt-orange edge/blush
    [BG0,          (20, 25, 31), (11, 16, 27), (3, 2, 4)],   # Pal 5: cozy sky-blue oversized shirt
    [(20, 25, 31), (28, 19, 12), (13, 9, 8),   (4, 2, 2)],   # Pal 6: sky-blue shirt bg + warm tan coffee cup + dark lid
]

PAL_TV_555 = [
    [BG0,          (21, 21, 23), (10, 11, 14), (3, 3, 4)],  # Pal 4: retro CRT bezel & cabinet
    [(31, 27, 28), (31, 21, 23), (28, 11, 15), (5, 2, 3)],  # Pal 5: glowing screen + pink pillow GF
    [BG0,          (29, 24, 10), (17, 10, 5),  (4, 2, 2)],  # Pal 6: knobs, LED & wood stand
]

PAL_HEDGEHOG_555 = [
    [BG0, (24, 18, 10), (13, 8, 4),   (4, 2, 2)],   # Pal 4: spiky dark-brown quills + tan tips
    [BG0, (30, 24, 17), (24, 13, 9),  (4, 2, 2)],   # Pal 5: cream face, rosy blush & paws
    [BG0, (24, 18, 10), (13, 8, 4),   (4, 2, 2)],   # Pal 6: unused mirror
]


def make_indexed_img(w, h):
    img = Image.new("P", (w, h), 0)
    img.putpalette(GRAY_PAL)
    return img


def remove_bg_flood(im_rgb, tol=28, seeds=None):
    """Flood-fill remove uniform concept-art background from borders -> RGBA."""
    rgba = im_rgb.convert("RGBA")
    w, h = rgba.size
    px = rgba.load()

    if seeds is None:
        seeds = [(0, 0), (w - 1, 0), (0, h - 1), (w - 1, h - 1),
                 (w // 2, 0), (0, h // 2), (w - 1, h // 2)]

    # Reference bg color from top-left / top-right corners
    ref = px[0, 0][:3]
    visited = [[False] * w for _ in range(h)]
    q = deque()

    def close(c1, c2):
        return (abs(c1[0] - c2[0]) <= tol and
                abs(c1[1] - c2[1]) <= tol and
                abs(c1[2] - c2[2]) <= tol)

    for sx, sy in seeds:
        if 0 <= sx < w and 0 <= sy < h and not visited[sy][sx]:
            if close(px[sx, sy][:3], ref):
                visited[sy][sx] = True
                q.append((sx, sy))

    while q:
        x, y = q.popleft()
        px[x, y] = (0, 0, 0, 0)
        for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if 0 <= nx < w and 0 <= ny < h and not visited[ny][nx]:
                if close(px[nx, ny][:3], ref):
                    visited[ny][nx] = True
                    q.append((nx, ny))
    return rgba


def fit_to_canvas(rgba, size=56, align_bottom=True, pad=1, scale_override=None):
    """Crop tight to alpha bbox and downsample cleanly onto size x size RGBA."""
    bbox = rgba.getbbox()
    if bbox:
        rgba = rgba.crop(bbox)
    w, h = rgba.size
    avail = size - pad * 2
    scale = scale_override if scale_override else min(avail / w, avail / h)
    nw = max(1, int(round(w * scale)))
    nh = max(1, int(round(h * scale)))
    if nw > size:
        nw = size
    if nh > size:
        nh = size

    # Preserve crisp dark outlines by downsampling RGB premultiplied over white
    # and alpha separately
    resized = rgba.resize((nw, nh), Image.LANCZOS)
    canvas = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    ox = (size - nw) // 2
    oy = (size - nh) if align_bottom else (size - nh) // 2
    canvas.paste(resized, (ox, oy))
    return canvas


def color_dist2(c1, c2):
    # Perceptually weighted RGB distance
    dr = c1[0] - c2[0]
    dg = c1[1] - c2[1]
    db = c1[2] - c2[2]
    return dr * dr * 3 + dg * dg * 4 + db * db * 2


def quantize_multipal(canvas_rgba, pals_555, base_pal_idx, alpha_thresh=110,
                      ink_luma=95, pal_selector=None, allow_interior_bg=False):
    """
    Quantize a 56x56 RGBA image into a 7x7 tile grid.
    pal_selector(tx, ty) -> optional fixed palette index (0..len-1), or None for auto.
    """
    pals_888 = [pal555_to_888(p) for p in pals_555]
    px = canvas_rgba.load()
    out = make_indexed_img(56, 56)
    opx = out.load()
    tile_pals = []

    for ty in range(7):
        for tx in range(7):
            forced = pal_selector(tx, ty) if pal_selector else None
            candidates = [forced] if forced is not None else list(range(len(pals_888)))
            best_p = candidates[0]
            best_err = 10**18
            best_grid = None

            for pi in candidates:
                pal = pals_888[pi]
                err = 0
                grid = []
                for dy in range(8):
                    row = []
                    for dx in range(8):
                        r, g, b, a = px[tx * 8 + dx, ty * 8 + dy]
                        if a < alpha_thresh:
                            row.append(0)
                            continue
                        luma = (r * 3 + g * 4 + b) // 8
                        if luma < ink_luma:
                            row.append(3)
                            err += color_dist2((r, g, b), pal[3]) // 2
                            continue
                        best_ci = 1
                        best_cd = 10**18
                        for ci in (1, 2, 3):
                            d = color_dist2((r, g, b), pal[ci])
                            if d < best_cd:
                                best_cd = d
                                best_ci = ci
                        if allow_interior_bg:
                            d0 = color_dist2((r, g, b), pal[0])
                            if d0 + 1800 < best_cd and luma > 240:
                                best_ci = 0
                                best_cd = d0
                        row.append(best_ci)
                        err += best_cd
                    grid.append(row)

                if err < best_err:
                    best_err = err
                    best_p = pi
                    best_grid = grid

            tile_pals.append(base_pal_idx + best_p)
            for dy in range(8):
                for dx in range(8):
                    opx[tx * 8 + dx, ty * 8 + dy] = best_grid[dy][dx]

    # Cleanup isolated 1-pixel specks on background
    for y in range(1, 55):
        for x in range(1, 55):
            if opx[x, y] != 0:
                nbrs = sum(1 for nx, ny in ((x-1, y), (x+1, y), (x, y-1), (x, y+1))
                           if opx[nx, ny] != 0)
                if nbrs == 0:
                    opx[x, y] = 0

    return out, tile_pals


def build_korndy_back():
    im = Image.open(os.path.join(ROOT, "assets", "concept-art", "korndy.png"))
    kw, kh = im.size
    crop = im.crop((int(kw * 0.255), int(kh * 0.505), int(kw * 0.365), int(kh * 0.775)))
    rgba = remove_bg_flood(crop, tol=30)
    canvas = fit_to_canvas(rgba, size=56, align_bottom=True, pad=0)
    return quantize_multipal(canvas, PAL_KORNDY_555, base_pal_idx=2,
                             ink_luma=112, pal_selector=lambda tx, ty: 0)


def build_porky_back():
    im = Image.open(os.path.join(ROOT, "assets", "concept-art", "mr-porky.png"))
    mw, mh = im.size
    crop = im.crop((int(mw * 0.320), int(mh * 0.025), int(mw * 0.545), int(mh * 0.445)))
    rgba = remove_bg_flood(crop, tol=28)
    canvas = fit_to_canvas(rgba, size=56, align_bottom=True, pad=0)
    def sel(tx, ty):
        if ty < 5:
            return 0
        if tx in (2, 3, 4):
            return 1
        return 0
    return quantize_multipal(canvas, PAL_PORKY_555, base_pal_idx=2,
                             ink_luma=98, pal_selector=sel)


def build_pillowhead():
    im = Image.open(os.path.join(ROOT, "assets", "concept-art", "pillowhead.png"))
    pw, ph = im.size
    crop = im.crop((int(pw * 0.108), int(ph * 0.096), int(pw * 0.246), int(ph * 0.412)))
    draw = ImageDraw.Draw(crop)
    cw, ch = crop.size
    bg = crop.getpixel((cw - 1, 0))
    # Cleanly remove any adjacent text fragments in corners
    draw.rectangle((0, 0, int(cw * 0.85), int(ch * 0.055)), fill=bg)
    draw.rectangle((0, int(ch * 0.88), int(cw * 0.18), ch), fill=bg)
    rgba = remove_bg_flood(crop, tol=36)
    canvas = fit_to_canvas(rgba, size=56, align_bottom=True, pad=0)

    def sel(tx, ty):
        if ty <= 2:
            return 0  # Pal 4: orange triangle head
        if ty == 3:
            return 1  # Pal 5: sky-blue shirt (chin sits right at row 2/3 boundary!)
        if ty == 4 and tx == 2:
            return 2  # Pal 6: coffee cup seamlessly over sky-blue shirt!
        return 1      # Pal 5: sky-blue oversized shirt

    # Fit Pillowhead slightly more compact (pad=2, shifted up 3px) so his orange chin aligns cleanly on y=24!
    canvas = fit_to_canvas(rgba, size=56, align_bottom=True, pad=1)
    # Shift canvas up by 3px so triangle base sits cleanly on row 2/3 boundary (y=24)
    shifted = Image.new("RGBA", (56, 56), (0, 0, 0, 0))
    shifted.paste(canvas, (0, -3))
    img, attrs = quantize_multipal(shifted, PAL_PILLOWHEAD_555, base_pal_idx=4,
                                   ink_luma=105, pal_selector=sel, allow_interior_bg=False)
    # In coffee-cup tile (tx=2, ty=4), map blue shirt pixels to color 0 (sky-blue bg in Pal 6!)
    spx = shifted.load()
    opx = img.load()
    for dy in range(8):
        for dx in range(8):
            r, g, b, a = spx[16 + dx, 32 + dy]
            if a >= 110 and b > r + 15:
                opx[16 + dx, 32 + dy] = 0
    return img, attrs


def build_tv():
    """
    Crisp 56x56 retro CRT TV (Pal 4 cabinet, Pal 6 knobs/crate) displaying
    canon Pink Triangular Pillow Girlfriend (Pal 5 glowing pink screen).
    """
    out = make_indexed_img(56, 56)
    opx = out.load()

    tile_pals = [4] * 49
    for ty in range(2, 5):
        for tx in range(1, 5):
            tile_pals[ty * 7 + tx] = 5
        tile_pals[ty * 7 + 5] = 6
    for tx in range(1, 6):
        tile_pals[6 * 7 + tx] = 6

    def rect(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                opx[x, y] = c

    # 1. Bunny-ear antennas (Pal 4)
    for i in range(10):
        opx[14 + i, 2 + i] = 3
        opx[15 + i, 2 + i] = 1
        opx[41 - i, 2 + i] = 3
        opx[40 - i, 2 + i] = 1
    rect(12, 1, 15, 3, 3)
    opx[13, 2] = 1
    rect(40, 1, 43, 3, 3)
    opx[42, 2] = 1
    rect(22, 10, 33, 12, 3)
    rect(23, 11, 32, 11, 2)

    # 2. Retro CRT Cabinet (x=4..51, y=12..47, Pal 4)
    rect(4, 12, 51, 47, 3)
    rect(5, 13, 50, 46, 2)
    rect(6, 13, 49, 14, 1)
    rect(5, 14, 6, 45, 1)
    for cx, cy in ((4, 12), (51, 12), (4, 47), (51, 47)):
        opx[cx, cy] = 0

    # 3. Screen recess border + glowing pale-pink CRT screen (x=8..39, y=16..39, Pal 5)
    rect(7, 15, 40, 40, 3)
    rect(8, 16, 39, 39, 0)

    # 4. Crisp Pink Triangular Pillow Girlfriend inside screen (Pal 5):
    for y in range(18, 36):
        t = (y - 18) / 17.0
        lx = int(round(22 - 10.5 * t))
        rx = int(round(22 + 12.5 * t))
        for x in range(lx, rx + 1):
            if x == lx or x == rx or y == 18 or y == 35:
                opx[x, y] = 3
            elif x >= rx - 2 or x <= lx + 1:
                opx[x, y] = 2
            else:
                opx[x, y] = 1
    opx[21, 18] = 3
    opx[22, 18] = 3
    opx[23, 18] = 3

    # Cute curved happy eyes (^ ^) with tiny lashes
    for ex, ey in ((16, 28), (17, 27), (18, 27), (19, 28), (15, 27)):
        opx[ex, ey] = 3
    for ex, ey in ((25, 28), (26, 27), (27, 27), (28, 28), (29, 27)):
        opx[ex, ey] = 3

    # Rosy blush cheeks + happy smile
    rect(14, 30, 16, 31, 2)
    rect(28, 30, 30, 31, 2)
    opx[21, 30] = 3
    opx[22, 31] = 3
    opx[23, 30] = 3

    # Cozy rose-pink sweater at bottom of screen
    rect(13, 36, 33, 39, 2)
    for y in range(36, 40):
        opx[12, y] = 3
        opx[34, y] = 3
    rect(18, 36, 27, 36, 3)

    # Subtle CRT glass glare + tiny floating heart
    opx[10, 18] = 1
    opx[11, 18] = 1
    opx[10, 19] = 1
    for hx, hy in ((33, 19), (35, 19), (33, 20), (34, 20), (35, 20), (34, 21)):
        opx[hx, hy] = 2

    # 5. Right control strip (x=41..47, y=16..39, Pal 6)
    rect(41, 16, 47, 39, 3)
    rect(42, 17, 46, 38, 2)
    rect(43, 19, 45, 21, 3)
    opx[44, 20] = 1
    rect(43, 24, 45, 26, 3)
    opx[44, 25] = 1
    for y in (30, 32, 34):
        rect(42, y, 46, y, 3)
    rect(43, 36, 45, 37, 1)

    # 6. Cozy wooden crate stand (x=8..47, y=48..55, Pal 6)
    rect(8, 48, 47, 55, 3)
    rect(9, 49, 46, 54, 2)
    rect(9, 49, 46, 50, 1)
    rect(9, 52, 46, 52, 3)
    for px_x in (17, 27, 38):
        opx[px_x, 50] = 3
        opx[px_x, 53] = 3

    return out, tile_pals


def build_hedgehog():
    im = Image.open(os.path.join(ROOT, "assets", "concept-art", "korndy.png"))
    kw, kh = im.size
    crop = im.crop((int(kw * 0.625), int(kh * 0.818), int(kw * 0.702), int(kh * 0.935)))
    rgba = remove_bg_flood(crop, tol=28)
    canvas = fit_to_canvas(rgba, size=56, align_bottom=True, pad=4)

    def sel(tx, ty):
        if tx >= 3 and ty >= 3:
            return 1  # Pal 5: cream face, rosy blush & paws
        return 0      # Pal 4: spiky dark-brown quills

    return quantize_multipal(canvas, PAL_HEDGEHOG_555, base_pal_idx=4,
                             ink_luma=105, pal_selector=sel, allow_interior_bg=False)


def build_stage_tiles():
    """
    Build 16 stage tiles (64x16 PNG) in Pal 1 (PAL_STAGE_555):
      0: Solid bright warm-cream backdrop (color 0)
      1: Subtle dotted horizon line
      2..10: 9x1 (72x8) sleek shaded ground platform ellipse directly beneath the NPC!
    """
    img = make_indexed_img(64, 16)
    px = img.load()

    for x in range(8):
        px[8 + x, 6] = 1
        px[8 + x, 7] = 2 if (x & 1) == 0 else 1

    ew, eh = 72, 8
    cx, cy = (ew - 1) / 2.0, (eh - 1) / 2.0
    rx, ry = 35.0, 3.6
    for y in range(eh):
        for x in range(ew):
            nx = (x - cx) / rx
            ny = (y - cy) / ry
            d2 = nx * nx + ny * ny
            if d2 > 1.0:
                c = 0
            elif d2 > 0.76:
                c = 3
            elif ny < -0.10 and d2 < 0.58:
                c = 1
            else:
                c = 2
            tile_idx = 2 + (x // 8)
            tx = tile_idx % 8
            ty = tile_idx // 8
            px[tx * 8 + (x % 8), ty * 8 + y] = c

    return img


def write_meta_header(attrs):
    lines = [
        "#ifndef CONV_ART_META_H",
        "#define CONV_ART_META_H",
        "",
        "#include <gb/gb.h>",
        "#include <gb/cgb.h>",
        "#include <stdint.h>",
        "",
        "/* Auto-generated by tools/generate_conv_assets.py — do not edit by hand */",
        "",
    ]

    def emit_pal(name, pal_list):
        flat = []
        for p in pal_list:
            for r, g, b in p:
                flat.append(f"RGB({r}, {g}, {b})")
        lines.append(f"static const palette_color_t {name}[{len(flat)}] = {{")
        for i in range(0, len(flat), 4):
            lines.append("    " + ", ".join(flat[i:i+4]) + ",")
        lines.append("};")
        lines.append("")

    emit_pal("conv_pal_stage", [PAL_STAGE_555])
    emit_pal("conv_pal_korndy", PAL_KORNDY_555)
    emit_pal("conv_pal_porky", PAL_PORKY_555)
    emit_pal("conv_pal_pillowhead", PAL_PILLOWHEAD_555)
    emit_pal("conv_pal_tv", PAL_TV_555)
    emit_pal("conv_pal_hedgehog", PAL_HEDGEHOG_555)

    for name, arr in attrs.items():
        lines.append(f"static const uint8_t {name}[49] = {{")
        for r in range(7):
            row = ", ".join(f"(BKGF_BANK1 | {v}U)" for v in arr[r * 7:(r + 1) * 7])
            lines.append(f"    {row},")
        lines.append("};")
        lines.append("")

    lines.append("#endif")
    out_path = os.path.join(ROOT, "src", "conv_art_meta.h")
    with open(out_path, "w") as f:
        f.write("\n".join(lines) + "\n")
    print(f"Wrote {out_path}")


def render_preview(player_img, player_attrs, player_pals,
                   npc_img, npc_attrs, npc_pals,
                   stage_img, speaker, line1, line2, out_path):
    """Render a faithful 160x144 GBC screen mockup at 4x scale."""
    pals = {
        0: pal555_to_888(PAL_UI_555),
        1: pal555_to_888(PAL_STAGE_555),
        2: pal555_to_888(player_pals[0]),
        3: pal555_to_888(player_pals[1]),
        4: pal555_to_888(npc_pals[0]),
        5: pal555_to_888(npc_pals[1]),
        6: pal555_to_888(npc_pals[2]),
    }

    scr = Image.new("RGB", (160, 144), pals[1][0])
    spx = scr.load()
    stpx = stage_img.load()

    def blit_stage_tile(tile_idx, gx, gy):
        tx = tile_idx % 8
        ty = tile_idx // 8
        pal = pals[1]
        for dy in range(8):
            for dx in range(8):
                spx[gx * 8 + dx, gy * 8 + dy] = pal[stpx[tx * 8 + dx, ty * 8 + dy]]

    # Subtle horizon line at row 6 (skipped where player/NPC tiles sit)
    for gx in range(20):
        blit_stage_tile(1, gx, 6)

    # Top-right NPC ground platform ellipse cleanly on row 7 (cols 10..18)
    for c in range(9):
        blit_stage_tile(2 + c, 10 + c, 7)

    # Exact GBC tile replacement (100% hardware-accurate!)
    def blit_char(cimg, cattrs, gx0, gy0):
        cpx = cimg.load()
        for ty in range(7):
            for tx in range(7):
                pal = pals[cattrs[ty * 7 + tx]]
                for dy in range(8):
                    for dx in range(8):
                        ci = cpx[tx * 8 + dx, ty * 8 + dy]
                        spx[(gx0 + tx) * 8 + dx, (gy0 + ty) * 8 + dy] = pal[ci]

    # NPC top-right: cols 11..17, rows 0..6 (resting nicely on ellipse at rows 6..7)
    blit_char(npc_img, npc_attrs, 11, 0)
    # Player bottom-left: cols 1..7, rows 4..10 (resting right above dialogue box at row 11)
    blit_char(player_img, player_attrs, 1, 4)

    # Dialogue box frame at rows 11..17 (56px tall, full width)
    draw = ImageDraw.Draw(scr)
    ui = pals[0]
    draw.rectangle((0, 88, 159, 143), fill=ui[0])
    draw.rectangle((2, 90, 157, 141), outline=ui[3], width=2)
    draw.rectangle((5, 93, 154, 138), outline=ui[2], width=1)
    # Speaker tag
    draw.rectangle((16, 88, 16 + (len(speaker) + 2) * 8, 96), fill=ui[0])
    draw.text((20, 88), speaker, fill=ui[3])
    draw.text((12, 105), line1, fill=ui[3])
    draw.text((12, 115), line2, fill=ui[3])

    scr.resize((160 * 4, 144 * 4), Image.NEAREST).save(out_path)
    print(f"Wrote preview {out_path}")


def main():
    os.makedirs(CONV_DIR, exist_ok=True)
    preview = "--preview" in sys.argv

    stage_img = build_stage_tiles()
    korndy_img, korndy_attr = build_korndy_back()
    porky_img, porky_attr = build_porky_back()
    pillow_img, pillow_attr = build_pillowhead()
    tv_img, tv_attr = build_tv()
    hedge_img, hedge_attr = build_hedgehog()

    stage_img.save(os.path.join(CONV_DIR, "conv_stage.png"))
    korndy_img.save(os.path.join(CONV_DIR, "conv_korndy_back.png"))
    porky_img.save(os.path.join(CONV_DIR, "conv_porky_back.png"))
    pillow_img.save(os.path.join(CONV_DIR, "conv_pillowhead.png"))
    tv_img.save(os.path.join(CONV_DIR, "conv_tv.png"))
    hedge_img.save(os.path.join(CONV_DIR, "conv_hedgehog.png"))
    print(f"Wrote 6 perspective PNGs to {CONV_DIR}")

    write_meta_header({
        "conv_attr_korndy": korndy_attr,
        "conv_attr_porky": porky_attr,
        "conv_attr_pillowhead": pillow_attr,
        "conv_attr_tv": tv_attr,
        "conv_attr_hedgehog": hedge_attr,
    })

    if preview:
        render_preview(korndy_img, korndy_attr, PAL_KORNDY_555,
                       pillow_img, pillow_attr, PAL_PILLOWHEAD_555,
                       stage_img, "PILLOWHEAD",
                       "WHOA, HEARD THAT", "DOORFRAME FROM HERE.",
                       "/tmp/conv_preview_pillowhead.png")
        render_preview(korndy_img, korndy_attr, PAL_KORNDY_555,
                       tv_img, tv_attr, PAL_TV_555,
                       stage_img, "PINK PILLOW",
                       "HI KORNDY! DON'T LET", "HIM FORGET TO UNPLUG!",
                       "/tmp/conv_preview_tv.png")
        render_preview(korndy_img, korndy_attr, PAL_KORNDY_555,
                       hedge_img, hedge_attr, PAL_HEDGEHOG_555,
                       stage_img, "HEDGEHOG",
                       "SNIFF SNIFF.", "TOTALLY UNBOTHERED.",
                       "/tmp/conv_preview_hedgehog.png")
        render_preview(porky_img, porky_attr, PAL_PORKY_555,
                       pillow_img, pillow_attr, PAL_PILLOWHEAD_555,
                       stage_img, "PILLOWHEAD",
                       "OH. COOL. SO YOU TWO", "ARE A 'DUO' NOW.",
                       "/tmp/conv_preview_porky_pillowhead.png")


if __name__ == "__main__":
    main()
