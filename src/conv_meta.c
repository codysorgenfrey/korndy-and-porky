#pragma bank 5
#include "conv_view.h"
#include "conv_art_meta.h"
#include "tiles.h"
#include "dialogue.h"
#include "scripts.h"
#include "map_burrowen.h"
#include "sound.h"
#include <gb/gb.h>
#include <gb/cgb.h>

#define STAGE_TILE_BASE   0
#define PLAYER_TILE_BASE 16
#define NPC_TILE_BASE    65

static void draw_7x7_char_b5(uint8_t gx0, uint8_t gy0, uint8_t tile_base,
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

static const uint8_t *korndy_attrs_b5(uint8_t active_disguise) {
    switch (active_disguise) {
        case DISGUISE_TAXI:   return conv_attr_korndy_taxi;
        case DISGUISE_DUCK:   return conv_attr_korndy_duck;
        case DISGUISE_PENCIL: return conv_attr_korndy_pencil;
        case DISGUISE_BANANA: return conv_attr_korndy_banana;
        default:              return conv_attr_korndy;
    }
}

void conv_draw_stage_banked(uint8_t lead_char, uint8_t npc_id,
                            uint8_t active_disguise) BANKED {
    uint8_t x, y, c;
    const uint8_t *player_attrs = (lead_char == CHAR_PORKY)
        ? conv_attr_porky : korndy_attrs_b5(active_disguise);
    const uint8_t *npc_attrs;

    if (npc_id == CONV_NPC_TV)             npc_attrs = conv_attr_tv;
    else if (npc_id == CONV_NPC_HEDGEHOG)  npc_attrs = conv_attr_hedgehog;
    else if (npc_id == CONV_NPC_FLUFFY)    npc_attrs = conv_attr_fluffy;
    else if (npc_id == CONV_NPC_PASTERICK) npc_attrs = conv_attr_pasterick;
    else if (npc_id == CONV_NPC_PORKY)     npc_attrs = conv_attr_porky_front;
    else if (npc_id == CONV_NPC_ALEXANDER) npc_attrs = conv_attr_alexander;
    else if (npc_id == CONV_NPC_BRAD)      npc_attrs = conv_attr_brad;
    else                                   npc_attrs = conv_attr_pillowhead;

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
    draw_7x7_char_b5(11, 0, NPC_TILE_BASE, npc_attrs);

    /* Bottom-left Player over-the-shoulder back view (7x7 at cols 1..7, rows 4..10) */
    draw_7x7_char_b5(1, 4, PLAYER_TILE_BASE, player_attrs);
}

void conv_fill_palettes_banked(uint8_t lead_char, uint8_t npc_id,
                               uint8_t active_disguise,
                               palette_color_t *conv_pals) BANKED {
    const palette_color_t *player_pals;
    const palette_color_t *npc_pals;
    const palette_color_t *disg_pal = NULL;
    uint8_t i;

    for (i = 0; i < 4; i++) {
        conv_pals[0 * 4 + i] = bg_palettes[i];          /* Pal 0: Crisp Dialogue UI */
        conv_pals[1 * 4 + i] = conv_pal_stage[i];       /* Pal 1: Stage & Platform */
        conv_pals[7 * 4 + i] = bg_palettes[7 * 4 + i];  /* Pal 7: Narration Banner */
    }

    player_pals = (lead_char == CHAR_PORKY) ? conv_pal_porky : conv_pal_korndy;
    for (i = 0; i < 8; i++) {
        conv_pals[2 * 4 + i] = player_pals[i];      /* Pal 2..3: Player Back */
    }

    if (lead_char == CHAR_KORNDY) {
        if (active_disguise == DISGUISE_TAXI)        disg_pal = conv_pal_disguise_taxi;
        else if (active_disguise == DISGUISE_DUCK)   disg_pal = conv_pal_disguise_duck;
        else if (active_disguise == DISGUISE_PENCIL) disg_pal = conv_pal_disguise_pencil;
        else if (active_disguise == DISGUISE_BANANA) disg_pal = conv_pal_disguise_banana;
    }
    if (disg_pal != NULL) {
        for (i = 0; i < 4; i++) {
            conv_pals[3 * 4 + i] = disg_pal[i];     /* Pal 3: Active Disguise Overlay */
        }
    }

    if (npc_id == CONV_NPC_TV)             npc_pals = conv_pal_tv;
    else if (npc_id == CONV_NPC_HEDGEHOG)  npc_pals = conv_pal_hedgehog;
    else if (npc_id == CONV_NPC_FLUFFY)    npc_pals = conv_pal_fluffy;
    else if (npc_id == CONV_NPC_PASTERICK) npc_pals = conv_pal_pasterick;
    else if (npc_id == CONV_NPC_PORKY)     npc_pals = conv_pal_porky_front;
    else if (npc_id == CONV_NPC_ALEXANDER) npc_pals = conv_pal_alexander;
    else if (npc_id == CONV_NPC_BRAD)      npc_pals = conv_pal_brad;
    else                                   npc_pals = conv_pal_pillowhead;
    for (i = 0; i < 12; i++) {
        conv_pals[4 * 4 + i] = npc_pals[i];         /* Pal 4..6: NPC Front */
    }
}

void conv_page_fx_banked(uint8_t npc_id, uint8_t idx, uint8_t just_swapped_brad,
                         const palette_color_t *conv_pals) BANKED {
    uint8_t i;
    if (npc_id == CONV_NPC_ALEXANDER && idx == 0) {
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
        sfx_strum();
    } else if (npc_id == CONV_NPC_PASTERICK && idx == 2) {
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

void dialogue_show_interaction(uint8_t interact_id, uint8_t lead_char,
                               uint8_t megaphone_heard, uint8_t active_disguise,
                               int16_t cam_x, int16_t cam_y) BANKED {
    (void)megaphone_heard;
    switch (interact_id) {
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
        case INTERACT_TOWNIE1:       dialogue_show_pages(dlg_townie1, 2); break;
        case INTERACT_TOWNIE2:       dialogue_show_pages(dlg_townie2, 2); break;
        case INTERACT_TOWNIE3:       dialogue_show_pages(dlg_townie3, 2); break;
        case INTERACT_SIGNPOST:      dialogue_show_pages(dlg_signpost, 2); break;
        case INTERACT_MARKET_SIGN:   dialogue_show_pages(dlg_market_sign, 2); break;
        case INTERACT_PASTE_SIGN:    dialogue_show_pages(dlg_paste_sign, 1); break;
        case INTERACT_MAILBOX:       dialogue_show_pages(dlg_paste_mailbox, 1); break;
        case INTERACT_STALL_BREW:    dialogue_show_pages(dlg_stall_brew, 1); break;
        case INTERACT_STALL_KNITS:   dialogue_show_pages(dlg_stall_knits, 1); break;
        case INTERACT_STALL_JAM:     dialogue_show_pages(dlg_stall_jam, 1); break;
        case INTERACT_STALL_CORN:    dialogue_show_pages(dlg_stall_corn, 1); break;
        case INTERACT_HOUSE:         dialogue_show_pages(dlg_mailbox, 1); break;
        case INTERACT_NORTH_EXIT:    dialogue_show_pages(dlg_north_before_coffee, 1); break;
        case INTERACT_POSTER:        dialogue_show_pages(dlg_poster, 2); break;
        case INTERACT_PHOTO:         dialogue_show_pages(dlg_photo, 2); break;
        case INTERACT_BED:           dialogue_show_pages(dlg_bed, 1); break;
        case INTERACT_EMPTY_CRATE:
            if (map_current() == MAP_BRAMBLOS_CAMP) dialogue_show_pages(dlg_camp_empty_crate, 1);
            else                                    dialogue_show_pages(dlg_empty_crate, 1);
            break;
        case INTERACT_RIFT_PATCH:    dialogue_show_pages(dlg_rift_patch, 1); break;
        case INTERACT_BRIDGE_SIGN:   dialogue_show_pages(dlg_bridge_sign, 1); break;
        case INTERACT_BRAMBLOS_SIGN: dialogue_show_pages(dlg_bramblos_sign, 1); break;
        case INTERACT_CAMP_NOTICE:   dialogue_show_pages(dlg_camp_notice, 1); break;
        case INTERACT_PASTE_DRUM:    dialogue_show_pages(dlg_paste_drum, 2); break;
        case INTERACT_TAPPED_TREE:   dialogue_show_pages(dlg_tapped_tree, 1); break;
        case INTERACT_TENT:          dialogue_show_pages(dlg_camp_tent, 1); break;
        case INTERACT_CAMPFIRE:      dialogue_show_pages(dlg_camp_fire, 1); break;
        case INTERACT_CAMP_HEDGEHOG:
            conv_view_run(lead_char, CONV_NPC_HEDGEHOG, active_disguise, CONV_NO_RUMBLE,
                          dlg_camp_hedgehogs, 6, cam_x, cam_y);
            break;
        case INTERACT_RAVINE_BLOCK:  dialogue_show_pages(dlg_ravine_block, 2); break;
        case INTERACT_RAVINE_SIGN:   dialogue_show_pages(dlg_ravine_sign, 1); break;
        case INTERACT_RAVINE_SWITCH:
            if (map_is_ravine_bridge_dropped()) dialogue_show_pages(dlg_ravine_switch_dn, 1);
            else                                dialogue_show_pages(dlg_ravine_switch_up, 1);
            break;
        case INTERACT_RAVINE_HH:     dialogue_show_pages(dlg_ravine_hh, 2); break;
        case INTERACT_DEPOT_GATE:    dialogue_show_pages(dlg_depot_gate, 2); break;
        default:
            break;
    }
}
