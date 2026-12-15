#include "dialogue.h"
#include "map_burrowen.h"
#include "tiles.h"
#include "sound.h"
#include <gb/gb.h>
#include <gb/cgb.h>

#define WIN_W 20
#define WIN_H 6

/* --- Character-Specific & World Dialogue Scripts --- */

static const DialoguePage dlg_pillowhead_korndy[] = {
    { "PILLOWHEAD", "HEY KORNDY! GRAB A SEAT & COFFEE. MY TV GIRLFRIEND SAYS HI." },
    { "KORNDY",     "MORNIN' PILLOWHEAD! TIME TO RADIATE HIGH-FRUCTOSE CHARISMA!" },
    { "PILLOWHEAD", "THAT'S THE SPIRIT. HEAR THEY HAVE FREE SAMPLES NORTH AT THE MARKET." },
};

static const DialoguePage dlg_pillowhead_porky[] = {
    { "PILLOWHEAD", "OH. COOL. SO YOU TWO ARE A 'DUO' NOW. NEAT." },
    { "PILLOWHEAD", "JUST SO YOU KNOW, I'VE BEEN KORNDY'S BEST FRIEND SINCE '98." },
    { "MR. PORKY",  "..." },
};

static const DialoguePage dlg_tv_korndy[] = {
    { "PINK PILLOW", "HI KORNDY! * TELL PILLOWHEAD HIS COFFEE IS GETTING COLD." },
    { "PINK PILLOW", "WE'RE HEADING TO THE FARMERS MARKET SOON FOR FREE SAMPLES!" },
};

static const DialoguePage dlg_tv_porky[] = {
    { "PINK PILLOW", "OH! HELLO BIG GUY! * NICE MUSCLES. VERY STOIC." },
    { "MR. PORKY",   "..." },
};

static const DialoguePage dlg_hedgehog_korndy[] = {
    { "HEDGEHOG", "SNIFF SNIFF... COMPLETELY UNBOTHERED." },
    { "KORNDY",   "NOT A QUILL OUT OF PLACE, LITTLE KING!" },
};

static const DialoguePage dlg_hedgehog_porky[] = {
    { "HEDGEHOG",  "CONTENT HEDGEHOG NOISES! *" },
    { "MR. PORKY", "..." },
};

static const DialoguePage dlg_signpost[] = {
    { "BURROWEN SIGN", "BURROWEN - QUILVANE'S COZIEST STARTER HUB!" },
    { "BURROWEN SIGN", "NORTH: FARMERS MARKET. ONWARD TO BRAMBLOS, URCHMERE & SNOUTIA." },
    { "DUO TIP",       "PRESS SELECT ANYTIME TO SWAP LEAD BETWEEN KORNDY & MR. PORKY!" },
};

static const DialoguePage dlg_house[] = {
    { "KORNDY'S HOME", "KORNDY'S BUNGALOW. LOUD HEAVY METAL ECHOES FAINTLY INSIDE." },
    { "DOOR NOTE",     "'NEVER PRESS THE POPCORN BUTTON ON THE MICROWAVE. EVER.'" },
};

static const DialoguePage dlg_north_exit[] = {
    { "NORTH TRAIL", "NORTH TO BURROWEN FARMERS MARKET! FREE SAMPLES AHEAD..." },
    { "NORTH TRAIL", "FLUFFY'S GATE & PASTERICK'S PASTE BOOTH COMING IN MILESTONE 2!" },
};

static uint8_t win_buf[WIN_W * WIN_H];
static uint8_t win_attr[WIN_W * WIN_H];

static void draw_page(const DialoguePage *page) {
    uint8_t x, y, i, line, col;
    const char *p;

    /* Fill interior with spaces and UI palette */
    for (i = 0; i < WIN_W * WIN_H; i++) {
        win_buf[i] = TILE_SPACE;
        win_attr[i] = PAL_UI;
    }

    /* Draw box border */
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

    /* Word-wrap body across up to 4 lines (rows 1..4, cols 1..18) */
    line = 1;
    col = 1;
    p = page->text;
    while (*p && line <= 4) {
        /* Skip leading spaces on a new line */
        if (col == 1) {
            while (*p == ' ') p++;
        }
        if (!*p) break;

        /* Measure next word length */
        uint8_t wlen = 0;
        while (p[wlen] && p[wlen] != ' ') wlen++;

        /* Wrap if word won't fit on current line */
        if (col > 1 && col + wlen > WIN_W - 1) {
            line++;
            col = 1;
            if (line > 4) break;
        }

        /* Write word */
        for (i = 0; i < wlen && col < WIN_W - 1; i++) {
            win_buf[line * WIN_W + col] = char_to_tile(p[i]);
            col++;
        }
        p += wlen;

        /* Space after word */
        if (*p == ' ') {
            if (col < WIN_W - 1) {
                win_buf[line * WIN_W + col] = TILE_SPACE;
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

static void run_dialogue(const DialoguePage *pages, uint8_t count) {
    uint8_t idx, prev_keys, keys;
    uint8_t blink = 0;
    uint8_t arrow_tile;

    /* Wait until A/B released before starting */
    while (joypad() & (J_A | J_B)) {
        vsync();
    }

    move_win(7, 96);
    SHOW_WIN;

    for (idx = 0; idx < count; idx++) {
        sfx_talk();
        draw_page(&pages[idx]);
        prev_keys = joypad();

        while (1) {
            vsync();
            blink++;
            /* Blinking advance arrow at bottom-right inside border */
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
    HIDE_WIN;
}

void dialogue_show_interaction(uint8_t interact_id, uint8_t lead_char) {
    switch (interact_id) {
        case INTERACT_PILLOWHEAD:
            if (lead_char == CHAR_KORNDY) {
                run_dialogue(dlg_pillowhead_korndy, 3);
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
