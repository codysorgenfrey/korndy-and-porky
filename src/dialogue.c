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

void dialogue_show_interaction(uint8_t interact_id, uint8_t lead_char,
                               uint8_t megaphone_heard, uint8_t active_disguise,
                               int16_t cam_x, int16_t cam_y) {
    (void)megaphone_heard;
    switch (interact_id) {
        /* Character conversations -> Zoomed-in Pokemon Crystal perspective view */
        case INTERACT_PILLOWHEAD:
            if (lead_char == CHAR_PORKY) {
                if (map_current() == MAP_BRAMBLOS_CAMP) {
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD, active_disguise, CONV_NO_RUMBLE,
                                  dlg_camp_pillowhead_porky, 3, cam_x, cam_y);
                } else {
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD, active_disguise, CONV_NO_RUMBLE,
                                  dlg_pillowhead_porky, 3, cam_x, cam_y);
                }
            }
            break;
        case INTERACT_TV:
            if (map_current() == MAP_MARKET) {
                conv_view_run(lead_char, CONV_NPC_TV, active_disguise, CONV_NO_RUMBLE,
                              dlg_market_tv, 2, cam_x, cam_y);
            } else if (lead_char == CHAR_KORNDY) {
                conv_view_run(lead_char, CONV_NPC_TV, active_disguise, CONV_NO_RUMBLE,
                              dlg_tv_korndy, 2, cam_x, cam_y);
            } else {
                conv_view_run(lead_char, CONV_NPC_TV, active_disguise, CONV_NO_RUMBLE,
                              dlg_tv_porky, 2, cam_x, cam_y);
            }
            break;
        case INTERACT_HEDGEHOG:
            if (lead_char == CHAR_KORNDY) {
                conv_view_run(lead_char, CONV_NPC_HEDGEHOG, active_disguise, CONV_NO_RUMBLE,
                              dlg_hedgehog_korndy, 2, cam_x, cam_y);
            } else {
                conv_view_run(lead_char, CONV_NPC_HEDGEHOG, active_disguise, CONV_NO_RUMBLE,
                              dlg_hedgehog_porky, 2, cam_x, cam_y);
            }
            break;
        case INTERACT_TABLE_HEDGEHOG:
            conv_view_run(lead_char, CONV_NPC_HEDGEHOG, active_disguise, CONV_NO_RUMBLE,
                          dlg_table_hedgehog, 3, cam_x, cam_y);
            break;

        /* Market PASTE(TM) Show-Don't-Tell Townies */
        case INTERACT_TOWNIE1:
            run_dialogue(dlg_townie1, 2);
            break;
        case INTERACT_TOWNIE2:
            run_dialogue(dlg_townie2, 2);
            break;
        case INTERACT_TOWNIE3:
            run_dialogue(dlg_townie3, 2);
            break;

        /* Object / sign inspections -> Snappy full-width overworld text box */
        case INTERACT_SIGNPOST:
            run_dialogue(dlg_signpost, 2);
            break;
        case INTERACT_MARKET_SIGN:
            run_dialogue(dlg_market_sign, 2);
            break;
        case INTERACT_PASTE_SIGN:
            run_dialogue(dlg_paste_sign, 1);
            break;
        case INTERACT_MAILBOX:
            run_dialogue(dlg_paste_mailbox, 1);
            break;
        case INTERACT_STALL_BREW:
            run_dialogue(dlg_stall_brew, 1);
            break;
        case INTERACT_STALL_KNITS:
            run_dialogue(dlg_stall_knits, 1);
            break;
        case INTERACT_STALL_JAM:
            run_dialogue(dlg_stall_jam, 1);
            break;
        case INTERACT_STALL_CORN:
            run_dialogue(dlg_stall_corn, 1);
            break;
        case INTERACT_HOUSE:
            run_dialogue(dlg_mailbox, 1);
            break;
        case INTERACT_NORTH_EXIT:
            run_dialogue(dlg_north_before_coffee, 1);
            break;
        case INTERACT_POSTER:
            run_dialogue(dlg_poster, 2);
            break;
        case INTERACT_PHOTO:
            run_dialogue(dlg_photo, 2);
            break;
        case INTERACT_BED:
            run_dialogue(dlg_bed, 1);
            break;
        case INTERACT_EMPTY_CRATE:
            if (map_current() == MAP_BRAMBLOS_CAMP) {
                run_dialogue(dlg_camp_empty_crate, 1);
            } else {
                run_dialogue(dlg_empty_crate, 1);
            }
            break;
        case INTERACT_RIFT_PATCH:
            run_dialogue(dlg_rift_patch, 1);
            break;
        case INTERACT_BRIDGE_SIGN:
            run_dialogue(dlg_bridge_sign, 1);
            break;
        case INTERACT_BRAMBLOS_SIGN:
            run_dialogue(dlg_bramblos_sign, 1);
            break;
        case INTERACT_CAMP_NOTICE:
            run_dialogue(dlg_camp_notice, 1);
            break;
        case INTERACT_PASTE_DRUM:
            run_dialogue(dlg_paste_drum, 2);
            break;
        case INTERACT_TAPPED_TREE:
            run_dialogue(dlg_tapped_tree, 1);
            break;
        case INTERACT_TENT:
            run_dialogue(dlg_camp_tent, 1);
            break;
        case INTERACT_CAMPFIRE:
            run_dialogue(dlg_camp_fire, 1);
            break;
        case INTERACT_CAMP_HEDGEHOG:
            conv_view_run(lead_char, CONV_NPC_HEDGEHOG, active_disguise, CONV_NO_RUMBLE,
                          dlg_camp_hedgehogs, 6, cam_x, cam_y);
            break;
        case INTERACT_RAVINE_BLOCK:
            run_dialogue(dlg_ravine_block, 2);
            break;
        case INTERACT_RAVINE_SIGN:
            run_dialogue(dlg_ravine_sign, 1);
            break;
        case INTERACT_RAVINE_SWITCH:
            if (map_is_ravine_bridge_dropped()) {
                run_dialogue(dlg_ravine_switch_dn, 1);
            } else {
                run_dialogue(dlg_ravine_switch_up, 1);
            }
            break;
        case INTERACT_RAVINE_HH:
            run_dialogue(dlg_ravine_hh, 2);
            break;
        case INTERACT_DEPOT_GATE:
            run_dialogue(dlg_depot_gate, 2);
            break;
        default:
            break;
    }
}
