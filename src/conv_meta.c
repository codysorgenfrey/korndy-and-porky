#pragma bank 5
#include "conv_view.h"
#include "conv_art_meta.h"
#include "tiles.h"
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
