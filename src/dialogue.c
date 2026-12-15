#include "dialogue.h"
#include "map_burrowen.h"
#include "tiles.h"
#include "sound.h"
#include <gb/gb.h>
#include <gb/cgb.h>

#define WIN_W 20
#define WIN_H 7

/* --- Character-Specific & World Dialogue Scripts (with 32x32 Portraits) --- */

static const DialoguePage dlg_pillowhead_korndy[] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "HEY KORNDY! GRAB A SEAT & COFFEE." },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "MY TV HONEY SAYS HI!" },
    { "KORNDY",     PORTRAIT_KORNDY,     "MORNIN' PAL! PURE GOLDEN CHARISMA!" },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "FREE SAMPLES UP NORTH AT THE MARKET!" },
};

static const DialoguePage dlg_pillowhead_porky[] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "OH. COOL. SO YOU TWO ARE A 'DUO' NOW." },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "NEAT. I'VE BEEN HIS PAL SINCE '98." },
    { "MR. PORKY",  PORTRAIT_PORKY,      "..." },
};

static const DialoguePage dlg_tv_korndy[] = {
    { "PINK PILLOW", PORTRAIT_TV, "HI KORNDY! * HIS COFFEE IS COLD!" },
    { "PINK PILLOW", PORTRAIT_TV, "WE'RE OFF TO THE MARKET SOON! *" },
};

static const DialoguePage dlg_tv_porky[] = {
    { "PINK PILLOW", PORTRAIT_TV,    "OH! HELLO BIG GUY! * VERY STOIC." },
    { "MR. PORKY",   PORTRAIT_PORKY, "..." },
};

static const DialoguePage dlg_hedgehog_korndy[] = {
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "SNIFF SNIFF. TOTALLY UNBOTHERED." },
    { "KORNDY",   PORTRAIT_KORNDY,   "NOT A QUILL OUT OF PLACE, KING!" },
};

static const DialoguePage dlg_hedgehog_porky[] = {
    { "HEDGEHOG",  PORTRAIT_HEDGEHOG, "CALM HEDGEHOG NOISES! *" },
    { "MR. PORKY", PORTRAIT_PORKY,    "..." },
};

static const DialoguePage dlg_signpost[] = {
    { "BURROWEN SIGN", PORTRAIT_NONE, "BURROWEN - QUILVANE'S COZIEST STARTER HUB!" },
    { "BURROWEN SIGN", PORTRAIT_NONE, "NORTH: MARKET, BRAMBLOS, URCHMERE & SNOUTIA." },
    { "DUO TIP",       PORTRAIT_NONE, "PRESS SELECT TO SWAP KORNDY & MR. PORKY!" },
};

static const DialoguePage dlg_house[] = {
    { "KORNDY'S HOME", PORTRAIT_NONE, "KORNDY'S BUNGALOW. METAL MUSIC ECHOES INSIDE." },
    { "DOOR NOTE",     PORTRAIT_NONE, "'NEVER PRESS THE POPCORN BUTTON. EVER.'" },
};

static const DialoguePage dlg_north_exit[] = {
    { "NORTH TRAIL", PORTRAIT_NONE, "NORTH TO BURROWEN FARMERS MARKET!" },
    { "NORTH TRAIL", PORTRAIT_NONE, "FLUFFY'S GATE & PASTERICK COMING SOON!" },
};

static uint8_t win_buf[WIN_W * WIN_H];
static uint8_t win_attr[WIN_W * WIN_H];

static uint8_t portrait_palette(uint8_t pid) {
    switch (pid) {
        case PORTRAIT_KORNDY:     return PAL_WOOD;
        case PORTRAIT_PORKY:      return PAL_TV;
        case PORTRAIT_PILLOWHEAD: return PAL_HOUSE;
        case PORTRAIT_TV:         return PAL_TV;
        case PORTRAIT_HEDGEHOG:   return PAL_WOOD;
        default:                  return PAL_UI;
    }
}

static void draw_page(const DialoguePage *page) {
    uint8_t x, y, i, line_idx, col, text_start_col;
    static const uint8_t text_rows[3] = { 2, 3, 4 };
    const char *p;

    /* Fill interior with spaces and UI palette */
    for (i = 0; i < WIN_W * WIN_H; i++) {
        win_buf[i] = TILE_SPACE;
        win_attr[i] = PAL_UI;
    }

    /* Draw double-framed RPG box border */
    win_buf[0] = TILE_BOX_TL;
    win_buf[WIN_W - 1] = TILE_BOX_TR;
    win_buf[(WIN_H - 1) * WIN_W] = TILE_BOX_BL;
    win_buf[WIN_H * WIN_W - 1] = TILE_BOX_BR;
    for (x = 1; x < WIN_W - 1; x++) {
        win_buf[x] = TILE_BOX_T;
        win_buf[(WIN_H - 1) * WIN_W + x] = TILE_BOX_B;
    }
    for (y = 1; y < WIN_H - 1; y++) {
        win_buf[y * WIN_W] = TILE_BOX_L;
        win_buf[y * WIN_W + (WIN_W - 1)] = TILE_BOX_R;
    }

    /* Speaker name embedded in top border */
    if (page->speaker && page->speaker[0] != '\0') {
        col = 2;
        win_buf[col++] = TILE_SPACE;
        for (p = page->speaker; *p && col < WIN_W - 3; p++) {
            win_buf[col++] = char_to_tile(*p);
        }
        win_buf[col] = TILE_SPACE;
    }

    /* Optional 32x32 Close-Up Portrait (VRAM Bank 1) + vertical divider */
    if (page->portrait_id != PORTRAIT_NONE) {
        uint8_t pbase = (uint8_t)(page->portrait_id * 16);
        uint8_t pattr = (uint8_t)(BKGF_BANK1 | portrait_palette(page->portrait_id));
        for (y = 0; y < 4; y++) {
            for (x = 0; x < 4; x++) {
                uint8_t idx = (uint8_t)((y + 1) * WIN_W + (x + 1));
                win_buf[idx]  = (uint8_t)(pbase + y * 4 + x);
                win_attr[idx] = pattr;
            }
        }
        for (y = 1; y < WIN_H - 1; y++) {
            win_buf[y * WIN_W + 5] = TILE_BOX_DIV;
        }
        text_start_col = 6;
    } else {
        text_start_col = 1;
    }

    /* Word-wrap body across 3 consecutive lines (rows 2, 3, 4; row 1 top margin, row 5 bottom margin) */
    line_idx = 0;
    col = text_start_col;
    p = page->text;
    while (*p && line_idx < 3) {
        if (col == text_start_col) {
            while (*p == ' ') p++;
        }
        if (!*p) break;

        uint8_t wlen = 0;
        while (p[wlen] && p[wlen] != ' ') wlen++;

        if (col > text_start_col && col + wlen > WIN_W - 1) {
            line_idx++;
            col = text_start_col;
            if (line_idx >= 3) break;
        }

        for (i = 0; i < wlen && col < WIN_W - 1; i++) {
            win_buf[text_rows[line_idx] * WIN_W + col] = char_to_tile(p[i]);
            col++;
        }
        p += wlen;

        if (*p == ' ') {
            if (col < WIN_W - 1) {
                win_buf[text_rows[line_idx] * WIN_W + col] = TILE_SPACE;
                col++;
            }
            p++;
        }
    }

    VBK_REG = VBK_TILES;
    set_win_tiles(0, 0, WIN_W, WIN_H, win_buf);
    VBK_REG = VBK_ATTRIBUTES;
    set_win_tiles(0, 0, WIN_W, WIN_H, win_attr);
    VBK_REG = VBK_TILES;
}

static void dialogue_stat_isr(void) {
    HIDE_SPRITES;
}

static void dialogue_vbl_isr(void) {
    SHOW_SPRITES;
}

static void run_dialogue(const DialoguePage *pages, uint8_t count) {
    uint8_t idx, prev_keys, keys;
    uint8_t blink = 0;
    uint8_t arrow_tile;

    /* Wait until A/B released before starting */
    while (joypad() & (J_A | J_B)) {
        vsync();
    }

    vsync();
    move_win(7, 88);
    CRITICAL {
        LYC_REG = 87;
        STAT_REG |= STATF_LYC;
        add_LCD(dialogue_stat_isr);
        add_VBL(dialogue_vbl_isr);
        set_interrupts(VBL_IFLAG | LCD_IFLAG);
    }
    SHOW_WIN;

    for (idx = 0; idx < count; idx++) {
        sfx_talk();
        draw_page(&pages[idx]);
        prev_keys = joypad();

        while (1) {
            vsync();
            blink++;
            /* Blinking advance arrow cleanly placed in bottom-right padding row (row 5) */
            if ((blink & 0x0F) == 0) {
                arrow_tile = (blink & 0x10) ? TILE_ARROW : TILE_SPACE;
                VBK_REG = VBK_TILES;
                set_win_tile_xy(WIN_W - 2, WIN_H - 2, arrow_tile);
            }

            keys = joypad();
            if (((keys & (J_A | J_B)) != 0) && ((prev_keys & (J_A | J_B)) == 0)) {
                break;
            }
            prev_keys = keys;
        }
    }

    /* Wait for release so A doesn't immediately re-trigger dialogue */
    while (joypad() & (J_A | J_B)) {
        vsync();
    }
    vsync();
    HIDE_WIN;
    CRITICAL {
        STAT_REG &= (uint8_t)~STATF_LYC;
        set_interrupts(VBL_IFLAG);
        remove_LCD(dialogue_stat_isr);
        remove_VBL(dialogue_vbl_isr);
        SHOW_SPRITES;
    }
}

void dialogue_show_interaction(uint8_t interact_id, uint8_t lead_char) {
    switch (interact_id) {
        case INTERACT_PILLOWHEAD:
            if (lead_char == CHAR_KORNDY) {
                run_dialogue(dlg_pillowhead_korndy, 4);
            } else {
                run_dialogue(dlg_pillowhead_porky, 3);
            }
            break;
        case INTERACT_TV:
            if (lead_char == CHAR_KORNDY) {
                run_dialogue(dlg_tv_korndy, 2);
            } else {
                run_dialogue(dlg_tv_porky, 2);
            }
            break;
        case INTERACT_HEDGEHOG:
            if (lead_char == CHAR_KORNDY) {
                run_dialogue(dlg_hedgehog_korndy, 2);
            } else {
                run_dialogue(dlg_hedgehog_porky, 2);
            }
            break;
        case INTERACT_SIGNPOST:
            run_dialogue(dlg_signpost, 3);
            break;
        case INTERACT_HOUSE:
            run_dialogue(dlg_house, 2);
            break;
        case INTERACT_NORTH_EXIT:
            run_dialogue(dlg_north_exit, 2);
            break;
        default:
            break;
    }
}
