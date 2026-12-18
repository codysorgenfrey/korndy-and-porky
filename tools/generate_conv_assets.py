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
    [BG0, (31, 23, 17), (23, 15, 4),  (4, 2, 2)],   # Pal 3: default backup
]

# Per-disguise Pal 3 overrides for Korndy's over-the-shoulder perspective view
PAL_DISGUISE_TAXI_555   = [BG0, (31, 29, 4),  (24, 24, 24), (2, 2, 3)]    # Bright taxi yellow + white + black checkers
PAL_DISGUISE_DUCK_555   = [BG0, (31, 18, 2),  (25, 9, 1),   (4, 2, 2)]    # Vibrant orange plastic duck beak
PAL_DISGUISE_PENCIL_555 = [BG0, (31, 18, 22), (20, 21, 23), (4, 2, 3)]    # Giant pink eraser + silver ferrule
PAL_DISGUISE_BANANA_555 = [BG0, (31, 30, 8),  (6, 17, 27),  (4, 3, 2)]    # Yellow banana peel + blue produce sticker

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

PAL_FLUFFY_555 = [
    [BG0, (31, 16, 3),  (22, 9, 2),   (2, 2, 3)],   # Pal 4: Bengal tiger orange fur + deep amber + black stripes
    [BG0, (31, 31, 31), (11, 12, 14), (2, 2, 3)],   # Pal 5: White muzzle / bold white FLUFFY patch + charcoal tactical vest + black
    [BG0, (31, 26, 6),  (29, 15, 3),  (2, 2, 3)],   # Pal 6: Intense amber tiger eyes + orange fur + black
]

PAL_PASTERICK_555 = [
    [BG0, (27, 18, 8),  (16, 9, 4),   (4, 2, 2)],   # Pal 4: Spiky golden-brown hedgehog mullet
    [BG0, (31, 23, 18), (26, 15, 11), (4, 2, 2)],   # Pal 5: Smarmy peach face, grin & hands
    [BG0, (28, 29, 31), (10, 12, 16), (3, 3, 5)],   # Pal 6: Gleaming white PASTE jar/shirt + charcoal corporate suit
]

PAL_PORKY_FRONT_555 = [
    [BG0, (31, 22, 20), (24, 13, 13), (4, 2, 2)],   # Pal 4: Muscular stoic pink pig head & torso
    [BG0, (16, 16, 12), (9, 9, 6),    (3, 2, 2)],   # Pal 5: Dark olive cargo joggers & hooves
    [BG0, (31, 22, 20), (24, 13, 13), (4, 2, 2)],   # Pal 6: Unused mirror
]

PAL_ALEXANDER_555 = [
    [BG0, (27, 24, 19), (13, 8, 5),   (4, 2, 2)],   # Pal 4: Dark straight hair + beige PASTE(TM) lanyard & clipboard
    [BG0, (31, 23, 18), (24, 13, 11), (4, 2, 2)],   # Pal 5: Deformed winking peach face ("Always This Face lol") & round glasses
    [BG0, (18, 23, 30), (10, 13, 19), (3, 3, 5)],   # Pal 6: Light blue t-shirt & dark pants
]

PAL_BRAD_555 = [
    [BG0, (27, 17, 7),  (13, 7, 3),   (4, 2, 2)],   # Pal 4: Voluminous curly brown hair & warm acoustic guitar wood
    [BG0, (31, 23, 18), (24, 13, 11), (4, 2, 2)],   # Pal 5: Deformed silly peach face ("Same Weird Face Always")
    [BG0, (27, 24, 19), (15, 14, 10), (4, 3, 2)],   # Pal 6: Khaki button-down shirt & olive cargo pants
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


def build_porky_front():
    """
    56x56 multi-palette front-facing Mr. Porky cropped directly from
    assets/concept-art/mr-porky.png (top-left stoic muscular front pose).
    """
    im = Image.open(os.path.join(ROOT, "assets", "concept-art", "mr-porky.png"))
    mw, mh = im.size
    crop = im.crop((int(mw * 0.088), int(mh * 0.015), int(mw * 0.312), int(mh * 0.560)))
    draw = ImageDraw.Draw(crop)
    cw, ch = crop.size
    bg = crop.getpixel((cw - 2, 2))
    # Mask out top-left "RKY" label text and bottom-left stray detail
    draw.rectangle((0, 0, int(cw * 0.28), int(ch * 0.35)), fill=bg)
    draw.rectangle((0, int(ch * 0.72), int(cw * 0.16), ch), fill=bg)
    rgba = remove_bg_flood(crop, tol=30)
    canvas = fit_to_canvas(rgba, size=56, align_bottom=True, pad=0)

    def sel(tx, ty):
        if ty >= 5 and tx in (1, 2, 3, 4, 5):
            return 1  # Pal 5: dark olive cargo joggers
        return 0      # Pal 4: muscular stoic pink pig

    return quantize_multipal(canvas, PAL_PORKY_FRONT_555, base_pal_idx=4,
                             ink_luma=98, pal_selector=sel, allow_interior_bg=False)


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


def build_fluffy():
    """
    Crisp 56x56 multi-palette hand-crafted Bengal tiger Fluffy in black tactical
    vest with bold white 'FLUFFY' chest patch (faithful to concept-art/fluffy.png).
    Pal 4: Tiger orange fur + amber shade + black stripes
    Pal 5: Crisp white muzzle / bold white 'FLUFFY' letters + charcoal vest + black
    Pal 6: Intense golden-amber eyes + orange fur + black
    """
    out = make_indexed_img(56, 56)
    opx = out.load()

    # Default all tiles to Pal 4 (tiger orange)
    tile_pals = [4] * 49
    # Eye tiles -> Pal 6 (golden amber eyes + orange fur + black)
    tile_pals[1 * 7 + 2] = 6
    tile_pals[1 * 7 + 4] = 6
    # White muzzle/chin row -> Pal 5
    for tx in (2, 3, 4):
        tile_pals[2 * 7 + tx] = 5
    # Black tactical vest & belt center -> Pal 5
    for ty in (3, 4, 5, 6):
        for tx in (2, 3, 4):
            tile_pals[ty * 7 + tx] = 5

    def px_set(x, y, c):
        if 0 <= x < 56 and 0 <= y < 56:
            opx[x, y] = c

    def rect(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                px_set(x, y, c)

    def ellipse(cx, cy, rx, ry, fill_c, border_c=3):
        for y in range(int(cy - ry - 1), int(cy + ry + 2)):
            for x in range(int(cx - rx - 1), int(cx + rx + 2)):
                nx = (x - cx) / rx
                ny = (y - cy) / ry
                d = nx * nx + ny * ny
                if d <= 1.0:
                    if d >= 0.80:
                        px_set(x, y, border_c)
                    else:
                        px_set(x, y, fill_c)

    # 1. Massive Tiger Shoulders & Muscular Arms (Pal 4 on sides, x=3..52, y=24..55)
    for y in range(24, 56):
        t = (y - 24) / 31.0
        lx = int(round(8 - 4 * min(1.0, t * 2.0)))
        rx = int(round(47 + 4 * min(1.0, t * 2.0)))
        for x in range(lx, rx + 1):
            if x <= lx + 1 or x >= rx - 1 or y == 24 or y == 55:
                px_set(x, y, 3)
            elif x < lx + 4 or x > rx - 4:
                px_set(x, y, 2)
            else:
                px_set(x, y, 1)

    # Bold Bengal tiger stripes on both muscular arms (x=5..15 and x=40..50)
    for sy in (28, 34, 40, 46, 51):
        for dx in range(9):
            px_set(6 + dx, sy + (dx // 4), 3)
            px_set(6 + dx, sy + 1 + (dx // 4), 3)
            px_set(49 - dx, sy + (dx // 4), 3)
            px_set(49 - dx, sy + 1 + (dx // 4), 3)

    # 2. Heavy Black Tactical Vest (x=16..39, y=24..55, Pal 5: 3=black, 2=charcoal, 1=white)
    rect(16, 24, 39, 55, 3)
    # Shoulder straps & armor plate bevels
    rect(17, 25, 21, 29, 2)
    rect(34, 25, 38, 29, 2)
    rect(18, 28, 37, 29, 2)
    # Chest armor panel outline
    rect(17, 30, 38, 41, 2)
    rect(18, 31, 37, 40, 3)
    # Lower vest MOLLE webbing & tactical utility belt (y=43..54)
    rect(17, 43, 38, 45, 2)
    rect(18, 44, 37, 44, 3)
    # Belt & buckle at y=48..54
    rect(16, 48, 39, 54, 3)
    rect(17, 49, 22, 53, 2)  # Left pouch
    rect(33, 49, 38, 53, 2)  # Right pouch
    rect(25, 49, 30, 53, 2)  # Center buckle
    rect(26, 50, 29, 52, 1)  # White metal buckle highlight
    rect(27, 51, 28, 51, 3)

    # Bold crisp WHITE "FLUFFY" chest patch (x=17..38, y=33..37, 5px tall!)
    FLUFFY_GLYPHS = {
        'F': ["111", "100", "110", "100", "100"],
        'L': ["100", "100", "100", "100", "111"],
        'U': ["101", "101", "101", "101", "111"],
        'Y': ["101", "101", "010", "010", "010"],
    }
    word = "FLUFFY"
    gx = 17
    for ch in word:
        g = FLUFFY_GLYPHS[ch]
        for r in range(5):
            for c in range(3):
                if g[r][c] == '1':
                    px_set(gx + c, 33 + r, 1)
        gx += 4 if ch != 'F' else 3
        if ch == 'F':
            gx += 1  # consistent 4px stride: 17, 21, 25, 29, 33, 37 -> ends at 39!
    # Re-render cleanly at exact 4px stride starting at x=16 (16..38)
    rect(16, 32, 39, 38, 3)
    for idx, ch in enumerate(word):
        g = FLUFFY_GLYPHS[ch]
        ox = 16 + idx * 4
        for r in range(5):
            for c in range(3):
                if g[r][c] == '1':
                    px_set(ox + c, 33 + r, 1)

    # 3. Bengal Tiger Head (y=2..25, x=13..42)
    # Rounded ears (Pal 4)
    ellipse(16, 6, 4.0, 4.0, 1, 3)
    ellipse(39, 6, 4.0, 4.0, 1, 3)
    rect(15, 5, 17, 7, 2)
    rect(38, 5, 40, 7, 2)

    # Main head silhouette
    ellipse(27.5, 14.0, 14.0, 10.5, 1, 3)
    # Cheek ruffs (fluffy sideburns)
    ellipse(15.0, 17.0, 4.0, 4.5, 1, 3)
    ellipse(40.0, 17.0, 4.0, 4.5, 1, 3)
    # Re-fill interior orange cleanly
    ellipse(27.5, 13.5, 12.5, 9.0, 1, 1)
    # Deeper orange shading on crown & cheeks
    rect(21, 5, 34, 7, 2)
    rect(15, 15, 17, 19, 2)
    rect(38, 15, 40, 19, 2)

    # Classic Bengal forehead stripes (black = 3)
    rect(26, 4, 29, 7, 3)
    rect(27, 8, 28, 11, 3)
    for dx in range(4):
        px_set(21 + dx, 6 + (dx // 2), 3)
        px_set(21 + dx, 7 + (dx // 2), 3)
        px_set(34 - dx, 6 + (dx // 2), 3)
        px_set(34 - dx, 7 + (dx // 2), 3)
    # Side head stripes
    for sy in (10, 13, 16):
        rect(14, sy, 17, sy + 1, 3)
        rect(38, sy, 41, sy + 1, 3)

    # Intense dead-serious amber eyes in tiles (2,1) and (4,1) (Pal 6: 1=gold, 2=orange, 3=black)
    # Re-tint background of eye tiles (x=16..23, y=8..15 and x=32..39, y=8..15) so fur uses 2 (orange)
    for y in range(8, 16):
        for x in list(range(16, 24)) + list(range(32, 40)):
            if opx[x, y] == 1:
                opx[x, y] = 2
    # Stern angled eyebrows
    for i in range(6):
        px_set(18 + i, 10 + (i // 3), 3)
        px_set(37 - i, 10 + (i // 3), 3)
    # Glowing amber eyes with sharp black vertical pupils
    rect(19, 12, 22, 13, 1)
    px_set(21, 12, 3)
    px_set(21, 13, 3)
    rect(19, 14, 22, 14, 3)

    rect(33, 12, 36, 13, 1)
    px_set(34, 12, 3)
    px_set(34, 13, 3)
    rect(33, 14, 36, 14, 3)

    # White tiger muzzle & chin in row 2 (x=16..39, y=16..23, Pal 5: 1=white, 2=gray, 3=black)
    rect(17, 16, 38, 22, 1)
    rect(16, 17, 17, 21, 3)
    rect(38, 17, 39, 21, 3)
    rect(18, 23, 37, 23, 3)
    # Black cheek stripes entering white muzzle
    rect(18, 17, 20, 17, 3)
    rect(35, 17, 37, 17, 3)
    rect(18, 20, 21, 20, 3)
    rect(34, 20, 37, 20, 3)
    # Broad tiger nose (charcoal/dark) + dead-serious mouth
    rect(25, 16, 30, 18, 3)
    rect(26, 16, 29, 17, 2)
    rect(27, 19, 28, 20, 3)
    rect(23, 21, 32, 21, 3)  # stern straight mouth
    # Whisker dots
    for wx, wy in ((21, 19), (23, 19), (32, 19), (34, 19)):
        px_set(wx, wy, 3)

    # Neck collar transition
    rect(20, 24, 35, 25, 3)

    return out, tile_pals


def build_pasterick():
    """
    Crisp 56x56 multi-palette Pasterick from concept-art/pasterick.png ('THUMBS UP' pose)
    with spiky hedgehog mullet (Pal 4), smarmy peach grin & hands (Pal 5),
    and charcoal corporate suit + gleaming white PASTE jar (Pal 6).
    """
    im = Image.open(os.path.join(ROOT, "assets", "concept-art", "pasterick.png"))
    pw, ph = im.size
    # Crop 'THUMBS UP' pose cleanly from top-right-center of sheet
    crop = im.crop((int(pw * 0.522), int(ph * 0.025), int(pw * 0.735), int(ph * 0.545)))
    draw = ImageDraw.Draw(crop)
    cw, ch = crop.size
    bg = crop.getpixel((cw - 2, 2))
    # Mask out adjacent pose's edge fragments on bottom-left & caption at bottom
    draw.rectangle((0, int(ch * 0.52), int(cw * 0.14), ch), fill=bg)
    draw.rectangle((0, 0, int(cw * 0.08), int(ch * 0.35)), fill=bg)
    draw.rectangle((0, int(ch * 0.94), cw, ch), fill=bg)
    rgba = remove_bg_flood(crop, tol=34)
    canvas = fit_to_canvas(rgba, size=56, align_bottom=True, pad=0)

    def sel(tx, ty):
        # Top row & outer hair sides -> Pal 4 (spiky brown hedgehog mullet)
        if ty == 0:
            return 0
        if ty == 1 and tx in (1, 4, 5):
            return 0
        if ty == 2 and tx in (4, 5):
            return 0
        # Face & thumbs-up hand -> Pal 5 (peach skin)
        if ty in (1, 2) and tx in (2, 3):
            return 1
        if ty in (2, 3) and tx in (0, 1):
            return 1
        # Suit, tie & gleaming white PASTE jar -> Pal 6
        return 2

    return quantize_multipal(canvas, PAL_PASTERICK_555, base_pal_idx=4,
                             ink_luma=95, pal_selector=sel, allow_interior_bg=False)


def build_alexander():
    """
    Crisp 56x56 multi-palette Alexander from concept-art/alexander-and-brad.png
    BOTTOM ROW (mislabeled 'Brad' in concept art): dark straight hair w/ bangs,
    round glasses, intentionally deformed winking face ('Always This Face lol')
    in Pal 5, light-blue t-shirt & dark pants in Pal 6, plus beige PASTE(TM)
    lanyard & clipboard in Pal 4.
    """
    im = Image.open(os.path.join(ROOT, "assets", "concept-art", "alexander-and-brad.png"))
    pw, ph = im.size
    # Exact standing front pose on bottom-left (x=0.125..0.260, y=0.495..0.865)
    crop = im.crop((int(pw * 0.125), int(ph * 0.495), int(pw * 0.260), int(ph * 0.865)))
    draw = ImageDraw.Draw(crop)
    cw, ch = crop.size
    bg = crop.getpixel((cw - 2, 2))
    # Mask tiny edge speck on left margin
    draw.rectangle((0, int(ch * 0.55), int(cw * 0.12), ch), fill=bg)
    rgba = remove_bg_flood(crop, tol=30)
    canvas = fit_to_canvas(rgba, size=56, align_bottom=True, pad=0)

    def sel(tx, ty):
        # Dark straight hair w/ bangs at top -> Pal 4
        if ty <= 1:
            return 0
        # Deformed winking face + round glasses (rows 2..3, cols 1..5) -> Pal 5
        if ty in (2, 3) and tx in (1, 2, 3, 4, 5):
            return 1
        # Light blue t-shirt & dark pants -> Pal 6
        return 2

    out, attrs = quantize_multipal(canvas, PAL_ALEXANDER_555, base_pal_idx=4,
                                   ink_luma=95, pal_selector=sel, allow_interior_bg=False)
    opx = out.load()

    def px_set(x, y, c):
        if 0 <= x < 56 and 0 <= y < 56:
            opx[x, y] = c

    def rect(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                px_set(x, y, c)

    # Composite Alexander's beige PASTE(TM) lanyard on chest (Pal 4: 1=beige, 2=brown, 3=ink)
    attrs[5 * 7 + 3] = 4
    attrs[6 * 7 + 3] = 4
    for dy in range(7):
        px_set(25 + dy // 3, 36 + dy, 3)
        px_set(26 + dy // 3, 36 + dy, 1)
        px_set(30 - dy // 3, 36 + dy, 3)
        px_set(29 - dy // 3, 36 + dy, 1)
    # Beige PASTE(TM) lanyard badge (x=25..31, y=43..50)
    rect(25, 43, 31, 50, 3)
    rect(26, 44, 30, 49, 1)
    rect(27, 46, 29, 46, 3)
    rect(27, 48, 29, 48, 2)

    # Composite Alexander's clipboard held at right side (x=42..53, y=38..54, Pal 4)
    attrs[5 * 7 + 5] = 4
    attrs[5 * 7 + 6] = 4
    attrs[6 * 7 + 5] = 4
    attrs[6 * 7 + 6] = 4
    rect(42, 39, 53, 54, 3)
    rect(43, 40, 52, 53, 2)  # Brown clipboard backing
    rect(45, 38, 50, 41, 3)  # Metal clip
    rect(46, 39, 49, 40, 1)
    rect(44, 42, 51, 52, 1)  # Beige checklist sheet
    rect(45, 44, 50, 44, 3)
    rect(45, 46, 50, 46, 3)
    rect(45, 48, 49, 48, 3)
    rect(45, 50, 50, 50, 2)

    return out, attrs


def build_brad():
    """
    Crisp 56x56 multi-palette Brad from concept-art/alexander-and-brad.png
    TOP ROW (mislabeled 'Alexander' in concept art, guitar pose at x=0.595..0.785):
    tall, big curly brown hair & warm acoustic guitar in Pal 4, intentionally
    deformed tilted silly grin ('Same Weird Face Always') in Pal 5, khaki
    button-down shirt & olive cargo pants in Pal 6.
    """
    im = Image.open(os.path.join(ROOT, "assets", "concept-art", "alexander-and-brad.png"))
    pw, ph = im.size
    # Exact guitar-strumming pose on top row (x=0.595..0.788, y=0.035..0.485)
    crop = im.crop((int(pw * 0.595), int(ph * 0.035), int(pw * 0.788), int(ph * 0.485)))
    draw = ImageDraw.Draw(crop)
    cw, ch = crop.size
    bg = crop.getpixel((cw - 2, 2))
    # Mask out floating music notes, sparkle & neighboring hedgehog edge
    draw.rectangle((0, 0, int(cw * 0.20), int(ch * 0.56)), fill=bg)
    draw.rectangle((int(cw * 0.80), int(ch * 0.35), cw, int(ch * 0.62)), fill=bg)
    draw.rectangle((int(cw * 0.86), int(ch * 0.72), cw, ch), fill=bg)
    rgba = remove_bg_flood(crop, tol=30)
    canvas = fit_to_canvas(rgba, size=56, align_bottom=True, pad=0)

    def sel(tx, ty):
        # Voluminous curly brown hair at top & right side -> Pal 4
        if ty <= 1:
            return 0
        if ty == 2 and tx in (1, 4, 5):
            return 0
        # Deformed tilted silly grin (center-left face) -> Pal 5
        if ty in (1, 2, 3) and tx in (2, 3):
            return 1
        # Warm wooden acoustic guitar body & fretboard across rows 4..5 -> Pal 4
        if ty in (4, 5) and tx in (0, 1, 2, 3, 4, 5, 6):
            return 0
        # Khaki shirt & olive cargo pants -> Pal 6
        return 2

    img, attrs = quantize_multipal(canvas, PAL_BRAD_555, base_pal_idx=4,
                                   ink_luma=95, pal_selector=sel, allow_interior_bg=False)
    # Restore crisp squinting/smiling eyes & brows lost during 56x56 downscale
    px = img.load()
    # Left eyebrow & eye (viewer's left)
    for x in (24, 25, 26):
        px[x, 10] = 2
    px[24, 12] = 2
    px[25, 12] = 3
    px[26, 12] = 3
    px[25, 13] = 3
    px[26, 13] = 2
    # Open a tiny peek under the right curly lock for his right eye & brow
    for x, y in ((30, 11), (31, 11)):
        px[x, y] = 2
    for x, y in ((29, 12), (30, 12), (31, 12), (29, 13), (30, 14)):
        px[x, y] = 1
    px[30, 13] = 3
    px[31, 13] = 3
    # Subtle nose bridge above mustache
    px[28, 14] = 2
    px[28, 15] = 2
    return img, attrs


def build_korndy_disguised(base_img, base_attr, kind):
    """
    Build a 56x56 disguised over-the-shoulder Korndy back view by compositing
    a bold, unmistakably goofy disguise prop in Pal 3 onto Korndy's head/face.
    """
    out = base_img.copy()
    opx = out.load()
    attrs = list(base_attr)

    def px_set(x, y, c):
        if 0 <= x < 56 and 0 <= y < 56:
            opx[x, y] = c

    def rect(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                px_set(x, y, c)

    if kind == "taxi":
        # Shift base image down 4px so TAXI sign sits proudly on top of Korndy's head
        shifted = make_indexed_img(56, 56)
        spx = shifted.load()
        for y in range(52):
            for x in range(56):
                spx[x, y + 4] = opx[x, y]
        out = shifted
        opx = out.load()
        # Tiles tx=1..5, ty=0..1 use Pal 3 (yellow/white/black checkered TAXI sign)
        for ty in (0, 1):
            for tx in range(1, 6):
                attrs[ty * 7 + tx] = 3
        # Trapezoidal TAXI roof sign (x=11..43, y=1..14)
        rect(14, 1, 40, 13, 3)
        rect(15, 2, 39, 9, 1)   # Bright taxi yellow top box
        # Bold "TAXI" pixels in black (y=4..7, x=18..36)
        # T
        rect(18, 4, 22, 4, 3); rect(20, 4, 20, 7, 3)
        # A
        rect(24, 4, 26, 4, 3); rect(24, 5, 24, 7, 3); rect(26, 5, 26, 7, 3); px_set(25, 6, 3)
        # X
        px_set(28, 4, 3); px_set(30, 4, 3); px_set(29, 5, 3); px_set(29, 6, 3); px_set(28, 7, 3); px_set(30, 7, 3)
        # I
        rect(32, 4, 34, 4, 3); rect(33, 5, 33, 6, 3); rect(32, 7, 34, 7, 3)
        # Checkered black-and-white base strip (y=10..12)
        for x in range(13, 42):
            for y in range(10, 13):
                c = 3 if (((x // 2) + y) & 1) == 0 else 2
                px_set(x, y, c)
        rect(12, 13, 42, 14, 3)

    elif kind == "duck":
        # Curved orange plastic rubber duck bill peeking past Korndy's right cheek,
        # held on by a thin black elastic strap wrapping around the back of his head!
        # Keep Pal 3 strictly on tiles tx=5..6, ty=2..3 (x=40..55, y=16..31) and clear
        # any stray hair pixels inside x=40..41 so Korndy's yellow hair never turns orange.
        for ty in (2, 3):
            for tx in (5, 6):
                attrs[ty * 7 + tx] = 3
        for y in range(16, 32):
            for x in range(40, 56):
                px_set(x, y, 0)

        # Thin black elastic strap wrapping around the middle of Korndy's head (color 3 = black in Pal 0)
        for x in range(11, 40):
            y_strap = 26 if (15 <= x <= 35) else 25
            if opx[x, y_strap] != 0:
                px_set(x, y_strap, 3)
            if opx[x, y_strap + 1] != 0:
                px_set(x, y_strap + 1, 3)
        # Seamlessly connect beak base to Korndy's right cheek outline
        rect(38, 22, 39, 27, 3)

        # Curved, tapered rubber duck bill (x=40..53, y=21..29) tucked right against his cheek
        duck_rows = [
            (21, 40, 45, 3),
            (22, 40, 48, 3),
            (23, 40, 51, 3),
            (24, 40, 53, 3),
            (25, 40, 53, 3),
            (26, 40, 51, 3),
            (27, 40, 49, 3),
            (28, 40, 47, 3),
            (29, 40, 44, 3),
        ]
        for y, x0, x1, c in duck_rows:
            rect(x0, y, x1, y, c)
        # Bright orange upper bill fill (y=22..25)
        rect(40, 22, 44, 22, 1)
        rect(40, 23, 47, 23, 1)
        rect(40, 24, 51, 24, 1)
        rect(40, 25, 52, 25, 1)
        # Curved smile seam + nostril dot
        rect(40, 26, 49, 26, 3)
        px_set(45, 23, 3)
        # Deep orange lower bill fill (y=27..28)
        rect(40, 27, 48, 27, 2)
        rect(40, 28, 45, 28, 2)

    elif kind == "pencil":
        # Shift base image down 4px so Giant Pink No. 2 Pencil Eraser sits on his head!
        shifted = make_indexed_img(56, 56)
        spx = shifted.load()
        for y in range(52):
            for x in range(56):
                spx[x, y + 4] = opx[x, y]
        out = shifted
        opx = out.load()
        for ty in (0, 1):
            for tx in (2, 3, 4):
                attrs[ty * 7 + tx] = 3
        # Giant pink cylindrical eraser (x=18..37, y=1..10)
        rect(19, 1, 36, 10, 3)
        rect(20, 2, 35, 9, 1)   # Bright pink rubber
        rect(21, 2, 24, 8, 0)   # Glossy specular highlight strip
        # Ribbed silver metal ferrule band (x=18..37, y=10..15)
        rect(18, 10, 37, 15, 3)
        rect(19, 11, 36, 14, 2) # Silver metal
        rect(19, 12, 36, 12, 3) # Ferrule crimp groove
        rect(19, 14, 36, 14, 3)

    elif kind == "banana":
        # Shift base image down 3px so splayed yellow banana peel + blue sticker drapes cleanly
        # directly onto Korndy's corn tip with zero floating gap!
        shifted = make_indexed_img(56, 56)
        spx = shifted.load()
        for y in range(53):
            for x in range(56):
                spx[x, y + 3] = opx[x, y]
        out = shifted
        opx = out.load()
        # Clear top corn silk inside prop area (y=0..15) before draping banana peel
        rect(16, 0, 39, 15, 0)
        for ty in (0, 1):
            for tx in (2, 3, 4):
                attrs[ty * 7 + tx] = 3
        # Dark brown banana stem at top (x=26..29, y=2..5)
        rect(26, 2, 29, 5, 3)
        # Organic domed banana peel crown draped over Korndy's head (y=5..15)
        rect(22, 5, 33, 15, 3)
        rect(23, 6, 32, 14, 1)
        # Left drooping banana peel petal curving down to y=15
        rect(18, 9, 23, 15, 3)
        rect(19, 10, 22, 14, 1)
        px_set(18, 9, 0); px_set(18, 10, 0); px_set(17, 12, 3); px_set(17, 13, 3); px_set(17, 14, 3)
        px_set(18, 12, 1); px_set(18, 13, 1); px_set(18, 14, 1)
        # Right drooping banana peel petal curving down to y=15
        rect(32, 9, 37, 15, 3)
        rect(33, 10, 36, 14, 1)
        px_set(37, 9, 0); px_set(37, 10, 0); px_set(38, 12, 3); px_set(38, 13, 3); px_set(38, 14, 3)
        px_set(37, 12, 1); px_set(37, 13, 1); px_set(37, 14, 1)
        # Bold blue oval produce sticker in center (x=25..30, y=7..12)
        rect(25, 7, 30, 12, 3)
        rect(26, 8, 29, 11, 2)
        px_set(25, 7, 1); px_set(30, 7, 1); px_set(25, 12, 1); px_set(30, 12, 1)

    return out, attrs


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
    emit_pal("conv_pal_disguise_taxi", [PAL_DISGUISE_TAXI_555])
    emit_pal("conv_pal_disguise_duck", [PAL_DISGUISE_DUCK_555])
    emit_pal("conv_pal_disguise_pencil", [PAL_DISGUISE_PENCIL_555])
    emit_pal("conv_pal_disguise_banana", [PAL_DISGUISE_BANANA_555])
    emit_pal("conv_pal_porky", PAL_PORKY_555)
    emit_pal("conv_pal_pillowhead", PAL_PILLOWHEAD_555)
    emit_pal("conv_pal_tv", PAL_TV_555)
    emit_pal("conv_pal_hedgehog", PAL_HEDGEHOG_555)
    emit_pal("conv_pal_fluffy", PAL_FLUFFY_555)
    emit_pal("conv_pal_pasterick", PAL_PASTERICK_555)
    emit_pal("conv_pal_porky_front", PAL_PORKY_FRONT_555)
    emit_pal("conv_pal_alexander", PAL_ALEXANDER_555)
    emit_pal("conv_pal_brad", PAL_BRAD_555)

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
    korndy_taxi_img, korndy_taxi_attr = build_korndy_disguised(korndy_img, korndy_attr, "taxi")
    korndy_duck_img, korndy_duck_attr = build_korndy_disguised(korndy_img, korndy_attr, "duck")
    korndy_pencil_img, korndy_pencil_attr = build_korndy_disguised(korndy_img, korndy_attr, "pencil")
    korndy_banana_img, korndy_banana_attr = build_korndy_disguised(korndy_img, korndy_attr, "banana")
    porky_img, porky_attr = build_porky_back()
    porky_front_img, porky_front_attr = build_porky_front()
    pillow_img, pillow_attr = build_pillowhead()
    tv_img, tv_attr = build_tv()
    hedge_img, hedge_attr = build_hedgehog()
    fluffy_img, fluffy_attr = build_fluffy()
    pasterick_img, pasterick_attr = build_pasterick()
    alexander_img, alexander_attr = build_alexander()
    brad_img, brad_attr = build_brad()

    stage_img.save(os.path.join(CONV_DIR, "conv_stage.png"))
    korndy_img.save(os.path.join(CONV_DIR, "conv_korndy_back.png"))
    korndy_taxi_img.save(os.path.join(CONV_DIR, "conv_korndy_taxi.png"))
    korndy_duck_img.save(os.path.join(CONV_DIR, "conv_korndy_duck.png"))
    korndy_pencil_img.save(os.path.join(CONV_DIR, "conv_korndy_pencil.png"))
    korndy_banana_img.save(os.path.join(CONV_DIR, "conv_korndy_banana.png"))
    porky_img.save(os.path.join(CONV_DIR, "conv_porky_back.png"))
    porky_front_img.save(os.path.join(CONV_DIR, "conv_porky_front.png"))
    pillow_img.save(os.path.join(CONV_DIR, "conv_pillowhead.png"))
    tv_img.save(os.path.join(CONV_DIR, "conv_tv.png"))
    hedge_img.save(os.path.join(CONV_DIR, "conv_hedgehog.png"))
    fluffy_img.save(os.path.join(CONV_DIR, "conv_fluffy.png"))
    pasterick_img.save(os.path.join(CONV_DIR, "conv_pasterick.png"))
    alexander_img.save(os.path.join(CONV_DIR, "conv_alexander.png"))
    brad_img.save(os.path.join(CONV_DIR, "conv_brad.png"))
    print(f"Wrote 15 perspective PNGs to {CONV_DIR}")

    write_meta_header({
        "conv_attr_korndy": korndy_attr,
        "conv_attr_korndy_taxi": korndy_taxi_attr,
        "conv_attr_korndy_duck": korndy_duck_attr,
        "conv_attr_korndy_pencil": korndy_pencil_attr,
        "conv_attr_korndy_banana": korndy_banana_attr,
        "conv_attr_porky": porky_attr,
        "conv_attr_porky_front": porky_front_attr,
        "conv_attr_pillowhead": pillow_attr,
        "conv_attr_tv": tv_attr,
        "conv_attr_hedgehog": hedge_attr,
        "conv_attr_fluffy": fluffy_attr,
        "conv_attr_pasterick": pasterick_attr,
        "conv_attr_alexander": alexander_attr,
        "conv_attr_brad": brad_attr,
    })

    if preview:
        render_preview(korndy_img, korndy_attr, PAL_KORNDY_555,
                       alexander_img, alexander_attr, PAL_ALEXANDER_555,
                       stage_img, "ALEXANDER",
                       "WELCOME TO ZONE 2:", "SAP EXTRACTION.",
                       "/tmp/conv_preview_alexander.png")
        render_preview(korndy_img, korndy_attr, PAL_KORNDY_555,
                       brad_img, brad_attr, PAL_BRAD_555,
                       stage_img, "BRAD",
                       "I USED TO HAVE A BAD", "ANGLE, NOW A GUIDELINE.",
                       "/tmp/conv_preview_brad.png")
        render_preview(korndy_img, korndy_attr, PAL_KORNDY_555,
                       fluffy_img, fluffy_attr, PAL_FLUFFY_555,
                       stage_img, "FLUFFY",
                       "NO WAY, BUDDY. SOMEBODY", "WILL BOIL YOU WITH BUTTER!",
                       "/tmp/conv_preview_fluffy.png")
        render_preview(korndy_taxi_img, korndy_taxi_attr,
                       [PAL_KORNDY_555[0], PAL_DISGUISE_TAXI_555],
                       pasterick_img, pasterick_attr, PAL_PASTERICK_555,
                       stage_img, "PASTERICK",
                       "PASTE MAKES LIFE BETTER!", "CARE FOR A FREE SAMPLE?",
                       "/tmp/conv_preview_pasterick.png")
        # 2x2 sheet of all 4 disguised Korndy variants at 4x scale
        grid = Image.new("RGB", (56 * 2 * 4 + 24, 56 * 2 * 4 + 24), (245, 245, 235))
        variants = [
            (korndy_taxi_img,   korndy_taxi_attr,   PAL_DISGUISE_TAXI_555,   0, 0),
            (korndy_duck_img,   korndy_duck_attr,   PAL_DISGUISE_DUCK_555,   1, 0),
            (korndy_pencil_img, korndy_pencil_attr, PAL_DISGUISE_PENCIL_555, 0, 1),
            (korndy_banana_img, korndy_banana_attr, PAL_DISGUISE_BANANA_555, 1, 1),
        ]
        for vimg, vattr, vpal3, gx, gy in variants:
            vpals = {2: pal555_to_888(PAL_KORNDY_555[0]), 3: pal555_to_888(vpal3)}
            sub = Image.new("RGB", (56, 56), vpals[2][0])
            spx = sub.load()
            cpx = vimg.load()
            for ty in range(7):
                for tx in range(7):
                    pal = vpals[vattr[ty * 7 + tx]]
                    for dy in range(8):
                        for dx in range(8):
                            spx[tx * 8 + dx, ty * 8 + dy] = pal[cpx[tx * 8 + dx, ty * 8 + dy]]
            sub4 = sub.resize((56 * 4, 56 * 4), Image.NEAREST)
            grid.paste(sub4, (8 + gx * (56 * 4 + 8), 8 + gy * (56 * 4 + 8)))
        grid.save("/tmp/conv_preview_disguised_korndy.png")
        print("Wrote preview /tmp/conv_preview_disguised_korndy.png")


if __name__ == "__main__":
    main()
