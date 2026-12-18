#include "conv_view.h"
#include "scripts.h"
#include "conv_stage.h"
#include "conv_korndy_back.h"
#include "conv_korndy_taxi.h"
#include "conv_korndy_duck.h"
#include "conv_korndy_pencil.h"
#include "conv_korndy_banana.h"
#include "conv_porky_back.h"
#include "conv_pillowhead.h"
#include "conv_tv.h"
#include "conv_hedgehog.h"
#include "conv_fluffy.h"
#include "conv_pasterick.h"
#include "conv_porky_front.h"
#include "conv_alexander.h"
#include "conv_brad.h"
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

static void draw_conv_dialogue_box(const DialoguePage *page) {
    uint8_t x, y, i, line_idx, col, box_pal;
    static const uint8_t text_rows[3] = { 2, 3, 4 };
    const char *p;

    /* Read speaker & text safely from ROM Bank 4 (SCRIPTS_BANK) */
    SWITCH_ROM(SCRIPTS_BANK);

    /* Action / narration cues (empty speaker) use the midnight-navy banner palette */
    box_pal = (page->speaker && page->speaker[0] != '\0') ? PAL_UI : PAL_TITLE;

    for (i = 0; i < BOX_W * BOX_H; i++) {
        box_tiles[i] = TILE_SPACE;
        box_attrs[i] = box_pal;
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

    SWITCH_ROM(1);

    VBK_REG = VBK_TILES;
    set_bkg_tiles(0, BOX_Y, BOX_W, BOX_H, box_tiles);
    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_tiles(0, BOX_Y, BOX_W, BOX_H, box_attrs);
    VBK_REG = VBK_TILES;
}

void conv_view_run(uint8_t lead_char, uint8_t npc_id,
                   uint8_t active_disguise, uint8_t rumble_page,
                   const DialoguePage *pages, uint8_t count,
                   int16_t saved_cam_x, int16_t saved_cam_y) {
    palette_color_t conv_pals[8 * 4];
    uint8_t i, idx, prev_keys, keys, blink = 0, arrow_tile;
    static const int8_t bounce_y[6] = { -4, -2, -1, 0, 1, 0 };
    static const int8_t quake_x[4]  = { -3, 3, -2, 2 };
    static const int8_t quake_y[4]  = {  2, -2, -3, 3 };

    while (joypad() & (J_A | J_B)) {
        vsync();
    }

    /* 1. Smooth fade-to-black out of overworld (LCD stays ON - zero white flash!) */
    screen_fade_out_black(tiles_bg_palettes_for_map(map_current()), 8, spr_palettes, 8);

    HIDE_WIN;
    HIDE_SPRITES;
    move_bkg(0, 0);

    /* 2. Stream perspective tiles from ROM Bank 2 into VRAM Bank 1 while screen is pitch black */
    VBK_REG = VBK_BANK_1;
    SWITCH_ROM(2);
    set_bkg_data(STAGE_TILE_BASE, 16, conv_stage_tiles);
    if (lead_char == CHAR_PORKY) {
        set_bkg_data(PLAYER_TILE_BASE, 49, conv_porky_back_tiles);
    } else if (active_disguise == DISGUISE_TAXI) {
        set_bkg_data(PLAYER_TILE_BASE, 49, conv_korndy_taxi_tiles);
    } else if (active_disguise == DISGUISE_DUCK) {
        set_bkg_data(PLAYER_TILE_BASE, 49, conv_korndy_duck_tiles);
    } else if (active_disguise == DISGUISE_PENCIL) {
        set_bkg_data(PLAYER_TILE_BASE, 49, conv_korndy_pencil_tiles);
    } else if (active_disguise == DISGUISE_BANANA) {
        set_bkg_data(PLAYER_TILE_BASE, 49, conv_korndy_banana_tiles);
    } else {
        set_bkg_data(PLAYER_TILE_BASE, 49, conv_korndy_back_tiles);
    }

    if (npc_id == CONV_NPC_TV) {
        set_bkg_data(NPC_TILE_BASE, 49, conv_tv_tiles);
    } else if (npc_id == CONV_NPC_HEDGEHOG) {
        set_bkg_data(NPC_TILE_BASE, 49, conv_hedgehog_tiles);
    } else if (npc_id == CONV_NPC_FLUFFY) {
        set_bkg_data(NPC_TILE_BASE, 49, conv_fluffy_tiles);
    } else if (npc_id == CONV_NPC_PASTERICK) {
        set_bkg_data(NPC_TILE_BASE, 49, conv_pasterick_tiles);
    } else if (npc_id == CONV_NPC_PORKY) {
        set_bkg_data(NPC_TILE_BASE, 49, conv_porky_front_tiles);
    } else if (npc_id == CONV_NPC_ALEXANDER) {
        set_bkg_data(NPC_TILE_BASE, 49, conv_alexander_tiles);
    } else if (npc_id == CONV_NPC_BRAD) {
        set_bkg_data(NPC_TILE_BASE, 49, conv_brad_tiles);
    } else {
        set_bkg_data(NPC_TILE_BASE, 49, conv_pillowhead_tiles);
    }
    SWITCH_ROM(1);
    VBK_REG = VBK_BANK_0;

    /* 3. Assemble 8 conversation BG palettes & draw stage (Bank 5) while palettes are black */
    conv_fill_palettes_banked(lead_char, npc_id, active_disguise, conv_pals);
    conv_draw_stage_banked(lead_char, npc_id, active_disguise);
    draw_conv_dialogue_box(&pages[0]);
    SHOW_BKG;

    /* 5. Smooth fade-in from black + subtle settle bounce */
    screen_fade_in_black(conv_pals, 8, NULL, 0);
    for (i = 0; i < 6; i++) {
        vsync();
        move_bkg(0, (uint8_t)bounce_y[i]);
    }

    /* 6. Step through conversation pages */
    {
    uint8_t active_npc = npc_id;
    for (idx = 0; idx < count; idx++) {
        uint8_t just_swapped_brad = 0;
        if (idx > 0) {
            /* Mid-campfire swap: when Brad strums/speaks in Alexander's exchange, show Brad! */
            if (active_npc == CONV_NPC_ALEXANDER) {
                uint8_t is_brad = 0;
                SWITCH_ROM(SCRIPTS_BANK);
                if (pages[idx].speaker && pages[idx].speaker[0] == 'B') {
                    is_brad = 1;
                } else if (pages[idx].text && pages[idx].text[0] == '(' &&
                           pages[idx].text[1] == 'B') {
                    is_brad = 1;
                }
                SWITCH_ROM(1);
                if (is_brad) {
                    active_npc = CONV_NPC_BRAD;
                    just_swapped_brad = 1;
                    VBK_REG = VBK_BANK_1;
                    SWITCH_ROM(2);
                    set_bkg_data(NPC_TILE_BASE, 49, conv_brad_tiles);
                    SWITCH_ROM(1);
                    VBK_REG = VBK_BANK_0;
                    conv_fill_palettes_banked(lead_char, CONV_NPC_BRAD, active_disguise, conv_pals);
                    conv_draw_stage_banked(lead_char, CONV_NPC_BRAD, active_disguise);
                    set_bkg_palette(0, 8, conv_pals);
                }
            }
            draw_conv_dialogue_box(&pages[idx]);
        }
        if (idx == rumble_page) {
            /* Dramatic Scene 4 seismic rumble & screen shake! */
            sfx_rumble();
            for (i = 0; i < 42; i++) {
                vsync();
                move_bkg((uint8_t)quake_x[i & 3], (uint8_t)quake_y[i & 3]);
            }
            vsync();
            move_bkg(0, 0);
        } else {
            if (npc_id == CONV_NPC_ALEXANDER && idx == 0) {
                /* Live Campfire PASTE(TM) Re-Application Gag:
                 * Portrait flashes beige & wobbles as PASTE(TM) tries to smooth it,
                 * then BOING! snaps right back to his unbroken-line face! */
                static const palette_color_t paste_beige[4] = {
                    RGB(31, 31, 29), RGB(26, 24, 20), RGB(20, 18, 14), RGB(9, 8, 6)
                };
                static const int8_t boing_y[6] = { -4, 3, -2, 1, -1, 0 };
                sfx_bump();
                set_bkg_palette(4, 1, paste_beige);
                set_bkg_palette(5, 1, paste_beige);
                set_bkg_palette(6, 1, paste_beige);
                for (i = 0; i < 16; i++) {
                    vsync();
                    move_bkg((uint8_t)((i & 2) ? 2 : -2), (uint8_t)((i & 1) ? 1 : -1));
                }
                vsync();
                set_bkg_palette(0, 8, conv_pals);
                sfx_pop();
                for (i = 0; i < 6; i++) {
                    vsync();
                    move_bkg(0, (uint8_t)boing_y[i]);
                }
            } else if (just_swapped_brad || (npc_id == CONV_NPC_BRAD && idx == 0)) {
                /* Bland C-major acoustic guitar chord strum when Brad chimes in */
                sfx_strum();
            } else if (npc_id == CONV_NPC_PASTERICK && idx == 2) {
                /* Cold corporate palette glitch flash (~6 frames) before snapping back */
                static const palette_color_t corp_glitch[4] = {
                    RGB(26, 30, 31), RGB(14, 21, 26), RGB(5, 10, 16), RGB(1, 2, 5)
                };
                set_bkg_palette(1, 1, corp_glitch);
                set_bkg_palette(4, 1, corp_glitch);
                set_bkg_palette(5, 1, corp_glitch);
                set_bkg_palette(6, 1, corp_glitch);
                for (i = 0; i < 6; i++) {
                    vsync();
                    move_bkg((uint8_t)((i & 1) ? 2 : -2), 0);
                }
                vsync();
                move_bkg(0, 0);
                set_bkg_palette(0, 8, conv_pals);
                sfx_talk();
            } else {
                sfx_talk();
            }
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
    }

    while (joypad() & (J_A | J_B)) {
        vsync();
    }

    /* 7. Smooth fade-to-black & restore overworld VRAM, map, scroll & sprites with LCD ON */
    screen_fade_out_black(conv_pals, 8, NULL, 0);

    HIDE_WIN;
    tiles_load_vram_data();
    map_load(map_current());
    move_bkg((uint8_t)saved_cam_x, (uint8_t)saved_cam_y);
    SHOW_BKG;
    SHOW_SPRITES;

    /* Smooth fade back into overworld from black */
    screen_fade_in_black(tiles_bg_palettes_for_map(map_current()), 8, spr_palettes, 8);
}
