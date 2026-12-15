#include "conv_view.h"
#include "conv_art_meta.h"
#include "conv_stage.h"
#include "conv_korndy_back.h"
#include "conv_porky_back.h"
#include "conv_pillowhead.h"
#include "conv_tv.h"
#include "conv_hedgehog.h"
#include "tiles.h"
#include "map_burrowen.h"
#include "sound.h"
#include <gb/gb.h>
#include <gb/cgb.h>

#define STAGE_TILE_BASE   0
#define PLAYER_TILE_BASE 16
#define NPC_TILE_BASE    65

#define BOX_W 20
#define BOX_H 7
#define BOX_Y 11

static uint8_t box_tiles[BOX_W * BOX_H];
static uint8_t box_attrs[BOX_W * BOX_H];

/* Smoothly blend a CGB RGB555 color toward warm white RGB(31,31,29) */
static palette_color_t blend_to_white(palette_color_t c, uint8_t step) {
    uint8_t r = (uint8_t)(c & 0x1F);
    uint8_t g = (uint8_t)((c >> 5) & 0x1F);
    uint8_t b = (uint8_t)((c >> 10) & 0x1F);
    if (step == 1) {
        r = (uint8_t)((r + 31) >> 1);
        g = (uint8_t)((g + 31) >> 1);
        b = (uint8_t)((b + 29) >> 1);
    } else if (step == 2) {
        r = (uint8_t)((r + 31 + 31 + 31) >> 2);
        g = (uint8_t)((g + 31 + 31 + 31) >> 2);
        b = (uint8_t)((b + 29 + 29 + 29) >> 2);
    } else if (step >= 3) {
        r = 31; g = 31; b = 29;
    }
    return RGB(r, g, b);
}

static void apply_faded_palettes(const palette_color_t *bg_src, uint8_t bg_count,
                                 const palette_color_t *spr_src, uint8_t spr_count,
                                 uint8_t step, uint8_t wait_vbl) {
    palette_color_t tmp[32];
    uint8_t i;

    for (i = 0; i < (uint8_t)(bg_count * 4); i++) {
        tmp[i] = blend_to_white(bg_src[i], step);
    }
    if (wait_vbl) vsync();
    set_bkg_palette(0, bg_count, tmp);

    if (spr_src && spr_count > 0) {
        for (i = 0; i < (uint8_t)(spr_count * 4); i++) {
            tmp[i] = blend_to_white(spr_src[i], step);
        }
        set_sprite_palette(0, spr_count, tmp);
    }
}

static void fade_out_white(const palette_color_t *bg_src, uint8_t bg_count,
                           const palette_color_t *spr_src, uint8_t spr_count) {
    uint8_t s;
    for (s = 1; s <= 3; s++) {
        apply_faded_palettes(bg_src, bg_count, spr_src, spr_count, s, 1);
        vsync();
    }
}

static void fade_in_white(const palette_color_t *bg_src, uint8_t bg_count,
                          const palette_color_t *spr_src, uint8_t spr_count) {
    int8_t s;
    for (s = 2; s >= 0; s--) {
        apply_faded_palettes(bg_src, bg_count, spr_src, spr_count, (uint8_t)s, 1);
        vsync();
    }
}

static void draw_conv_dialogue_box(const DialoguePage *page) {
    uint8_t x, y, i, line_idx, col;
    static const uint8_t text_rows[3] = { 2, 3, 4 };
    const char *p;

    for (i = 0; i < BOX_W * BOX_H; i++) {
        box_tiles[i] = TILE_SPACE;
        box_attrs[i] = PAL_UI;
    }

    /* Double-framed RPG border */
    box_tiles[0] = TILE_BOX_TL;
    box_tiles[BOX_W - 1] = TILE_BOX_TR;
    box_tiles[(BOX_H - 1) * BOX_W] = TILE_BOX_BL;
    box_tiles[BOX_H * BOX_W - 1] = TILE_BOX_BR;
    for (x = 1; x < BOX_W - 1; x++) {
        box_tiles[x] = TILE_BOX_T;
        box_tiles[(BOX_H - 1) * BOX_W + x] = TILE_BOX_B;
    }
    for (y = 1; y < BOX_H - 1; y++) {
        box_tiles[y * BOX_W] = TILE_BOX_L;
        box_tiles[y * BOX_W + (BOX_W - 1)] = TILE_BOX_R;
    }

    /* Speaker name embedded in top border */
    if (page->speaker && page->speaker[0] != '\0') {
        col = 2;
        box_tiles[col++] = TILE_SPACE;
        for (p = page->speaker; *p && col < BOX_W - 3; p++) {
            box_tiles[col++] = char_to_tile(*p);
        }
        box_tiles[col] = TILE_SPACE;
    }

    /* Word-wrap full-width text across rows 2, 3, 4 (row 1 top margin, row 5 bottom margin) */
    line_idx = 0;
    col = 1;
    p = page->text;
    while (*p && line_idx < 3) {
        if (col == 1) {
            while (*p == ' ') p++;
        }
        if (!*p) break;

        uint8_t wlen = 0;
        while (p[wlen] && p[wlen] != ' ') wlen++;

        if (col > 1 && col + wlen > BOX_W - 1) {
            line_idx++;
            col = 1;
            if (line_idx >= 3) break;
        }

        for (i = 0; i < wlen && col < BOX_W - 1; i++) {
            box_tiles[text_rows[line_idx] * BOX_W + col] = char_to_tile(p[i]);
            col++;
        }
        p += wlen;

        if (*p == ' ') {
            if (col < BOX_W - 1) {
                box_tiles[text_rows[line_idx] * BOX_W + col] = TILE_SPACE;
                col++;
            }
            p++;
        }
    }

    VBK_REG = VBK_TILES;
    set_bkg_tiles(0, BOX_Y, BOX_W, BOX_H, box_tiles);
    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_tiles(0, BOX_Y, BOX_W, BOX_H, box_attrs);
    VBK_REG = VBK_TILES;
}

static void draw_7x7_char(uint8_t gx0, uint8_t gy0, uint8_t tile_base,
                          const uint8_t *attrs) {
    uint8_t tbuf[49];
    uint8_t i;
    for (i = 0; i < 49; i++) {
        tbuf[i] = (uint8_t)(tile_base + i);
    }
    VBK_REG = VBK_TILES;
    set_bkg_tiles(gx0, gy0, 7, 7, tbuf);
    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_tiles(gx0, gy0, 7, 7, attrs);
    VBK_REG = VBK_TILES;
}

static void draw_stage(uint8_t lead_char, uint8_t npc_id) {
    uint8_t x, y, c;
    const uint8_t *player_attrs = (lead_char == CHAR_PORKY)
        ? conv_attr_porky : conv_attr_korndy;
    const uint8_t *npc_attrs;

    if (npc_id == CONV_NPC_TV)            npc_attrs = conv_attr_tv;
    else if (npc_id == CONV_NPC_HEDGEHOG) npc_attrs = conv_attr_hedgehog;
    else                                  npc_attrs = conv_attr_pillowhead;

    /* Fill upper stage (20x11) with bright warm-cream backdrop (VRAM Bank 1, Pal 1) */
    for (y = 0; y < 11; y++) {
        for (x = 0; x < 20; x++) {
            uint8_t t = (y == 6) ? (uint8_t)(STAGE_TILE_BASE + 1) : STAGE_TILE_BASE;
            VBK_REG = VBK_TILES;
            set_bkg_tile_xy(x, y, t);
            VBK_REG = VBK_ATTRIBUTES;
            set_bkg_tile_xy(x, y, (uint8_t)(BKGF_BANK1 | 1U));
        }
    }

    /* Top-right NPC shaded perspective ground ellipse on row 7, cols 10..18 */
    for (c = 0; c < 9; c++) {
        VBK_REG = VBK_TILES;
        set_bkg_tile_xy((uint8_t)(10 + c), 7, (uint8_t)(STAGE_TILE_BASE + 2 + c));
        VBK_REG = VBK_ATTRIBUTES;
        set_bkg_tile_xy((uint8_t)(10 + c), 7, (uint8_t)(BKGF_BANK1 | 1U));
    }

    /* Top-right NPC front view (7x7 at cols 11..17, rows 0..6) */
    draw_7x7_char(11, 0, NPC_TILE_BASE, npc_attrs);

    /* Bottom-left Player over-the-shoulder back view (7x7 at cols 1..7, rows 4..10) */
    draw_7x7_char(1, 4, PLAYER_TILE_BASE, player_attrs);
}

void conv_view_run(uint8_t lead_char, uint8_t npc_id,
                   const DialoguePage *pages, uint8_t count,
                   int16_t saved_cam_x, int16_t saved_cam_y) {
    palette_color_t conv_pals[8 * 4];
    const palette_color_t *player_pals;
    const palette_color_t *npc_pals;
    uint8_t i, idx, prev_keys, keys, blink = 0, arrow_tile;
    static const int8_t bounce_y[6] = { -4, -2, -1, 0, 1, 0 };

    while (joypad() & (J_A | J_B)) {
        vsync();
    }

    /* 1. Classic GBC fade-to-white out of overworld */
    fade_out_white(bg_palettes, 8, spr_palettes, 7);

    DISPLAY_OFF;
    HIDE_WIN;
    HIDE_SPRITES;
    move_bkg(0, 0);

    /* 2. Stream perspective tiles from ROM Bank 2 into VRAM Bank 1 */
    VBK_REG = VBK_BANK_1;
    SWITCH_ROM(2);
    set_bkg_data(STAGE_TILE_BASE, 16, conv_stage_tiles);
    if (lead_char == CHAR_PORKY) {
        set_bkg_data(PLAYER_TILE_BASE, 49, conv_porky_back_tiles);
    } else {
        set_bkg_data(PLAYER_TILE_BASE, 49, conv_korndy_back_tiles);
    }
    if (npc_id == CONV_NPC_TV) {
        set_bkg_data(NPC_TILE_BASE, 49, conv_tv_tiles);
    } else if (npc_id == CONV_NPC_HEDGEHOG) {
        set_bkg_data(NPC_TILE_BASE, 49, conv_hedgehog_tiles);
    } else {
        set_bkg_data(NPC_TILE_BASE, 49, conv_pillowhead_tiles);
    }
    SWITCH_ROM(1);
    VBK_REG = VBK_BANK_0;

    /* 3. Assemble 8 conversation BG palettes */
    player_pals = (lead_char == CHAR_PORKY) ? conv_pal_porky : conv_pal_korndy;
    if (npc_id == CONV_NPC_TV)            npc_pals = conv_pal_tv;
    else if (npc_id == CONV_NPC_HEDGEHOG) npc_pals = conv_pal_hedgehog;
    else                                  npc_pals = conv_pal_pillowhead;

    for (i = 0; i < 4; i++) {
        conv_pals[0 * 4 + i] = bg_palettes[i];      /* Pal 0: Crisp Dialogue UI */
        conv_pals[1 * 4 + i] = conv_pal_stage[i];   /* Pal 1: Stage & Platform */
        conv_pals[7 * 4 + i] = bg_palettes[i];      /* Pal 7: Fallback */
    }
    for (i = 0; i < 8; i++) {
        conv_pals[2 * 4 + i] = player_pals[i];      /* Pal 2..3: Player Back */
    }
    for (i = 0; i < 12; i++) {
        conv_pals[4 * 4 + i] = npc_pals[i];         /* Pal 4..6: NPC Front */
    }

    /* 4. Draw stage + initial dialogue page while faded to white */
    draw_stage(lead_char, npc_id);
    draw_conv_dialogue_box(&pages[0]);

    /* Start completely white before turning display back on */
    apply_faded_palettes(conv_pals, 8, NULL, 0, 3, 0);
    SHOW_BKG;
    DISPLAY_ON;

    /* 5. Fade in from white + crisp subtle settle bounce */
    fade_in_white(conv_pals, 8, NULL, 0);
    for (i = 0; i < 6; i++) {
        vsync();
        move_bkg(0, (uint8_t)bounce_y[i]);
    }

    /* 6. Step through conversation pages */
    for (idx = 0; idx < count; idx++) {
        sfx_talk();
        if (idx > 0) {
            draw_conv_dialogue_box(&pages[idx]);
        }
        prev_keys = joypad();
        blink = 0;

        while (1) {
            vsync();
            blink++;
            if ((blink & 0x0F) == 0) {
                arrow_tile = (blink & 0x10) ? TILE_ARROW : TILE_SPACE;
                VBK_REG = VBK_TILES;
                set_bkg_tile_xy(BOX_W - 2, BOX_Y + BOX_H - 2, arrow_tile);
            }

            keys = joypad();
            if (((keys & (J_A | J_B)) != 0) && ((prev_keys & (J_A | J_B)) == 0)) {
                break;
            }
            prev_keys = keys;
        }
    }

    while (joypad() & (J_A | J_B)) {
        vsync();
    }

    /* 7. Fade out to white & cleanly restore overworld VRAM, map, scroll & sprites */
    fade_out_white(conv_pals, 8, NULL, 0);

    DISPLAY_OFF;
    HIDE_WIN;
    tiles_load_all_vram();
    map_load(map_current());
    move_bkg((uint8_t)saved_cam_x, (uint8_t)saved_cam_y);

    /* Restore white before turning display on, then fade back into overworld */
    apply_faded_palettes(bg_palettes, 8, spr_palettes, 7, 3, 0);
    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;

    fade_in_white(bg_palettes, 8, spr_palettes, 7);
}
