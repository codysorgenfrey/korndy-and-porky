#include "dialogue.h"
#include "scripts.h"
#include "conv_view.h"
#include "map_burrowen.h"
#include "tiles.h"
#include "sound.h"
#include <gb/gb.h>
#include <gb/cgb.h>

#define WIN_W 20
#define WIN_H 7

static uint8_t win_buf[WIN_W * WIN_H];
static uint8_t win_attr[WIN_W * WIN_H];

static void draw_page(const DialoguePage *page) {
    uint8_t x, y, i, line_idx, col, box_pal;
    uint8_t prev_bank = _current_bank;
    static const uint8_t text_rows[3] = { 2, 3, 4 };
    const char *p;

    /* Read speaker & text safely from ROM Bank 4 (SCRIPTS_BANK) */
    SWITCH_ROM(SCRIPTS_BANK);

    /* Action / narration cues (empty speaker) use the midnight-navy banner palette */
    box_pal = (page->speaker && page->speaker[0] != '\0') ? PAL_UI : PAL_TITLE;

    /* Fill interior with spaces and box palette */
    for (i = 0; i < WIN_W * WIN_H; i++) {
        win_buf[i] = TILE_SPACE;
        win_attr[i] = box_pal;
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

    /* Clean full-width word-wrap across rows 2, 3, 4 */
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

        if (col > 1 && col + wlen > WIN_W - 1) {
            line_idx++;
            col = 1;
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

    SWITCH_ROM(prev_bank);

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

void dialogue_show_pages(const DialoguePage *pages, uint8_t count) {
    run_dialogue(pages, count);
}
