#pragma bank 6

#include "boss_fluffy.h"
#include "tiles.h"
#include "sound.h"
#include "dialogue.h"
#include "conv_view.h"
#include "map_burrowen.h"
#include "scripts.h"
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

/* =========================================================================
 * 0. PURE-OAM OVERWORLD SPRITE HELPERS (Moved to Bank 6 to save Bank 0)
 * ========================================================================= */
static uint8_t dir_to_frame_index(uint8_t dir, uint8_t step) {
    if (dir == DIR_DOWN) return step ? 1 : 0;
    if (dir == DIR_UP)   return step ? 3 : 2;
    return step ? 5 : 4;
}

uint8_t draw_16x16_npc(uint8_t oam, uint8_t base_tile, uint8_t prop,
                       int16_t sx, int16_t sy) BANKED {
    if (sx < -16 || sx >= 168 || sy < -16 || sy >= 152) {
        return oam;
    }
    set_sprite_tile(oam + 0, base_tile + 0);
    set_sprite_tile(oam + 1, base_tile + 1);
    set_sprite_tile(oam + 2, base_tile + 2);
    set_sprite_tile(oam + 3, base_tile + 3);
    set_sprite_prop(oam + 0, prop);
    set_sprite_prop(oam + 1, prop);
    set_sprite_prop(oam + 2, prop);
    set_sprite_prop(oam + 3, prop);
    move_sprite(oam + 0, (uint8_t)(sx + 8),  (uint8_t)(sy + 16));
    move_sprite(oam + 1, (uint8_t)(sx + 16), (uint8_t)(sy + 16));
    move_sprite(oam + 2, (uint8_t)(sx + 8),  (uint8_t)(sy + 24));
    move_sprite(oam + 3, (uint8_t)(sx + 16), (uint8_t)(sy + 24));
    return (uint8_t)(oam + 4);
}

uint8_t draw_fluffy(uint8_t oam, int16_t sx, int16_t sy, uint8_t frame) BANKED {
    uint8_t ko = (frame == 2) ? 1 : 0;
    uint8_t base = (uint8_t)(SPR1_FLUFFY_BASE + (ko ? 0 : (frame * 9)));
    uint8_t r, c;
    if (sx < -24 || sx >= 168 || sy < -24 || sy >= 152) {
        return oam;
    }
    for (r = 0; r < 3; r++) {
        uint8_t src_r = ko ? (uint8_t)(2 - r) : r;
        for (c = 0; c < 3; c++) {
            uint8_t pal = (src_r == 1 && c == 1) ? OPAL_KORNDY_SHOES : OPAL_EXTRA;
            set_sprite_tile(oam, (uint8_t)(base + src_r * 3 + c));
            set_sprite_prop(oam, (uint8_t)(OAM_BANK1 | pal | (ko ? S_FLIPY : 0)));
            move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16 + r * 8));
            oam++;
        }
    }
    return oam;
}

uint8_t draw_pasterick(uint8_t oam, int16_t sx, int16_t sy, uint8_t frame) BANKED {
    uint8_t base = (uint8_t)(SPR1_PASTERICK_BASE + frame * 9);
    uint8_t r, c;
    if (sx < -24 || sx >= 168 || sy < -24 || sy >= 152) {
        return oam;
    }
    for (r = 0; r < 3; r++) {
        uint8_t pal = (r < 2) ? OPAL_HEDGEHOG : OPAL_KORNDY_SHOES;
        uint8_t prop = (uint8_t)(OAM_BANK1 | pal);
        for (c = 0; c < 3; c++) {
            set_sprite_tile(oam, (uint8_t)(base + r * 3 + c));
            set_sprite_prop(oam, prop);
            move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16 + r * 8));
            oam++;
        }
    }
    return oam;
}

uint8_t draw_ground_prop(uint8_t oam, uint8_t tile, uint8_t pal,
                         int16_t sx, int16_t sy, uint8_t bob) BANKED {
    if (sx < -8 || sx >= 168 || sy < -8 || sy >= 152) {
        return oam;
    }
    set_sprite_tile(oam, tile);
    set_sprite_prop(oam, (uint8_t)(OAM_BANK1 | pal));
    move_sprite(oam, (uint8_t)(sx + 8), (uint8_t)(sy + 16 - bob));
    return (uint8_t)(oam + 1);
}

uint8_t draw_carried_booth(uint8_t oam, int16_t sx, int16_t sy) BANKED {
    if (sx < -24 || sx >= 168 || sy < -8 || sy >= 152) {
        return oam;
    }
    set_sprite_tile(oam + 0, SPR1_BOOTH_L);
    set_sprite_tile(oam + 1, SPR1_BOOTH_M);
    set_sprite_tile(oam + 2, SPR1_BOOTH_R);
    set_sprite_prop(oam + 0, (uint8_t)(OAM_BANK1 | OPAL_KORNDY_SHOES));
    set_sprite_prop(oam + 1, (uint8_t)(OAM_BANK1 | OPAL_KORNDY_SHOES));
    set_sprite_prop(oam + 2, (uint8_t)(OAM_BANK1 | OPAL_KORNDY_SHOES));
    move_sprite(oam + 0, (uint8_t)(sx + 8),  (uint8_t)(sy + 16));
    move_sprite(oam + 1, (uint8_t)(sx + 16), (uint8_t)(sy + 16));
    move_sprite(oam + 2, (uint8_t)(sx + 24), (uint8_t)(sy + 16));
    return (uint8_t)(oam + 3);
}

uint8_t draw_korndy(uint8_t oam, int16_t sx, int16_t sy, uint8_t dir,
                    uint8_t step, uint8_t active_disguise) BANKED {
    uint8_t popped = (active_disguise == DISGUISE_POPPED);
    uint8_t flip_x = (dir == DIR_LEFT) ? 1 : 0;
    uint8_t fidx = dir_to_frame_index(dir, step);
    uint8_t base = popped ? SPR_KORNDY_POPPED : (uint8_t)(SPR_KORNDY_BASE + fidx * 6);
    uint8_t pop_bob = (popped && step) ? 1 : 0;
    uint8_t shoe_tile, r, c;
    uint8_t p_shoe;
    int16_t ky = sy - 8;

    if (sx < -16 || sx >= 168 || ky < -24 || ky >= 152) {
        return oam;
    }

    if (!popped && active_disguise != DISGUISE_NONE &&
        !(active_disguise == DISGUISE_DUCK && dir == DIR_UP)) {
        uint8_t dtile = SPR1_DISG_TAXI;
        uint8_t dprop = (uint8_t)(OAM_BANK1 | OPAL_KORNDY_BODY);
        int16_t dx = sx + 12;
        int16_t dy = ky + 13;

        if (active_disguise == DISGUISE_DUCK) {
            dprop = (uint8_t)(OAM_BANK1 | OPAL_EXTRA);
            if (dir == DIR_LEFT) {
                dtile = SPR1_DISG_DUCK_S;
                dprop |= S_FLIPX;
                dx = sx + 7;
                dy = ky + 24;
            } else if (dir == DIR_RIGHT) {
                dtile = SPR1_DISG_DUCK_S;
                dx = sx + 17;
                dy = ky + 24;
            } else {
                dtile = SPR1_DISG_DUCK_F;
                dx = sx + 12;
                dy = ky + 25;
            }
        } else if (active_disguise == DISGUISE_PENCIL) {
            dtile = SPR1_DISG_PENCIL;
            dprop = (uint8_t)(OAM_BANK1 | OPAL_PORKY_SKIN);
        } else if (active_disguise == DISGUISE_BANANA) {
            dtile = SPR1_DISG_BANANA;
            dprop = (uint8_t)(OAM_BANK1 | OPAL_KORNDY_BODY);
            if (flip_x) dprop |= S_FLIPX;
        }
        set_sprite_tile(oam, dtile);
        set_sprite_prop(oam, dprop);
        move_sprite(oam, (uint8_t)dx, (uint8_t)dy);
        oam++;
    }

    if (dir == DIR_LEFT || dir == DIR_RIGHT) {
        shoe_tile = (uint8_t)(SPR_KORNDY_SHOES + (step ? 1 : 2));
    } else {
        shoe_tile = (uint8_t)(SPR_KORNDY_SHOES + (step ? 1 : 0));
    }

    p_shoe = flip_x ? (uint8_t)(S_FLIPX | OPAL_KORNDY_SHOES) : OPAL_KORNDY_SHOES;

    set_sprite_tile(oam, shoe_tile);
    set_sprite_prop(oam, p_shoe);
    move_sprite(oam, (uint8_t)(sx + 12), (uint8_t)(ky + 32));
    oam++;

    for (r = 0; r < 3; r++) {
        uint8_t pal = (r == 1) ? OPAL_KORNDY_HEAD : (popped ? OPAL_EXTRA : OPAL_KORNDY_BODY);
        uint8_t prop = flip_x ? (uint8_t)(S_FLIPX | pal) : pal;
        for (c = 0; c < 2; c++) {
            uint8_t src_c = flip_x ? (uint8_t)(1 - c) : c;
            set_sprite_tile(oam, (uint8_t)(base + r * 2 + src_c));
            set_sprite_prop(oam, prop);
            move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(ky + 16 + r * 8 - pop_bob));
            oam++;
        }
    }
    return oam;
}

uint8_t draw_porky(uint8_t oam, int16_t sx, int16_t sy, uint8_t dir, uint8_t step) BANKED {
    uint8_t flip_x = (dir == DIR_LEFT) ? 1 : 0;
    uint8_t fidx = dir_to_frame_index(dir, step);
    uint8_t base = (uint8_t)(SPR_PORKY_BASE + fidx * 9);
    uint8_t r, c;
    int16_t px = sx - 4;
    int16_t py = sy - 8;

    if (px < -24 || px >= 168 || py < -24 || py >= 152) {
        return oam;
    }

    for (r = 0; r < 3; r++) {
        uint8_t pal = (r < 2) ? OPAL_PORKY_SKIN : OPAL_PORKY_PANTS;
        uint8_t prop = flip_x ? (uint8_t)(S_FLIPX | pal) : pal;
        for (c = 0; c < 3; c++) {
            uint8_t src_c = flip_x ? (uint8_t)(2 - c) : c;
            set_sprite_tile(oam, (uint8_t)(base + r * 3 + src_c));
            set_sprite_prop(oam, prop);
            move_sprite(oam, (uint8_t)(px + 8 + c * 8), (uint8_t)(py + 16 + r * 8));
            oam++;
        }
    }
    return oam;
}

void hide_sprites_from(uint8_t start_oam) BANKED {
    uint8_t i;
    for (i = start_oam; i < 40; i++) {
        move_sprite(i, 0, 0);
    }
}

/* =========================================================================
 * 1. SCENE 4: BASELINE(TM) RIFT TEAR FX (Screen Shake + Sterile Flash)
 * ========================================================================= */
void scene4_rift_fx_banked(int16_t cam_x, int16_t cam_y) BANKED {
    static const int8_t shake_x[8] = { -4, 4, -3, 3, -4, 4, -2, 2 };
    static const int8_t shake_y[8] = {  3,-3,  2,-2,  3,-3,  1,-1 };
    palette_color_t beige_flash[8 * 4];
    int16_t t1x = TOWNIE1_X, t1y = TOWNIE1_Y;
    int16_t t2x = 156,       t2y = 136;
    int16_t t3x = TOWNIE3_X, t3y = TOWNIE3_Y;
    uint8_t i, f, oam, tframe;

    for (i = 0; i < 32; i++) {
        beige_flash[i] = RGB(27, 26, 23); /* Sterile Baseline(TM) beige flash */
    }

    sfx_rift();
    for (f = 0; f < 54; f++) {
        int8_t hop = (f < 10 && (f & 2)) ? -2 : 0;
        if (f >= 10) {
            t1x -= 3; /* West offscreen */
            t2y += 3; /* South offscreen */
            t3x += 3; /* East offscreen */
        }
        tframe = (uint8_t)(SPR_HEDGEHOG_BASE + (((f >> 1) & 1) * 4));

        vsync();
        if (f < 36) {
            move_bkg((uint8_t)(cam_x + shake_x[f & 7]),
                     (uint8_t)(cam_y + shake_y[f & 7]));
            if (f == 4 || f == 12 || f == 20) {
                set_bkg_palette(0, 8, beige_flash);
            } else if (f == 7 || f == 15 || f == 23) {
                set_bkg_palette(0, 8, bg_palettes);
            }
        } else if (f == 36) {
            set_bkg_palette(0, 8, bg_palettes);
            move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
        }

        oam = 0;
        oam = draw_korndy(oam, 120 - cam_x, 86 - cam_y, DIR_UP, 0, DISGUISE_NONE);
        oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG, 140 - cam_x, 68 - cam_y);
        oam = draw_16x16_npc(oam, tframe, OPAL_HEDGEHOG, t1x - cam_x, (int16_t)(t1y + hop) - cam_y);
        oam = draw_16x16_npc(oam, tframe, OPAL_HEDGEHOG, t2x - cam_x, (int16_t)(t2y + hop) - cam_y);
        oam = draw_16x16_npc(oam, tframe, OPAL_HEDGEHOG, t3x - cam_x, (int16_t)(t3y + hop) - cam_y);
        oam = draw_pasterick(oam, PASTERICK_X - cam_x, PASTERICK_Y - cam_y, (uint8_t)((f >> 2) & 1));
        hide_sprites_from(oam);
    }
    set_bkg_palette(0, 8, bg_palettes);
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
}

/* Overworld animation: Mr. Porky climbs/bursts out of the rift hole onto Market Square */
void scene4_porky_emerge_banked(int16_t cam_x, int16_t cam_y,
                                int16_t korndy_x, int16_t korndy_y) BANKED {
    static const int8_t hop_arc[20] = {
         0, -3, -6, -9, -11, -13, -14, -15, -15, -14,
        -12, -10, -7, -4, -1, 2, 4, 6, 7, 8
    };
    int16_t px = 120;
    int16_t py = 58;
    uint8_t f, oam;

    sfx_pop();

    /* Phase 1: Burst up out of the jagged rift hole (x=112..143, y=56..71) */
    for (f = 0; f < 20; f++) {
        vsync();
        oam = 0;
        /* Korndy is further south (closer), so draw Korndy first for Y-sorting */
        oam = draw_korndy(oam, korndy_x - cam_x, korndy_y - cam_y, DIR_UP, 0, DISGUISE_NONE);
        oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG, 140 - cam_x, 68 - cam_y);
        oam = draw_porky(oam, px - cam_x, (int16_t)(py + hop_arc[f]) - cam_y, DIR_DOWN, (f >> 2) & 1);
        oam = draw_pasterick(oam, PASTERICK_X - cam_x, PASTERICK_Y - cam_y, (uint8_t)((f >> 3) & 1));
        hide_sprites_from(oam);
    }

    /* Heavy landing thud on the south lip of the rift */
    py = 66;
    sfx_bump();
    for (f = 0; f < 10; f++) {
        vsync();
        if (f < 8) {
            move_bkg((uint8_t)(cam_x + ((f & 1) ? 2 : -2)),
                     (uint8_t)(cam_y + ((f & 2) ? 1 : -1)));
        } else {
            move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
        }
        oam = 0;
        oam = draw_korndy(oam, korndy_x - cam_x, korndy_y - cam_y, DIR_UP, 0, DISGUISE_NONE);
        oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG, 140 - cam_x, 68 - cam_y);
        oam = draw_porky(oam, px - cam_x, py - cam_y, DIR_DOWN, 0);
        oam = draw_pasterick(oam, PASTERICK_X - cam_x, PASTERICK_Y - cam_y, 0);
        hide_sprites_from(oam);
    }
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
}

/* Overworld animation: Mr. Porky rescues the calm hedgehog off the rift edge onto safe cobblestone */
void scene4_hedgehog_rescue_banked(int16_t cam_x, int16_t cam_y,
                                   int16_t korndy_x, int16_t korndy_y) BANKED {
    int16_t px = 120;
    int16_t py = 66;
    int16_t hx = 140;
    int16_t hy = 68;
    uint8_t f, oam;

    /* Step over to the hedgehog on the crumbling rift edge */
    for (f = 0; f < 14; f++) {
        if (px < 130) px++;
        vsync();
        oam = 0;
        oam = draw_korndy(oam, korndy_x - cam_x, korndy_y - cam_y, DIR_UP, 0, DISGUISE_NONE);
        oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG, hx - cam_x, hy - cam_y);
        oam = draw_porky(oam, px - cam_x, py - cam_y, DIR_RIGHT, (f >> 2) & 1);
        oam = draw_pasterick(oam, PASTERICK_X - cam_x, PASTERICK_Y - cam_y, 0);
        hide_sprites_from(oam);
    }

    /* Scoop up the calm hedgehog with a tiny lift */
    sfx_equip();
    for (f = 0; f < 10; f++) {
        if (f < 6) hy--;
        vsync();
        oam = 0;
        oam = draw_korndy(oam, korndy_x - cam_x, korndy_y - cam_y, DIR_UP, 0, DISGUISE_NONE);
        oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG, hx - cam_x, hy - cam_y);
        oam = draw_porky(oam, px - cam_x, py - cam_y, DIR_DOWN, 0);
        oam = draw_pasterick(oam, PASTERICK_X - cam_x, PASTERICK_Y - cam_y, 0);
        hide_sprites_from(oam);
    }

    /* Carry the hedgehog safely away from the rift crack onto solid cobblestone */
    for (f = 0; f < 28; f++) {
        if (px < 146) px++;
        if (py < 92)  py++;
        hx = px + 14;
        hy = py - 4;
        vsync();
        oam = 0;
        oam = draw_korndy(oam, korndy_x - cam_x, korndy_y - cam_y, DIR_RIGHT, 0, DISGUISE_NONE);
        oam = draw_16x16_npc(oam, (uint8_t)(SPR_HEDGEHOG_BASE + (((f >> 3) & 1) * 4)),
                             OPAL_HEDGEHOG, hx - cam_x, hy - cam_y);
        oam = draw_porky(oam, px - cam_x, py - cam_y, DIR_DOWN, (f >> 2) & 1);
        oam = draw_pasterick(oam, PASTERICK_X - cam_x, PASTERICK_Y - cam_y, 0);
        hide_sprites_from(oam);
    }

    /* Gently set the completely unbothered hedgehog down at (160, 96) */
    hy = 96;
    for (f = 0; f < 10; f++) {
        vsync();
        oam = 0;
        oam = draw_korndy(oam, korndy_x - cam_x, korndy_y - cam_y, DIR_RIGHT, 0, DISGUISE_NONE);
        oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG, hx - cam_x, hy - cam_y);
        oam = draw_porky(oam, px - cam_x, py - cam_y, DIR_RIGHT, 0);
        oam = draw_pasterick(oam, PASTERICK_X - cam_x, PASTERICK_Y - cam_y, 0);
        hide_sprites_from(oam);
    }

    /* Phase 3: Walk over to stand side-by-side next to Korndy */
    for (f = 0; f < 36; f++) {
        if (px > korndy_x - 18) px--;
        else if (px < korndy_x - 18) px++;
        if (py < korndy_y) py++;
        else if (py > korndy_y) py--;
        vsync();
        oam = 0;
        oam = draw_korndy(oam, korndy_x - cam_x, korndy_y - cam_y, DIR_UP, 0, DISGUISE_NONE);
        oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG, hx - cam_x, hy - cam_y);
        oam = draw_porky(oam, px - cam_x, py - cam_y, DIR_LEFT, (f >> 2) & 1);
        oam = draw_pasterick(oam, PASTERICK_X - cam_x, PASTERICK_Y - cam_y, 0);
        hide_sprites_from(oam);
        if (px == korndy_x - 18 && py == korndy_y) break;
    }

    /* Brief deadpan pause standing side-by-side with the safe hedgehog nearby */
    for (f = 0; f < 18; f++) {
        vsync();
        oam = 0;
        oam = draw_korndy(oam, korndy_x - cam_x, korndy_y - cam_y, DIR_LEFT, 0, DISGUISE_NONE);
        oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG, hx - cam_x, hy - cam_y);
        oam = draw_porky(oam, px - cam_x, py - cam_y, DIR_DOWN, 0);
        oam = draw_pasterick(oam, PASTERICK_X - cam_x, PASTERICK_Y - cam_y, 0);
        hide_sprites_from(oam);
    }
}

/* =========================================================================
 * 1b. SCENE 5: CAMERA PAN, PINK PILLOW TV CONFISCATION & BOOTH BLOCKAGE
 * ========================================================================= */
static void set_bg_tile_attr_b6(uint8_t tx, uint8_t ty, uint8_t tile, uint8_t pal) {
    VBK_REG = VBK_TILES;
    set_bkg_tile_xy(tx, ty, tile);
    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_tile_xy(tx, ty, pal);
    VBK_REG = VBK_TILES;
}

static uint8_t draw_tv_sprite_b6(uint8_t oam, int16_t sx, int16_t sy) {
    uint8_t r, c;
    if (sx < -16 || sx >= 168 || sy < -16 || sy >= 152) return oam;
    for (r = 0; r < 2; r++) {
        for (c = 0; c < 2; c++) {
            set_sprite_tile(oam, (uint8_t)(SPR1_TV_BASE + r * 2 + c));
            set_sprite_prop(oam, (uint8_t)(OAM_BANK1 | OPAL_PORKY_SKIN));
            move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16 + r * 8));
            oam++;
        }
    }
    return oam;
}

static uint8_t draw_wreck_booth_sprite_b6(uint8_t oam, int16_t sx, int16_t sy) {
    static const uint8_t top_t[4] = { TILE_WRECK_TL, TILE_WRECK_TM, TILE_WRECK_TM, TILE_WRECK_TR };
    static const uint8_t bot_t[4] = { TILE_WRECK_BL, TILE_WRECK_BM, TILE_WRECK_BM, TILE_WRECK_BR };
    uint8_t c;
    if (sx < -32 || sx >= 168 || sy < -16 || sy >= 152) return oam;
    for (c = 0; c < 4; c++) {
        set_sprite_tile(oam, top_t[c]);
        set_sprite_prop(oam, OPAL_KORNDY_SHOES);
        move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16));
        oam++;
    }
    for (c = 0; c < 4; c++) {
        set_sprite_tile(oam, bot_t[c]);
        set_sprite_prop(oam, OPAL_KORNDY_SHOES);
        move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 24));
        oam++;
    }
    return oam;
}

static uint8_t draw_scene5_actors_b6(int16_t cx, int16_t cy,
                                     int16_t korndy_x, int16_t korndy_y,
                                     uint8_t korndy_dir, uint8_t tick) {
    uint8_t oam = 0;
    oam = draw_korndy(oam, korndy_x - cx, korndy_y - cy, korndy_dir, 0, DISGUISE_NONE);
    oam = draw_porky(oam, (korndy_x - 18) - cx, korndy_y - cy, DIR_DOWN, 0);
    oam = draw_16x16_npc(oam, (uint8_t)(SPR_PILLOWHEAD_BASE + (((tick >> 4) & 1) ? 4 : 0)),
                         OPAL_PILLOWHEAD,
                         MARKET_PILLOWHEAD_X - cx, MARKET_PILLOWHEAD_Y - cy);
    return oam;
}

static void pan_camera_b6(int16_t cx, int16_t cy, int16_t tx, int16_t ty,
                          int16_t korndy_x, int16_t korndy_y, uint8_t korndy_dir) {
    uint8_t tick = 0;
    while (cx != tx || cy != ty) {
        if (cx < tx) { cx += 2; if (cx > tx) cx = tx; }
        else if (cx > tx) { cx -= 2; if (cx < tx) cx = tx; }
        if (cy < ty) { cy += 2; if (cy > ty) cy = ty; }
        else if (cy > ty) { cy -= 2; if (cy < ty) cy = ty; }
        vsync();
        move_bkg((uint8_t)cx, (uint8_t)cy);
        hide_sprites_from(draw_scene5_actors_b6(cx, cy, korndy_x, korndy_y, korndy_dir, tick++));
    }
}

void scene5_pan_to_tv_banked(int16_t start_cx, int16_t start_cy,
                             int16_t korndy_x, int16_t korndy_y) BANKED {
    int16_t cx = 0, cy = 112;
    int16_t crew_x, tv_y;
    uint8_t f, oam;

    /* 1. Smoothly pan camera to Pillowhead's couch & Pink Pillow TV */
    pan_camera_b6(start_cx, start_cy, cx, cy, korndy_x, korndy_y, DIR_DOWN);

    /* 2. PASTE(TM) Clean-Up Crew marches in from the right up to the TV */
    for (crew_x = 160; crew_x >= 84; crew_x -= 2) {
        vsync();
        oam = draw_scene5_actors_b6(cx, cy, korndy_x, korndy_y, DIR_DOWN, (uint8_t)crew_x);
        oam = draw_pasterick(oam, crew_x - cx, 152 - cy, (uint8_t)((crew_x >> 3) & 1));
        hide_sprites_from(oam);
    }

    /* 3. Yoink! Replace BG TV tiles with empty crate + grass and lift TV sprite! */
    sfx_bump();
    vsync();
    set_bg_tile_attr_b6(9,  20, TILE_EMPTY_CRATE, PAL_WOOD);
    set_bg_tile_attr_b6(9,  21, TILE_EMPTY_CRATE, PAL_WOOD);
    set_bg_tile_attr_b6(10, 20, TILE_GRASS,       PAL_GRASS);
    set_bg_tile_attr_b6(10, 21, TILE_GRASS,       PAL_GRASS);

    for (f = 0; f < 10; f++) {
        tv_y = (int16_t)(160 - f);
        vsync();
        if (f < 4) move_bkg((uint8_t)(cx + ((f & 1) ? 1 : -1)), (uint8_t)cy);
        else       move_bkg((uint8_t)cx, (uint8_t)cy);
        oam = draw_scene5_actors_b6(cx, cy, korndy_x, korndy_y, DIR_DOWN, f);
        oam = draw_tv_sprite_b6(oam, 74 - cx, tv_y - cy);
        oam = draw_pasterick(oam, 84 - cx, 152 - cy, 1);
        hide_sprites_from(oam);
    }
    move_bkg((uint8_t)cx, (uint8_t)cy);
}

void scene5_haul_tv_and_block_exit_banked(int16_t korndy_x, int16_t korndy_y) BANKED {
    int16_t cx = 0, cy = 112;
    int16_t crew_x, booth_x;
    uint8_t f, oam, x;

    /* 1. Crew hauls the protesting Pink Pillow TV off-screen right! */
    for (crew_x = 84; crew_x <= 176; crew_x += 2) {
        int8_t bob = (crew_x & 4) ? -1 : 1;
        vsync();
        oam = draw_scene5_actors_b6(cx, cy, korndy_x, korndy_y, DIR_DOWN, (uint8_t)crew_x);
        oam = draw_tv_sprite_b6(oam, (crew_x - 10) - cx, (150 + bob) - cy);
        oam = draw_pasterick(oam, crew_x - cx, 152 - cy, (uint8_t)((crew_x >> 3) & 1));
        hide_sprites_from(oam);
    }

    /* 2. Pan camera up to the North Market Exit */
    pan_camera_b6(cx, cy, 48, 0, korndy_x, korndy_y, DIR_UP);
    cx = 48;
    cy = 0;

    /* 3. Spackle the rift beige, open the north arch, and clear old booth spot */
    vsync();
    for (x = 14; x <= 17; x++) {
        set_bg_tile_attr_b6(x, 7, TILE_RIFT_PATCH, PAL_UI);
        set_bg_tile_attr_b6(x, 8, TILE_RIFT_PATCH, PAL_UI);
        set_bg_tile_attr_b6(x, 4, TILE_COBBLE,     PAL_WOOD);
        set_bg_tile_attr_b6(x, 5, TILE_COBBLE,     PAL_WOOD);
    }
    set_bg_tile_attr_b6(13, 2, TILE_ARCH_L, PAL_WOOD);
    set_bg_tile_attr_b6(18, 2, TILE_ARCH_R, PAL_WOOD);

    /* 4. Crew shoves the overturned wrecked PASTE(TM) booth across the North Bridge exit! */
    for (booth_x = 160; booth_x >= 112; booth_x -= 2) {
        vsync();
        oam = draw_scene5_actors_b6(cx, cy, korndy_x, korndy_y, DIR_UP, (uint8_t)booth_x);
        oam = draw_wreck_booth_sprite_b6(oam, booth_x - cx, 24 - cy);
        oam = draw_pasterick(oam, (booth_x + 28) - cx, 20 - cy, (uint8_t)((booth_x >> 3) & 1));
        hide_sprites_from(oam);
    }

    /* 5. Heavy THUD! Lock wrecked booth into BG tiles (14..17, 3..4) + screen shake */
    vsync();
    set_bg_tile_attr_b6(14, 3, TILE_WRECK_TL, PAL_UI);
    set_bg_tile_attr_b6(15, 3, TILE_WRECK_TM, PAL_UI);
    set_bg_tile_attr_b6(16, 3, TILE_WRECK_TM, PAL_UI);
    set_bg_tile_attr_b6(17, 3, TILE_WRECK_TR, PAL_UI);
    set_bg_tile_attr_b6(14, 4, TILE_WRECK_BL, PAL_UI);
    set_bg_tile_attr_b6(15, 4, TILE_WRECK_BM, PAL_UI);
    set_bg_tile_attr_b6(16, 4, TILE_WRECK_BM, PAL_UI);
    set_bg_tile_attr_b6(17, 4, TILE_WRECK_BR, PAL_UI);
    sfx_bump();

    for (f = 0; f < 10; f++) {
        vsync();
        move_bkg((uint8_t)(cx + ((f & 1) ? 2 : -2)),
                 (uint8_t)(cy + ((f & 2) ? 1 : 0)));
        oam = draw_scene5_actors_b6(cx, cy, korndy_x, korndy_y, DIR_UP, f);
        oam = draw_pasterick(oam, 140 - cx, 20 - cy, 0);
        hide_sprites_from(oam);
    }
    move_bkg((uint8_t)cx, (uint8_t)cy);

    /* 6. Clean-Up Crew zips off-screen right, leaving the blocked exit in frame */
    for (crew_x = 140; crew_x <= 216; crew_x += 3) {
        vsync();
        oam = draw_scene5_actors_b6(cx, cy, korndy_x, korndy_y, DIR_UP, (uint8_t)crew_x);
        oam = draw_pasterick(oam, crew_x - cx, 20 - cy, (uint8_t)((crew_x >> 3) & 1));
        hide_sprites_from(oam);
    }
}

void scene5_pan_back_banked(int16_t end_cx, int16_t end_cy,
                            int16_t korndy_x, int16_t korndy_y) BANKED {
    pan_camera_b6(48, 0, end_cx, end_cy, korndy_x, korndy_y, DIR_UP);
}

/* =========================================================================
 * 2. SCENE 5: ORGANIC DEADLIFT OVERHEAD BOOTH HEAVE ANIMATION
 * ========================================================================= */
void deadlift_hoist_banked(int16_t cam_x, int16_t cam_y, uint8_t porky_sx, uint8_t porky_sy) BANKED {
    uint8_t f;
    sfx_deadlift();
    for (f = 0; f < 14; f++) {
        int16_t by = (int16_t)porky_sy - 2 - (int16_t)((f * 12) / 14);
        vsync();
        draw_carried_booth(30, (int16_t)porky_sx - 4, by);
        if ((f & 3) == 0) {
            move_bkg((uint8_t)(cam_x + ((f & 4) ? 1 : -1)), (uint8_t)cam_y);
        }
    }
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
}

void deadlift_toss_banked(int16_t cam_x, int16_t cam_y,
                          int16_t start_x, int16_t start_y,
                          int16_t end_x, int16_t end_y) BANKED {
    uint8_t f;
    sfx_toss();
    for (f = 1; f <= 16; f++) {
        int16_t bx = start_x + ((end_x - start_x) * (int16_t)f) / 16;
        int16_t by = start_y + ((end_y - start_y) * (int16_t)f) / 16;
        int16_t arc = (f < 8) ? (int16_t)(f * 2) : (int16_t)((16 - f) * 2);
        vsync();
        draw_carried_booth(30, bx - cam_x, (by - arc) - cam_y);
    }
    sfx_bump();
    for (f = 0; f < 6; f++) {
        vsync();
        move_bkg((uint8_t)(cam_x + ((f & 1) ? 2 : -2)),
                 (uint8_t)(cam_y + ((f & 2) ? 1 : -1)));
    }
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
}

/* =========================================================================
 * 3. SCENE 6: FLUFFY'S BRIDGE CHARGE MINI-BOSS (Rapid-Fire Porker Toss!)
 * ========================================================================= */
#define BOSS_MAX_HP       8
#define DUO_MAX_HP        3
#define MAX_PORKERS       4
#define ARENA_CAM_X      48
#define ARENA_CAM_Y      64
#define BRIDGE_MIN_X     58   /* Leftmost screen X inside wooden railings */
#define BRIDGE_MAX_X     84   /* Rightmost screen X for 24px sprite */
#define DUO_Y            96   /* Screen Y for Mr. Porky & Korndy */

typedef struct {
    uint8_t active;
    uint8_t x;
    int16_t y;
} PorkerProj;

/* Ultra-clean 1-row peripheral-vision HUD (WY=136, midnight-navy PAL_TITLE):
 *   Left:  "***" (3 hearts)
 *   Right: "FLUFFY [8 solid bar segments]" shrinking 1-to-1 per Porker hit */
static void draw_boss_hud(uint8_t duo_hp, uint8_t boss_hp) {
    uint8_t tiles[20];
    uint8_t attrs[20];
    uint8_t i;

    for (i = 0; i < 20; i++) {
        tiles[i] = TILE_SPACE;
        attrs[i] = PAL_TITLE;
    }

    for (i = 0; i < DUO_MAX_HP; i++) {
        tiles[i] = (i < duo_hp) ? TILE_HEART : char_to_tile('-');
    }

    tiles[5]  = char_to_tile('F');
    tiles[6]  = char_to_tile('L');
    tiles[7]  = char_to_tile('U');
    tiles[8]  = char_to_tile('F');
    tiles[9]  = char_to_tile('F');
    tiles[10] = char_to_tile('Y');

    for (i = 0; i < BOSS_MAX_HP; i++) {
        tiles[12 + i] = (i >= (uint8_t)(BOSS_MAX_HP - boss_hp)) ? TILE_ACCENT : char_to_tile('-');
    }

    VBK_REG = VBK_TILES;
    set_win_tiles(0, 0, 20, 1, tiles);
    VBK_REG = VBK_ATTRIBUTES;
    set_win_tiles(0, 0, 20, 1, attrs);
    VBK_REG = VBK_TILES;
}

static void draw_boss_porky(uint8_t sx, uint8_t sy, uint8_t step, uint8_t invuln) {
    uint8_t base = (uint8_t)(SPR_PORKY_BASE + (step ? 27 : 18)); /* Back-facing up */
    uint8_t r, c, idx = 0;
    if (invuln && (invuln & 4)) {
        for (idx = 0; idx < 9; idx++) move_sprite(idx, 0, 0);
        return;
    }
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            set_sprite_tile(idx, (uint8_t)(base + r * 3 + c));
            set_sprite_prop(idx, (r == 2) ? OPAL_PORKY_PANTS : OPAL_PORKY_SKIN);
            move_sprite(idx, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16 + r * 8));
            idx++;
        }
    }
}

static void draw_boss_korndy(uint8_t sx, uint8_t sy, uint8_t anim, uint8_t invuln) {
    uint8_t base = (uint8_t)(SPR_KORNDY_BASE + ((anim & 8) ? 18 : 12)); /* Up-facing cheer */
    uint8_t r, c, idx = 9;
    if (invuln && (invuln & 4)) {
        for (idx = 9; idx < 15; idx++) move_sprite(idx, 0, 0);
        return;
    }
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 2; c++) {
            set_sprite_tile(idx, (uint8_t)(base + r * 2 + c));
            set_sprite_prop(idx, (r == 0) ? OPAL_KORNDY_HEAD : OPAL_KORNDY_BODY);
            move_sprite(idx, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16 + r * 8));
            idx++;
        }
    }
}

static void draw_boss_fluffy(uint8_t sx, uint8_t sy, uint8_t frame, uint8_t flash, uint8_t flip_y) {
    uint8_t base = (uint8_t)(SPR1_FLUFFY_BASE + (frame ? 9 : 0));
    uint8_t prop = (uint8_t)((flash ? OPAL_KORNDY_SHOES : OPAL_EXTRA) | OAM_BANK1 | (flip_y ? S_FLIPY : 0));
    uint8_t r, c, idx = 15;
    for (r = 0; r < 3; r++) {
        uint8_t src_r = flip_y ? (uint8_t)(2 - r) : r;
        for (c = 0; c < 3; c++) {
            set_sprite_tile(idx, (uint8_t)(base + src_r * 3 + c));
            set_sprite_prop(idx, prop);
            move_sprite(idx, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16 + r * 8));
            idx++;
        }
    }
}

uint8_t boss_fluffy_run(void) BANKED {
    PorkerProj porkers[MAX_PORKERS];
    uint8_t duo_hp = DUO_MAX_HP;
    uint8_t boss_hp = BOSS_MAX_HP;
    uint8_t phase = 1;
    uint8_t px = 70;
    uint8_t fx = 68;
    int16_t fy = 16;
    int8_t  fvx = 1;
    uint8_t f_state = 0;     /* 0=pace, 1=telegraph, 2=charge, 3=recover */
    uint8_t f_timer = 45;
    uint8_t f_flash = 0;
    uint8_t invuln = 0;
    uint8_t toss_cd = 0;
    uint8_t shake = 0;
    uint8_t anim = 0;
    uint8_t keys, prev_keys = joypad();
    uint8_t i;

    for (i = 0; i < MAX_PORKERS; i++) porkers[i].active = 0;
    for (i = 0; i < 40; i++) move_sprite(i, 0, 0);

    /* Lock camera cleanly onto Burrowen Bridge arena */
    move_bkg(ARENA_CAM_X, ARENA_CAM_Y);

    /* Show ultra-clean 1-row peripheral-vision HUD (WY=136 -> bottom row 17) */
    move_win(7, 136);
    draw_boss_hud(duo_hp, boss_hp);
    SHOW_WIN;
    SHOW_SPRITES;

    while (duo_hp > 0 && boss_hp > 0) {
        vsync();
        anim++;
        keys = joypad();

        /* 1. Player horizontal dodge on the bridge */
        if ((keys & J_LEFT) && px > BRIDGE_MIN_X) {
            px -= 2;
        } else if ((keys & J_RIGHT) && px < BRIDGE_MAX_X) {
            px += 2;
        }

        /* 2. Rapid-fire Porker Toss with A! */
        if (toss_cd > 0) toss_cd--;
        if (((keys & J_A) && !(prev_keys & J_A)) || ((keys & J_A) && toss_cd == 0)) {
            if (toss_cd == 0) {
                for (i = 0; i < MAX_PORKERS; i++) {
                    if (!porkers[i].active) {
                        porkers[i].active = 1;
                        porkers[i].x = (uint8_t)(px + 8);
                        porkers[i].y = DUO_Y - 4;
                        toss_cd = 9;
                        sfx_toss();
                        break;
                    }
                }
            }
        }
        prev_keys = keys;

        /* 3. Update phase from Fluffy HP (8-segment bar: P1=8..6, P2=5..3, P3=2..1) */
        if (boss_hp <= 2) phase = 3;
        else if (boss_hp <= 5) phase = 2;
        else phase = 1;

        /* 4. Fluffy AI state machine */
        if (f_flash > 0) f_flash--;
        if (invuln > 0) invuln--;

        if (f_state == 0) {
            /* Pacing across the north end of the bridge */
            uint8_t spd = (phase == 3) ? 2 : 1;
            if (fvx > 0) {
                if (fx + spd >= BRIDGE_MAX_X) { fx = BRIDGE_MAX_X; fvx = -1; }
                else fx += spd;
            } else {
                if (fx <= BRIDGE_MIN_X + spd) { fx = BRIDGE_MIN_X; fvx = 1; }
                else fx -= spd;
            }
            if (f_timer > 0) f_timer--;
            else {
                f_state = 1;
                f_timer = (phase == 1) ? 26 : ((phase == 2) ? 20 : 16);
                sfx_rage();
            }
        } else if (f_state == 1) {
            /* Clear visual telegraph pause + flash at top of bridge before charging */
            if (f_timer > 0) {
                f_timer--;
                f_flash = (uint8_t)((f_timer & 4) ? 1 : 0);
            } else {
                f_state = 2;
            }
        } else if (f_state == 2) {
            /* Charging straight down the bridge! */
            int16_t cspd = (phase == 1) ? 2 : 3;
            fy += cspd;
            if (phase == 3 && (anim & 1)) {
                if (fx < px) fx++;
                else if (fx > px) fx--;
            }
            /* Check collision with Duo */
            if (fy >= DUO_Y - 14) {
                if (invuln == 0 &&
                    (fx + 20 >= px) && (fx <= px + 20)) {
                    duo_hp--;
                    invuln = 48;
                    shake = 12;
                    sfx_rage();
                    draw_boss_hud(duo_hp, boss_hp);
                }
                f_state = 3;
            }
        } else {
            /* Retreating back to north bridge end */
            if (fy > 16) {
                fy -= 3;
                if (fy < 16) fy = 16;
            } else {
                f_state = 0;
                f_timer = (phase == 1) ? 40 : ((phase == 2) ? 28 : 18);
            }
        }

        /* 5. Update Porker projectiles & check Fluffy bonks! */
        for (i = 0; i < MAX_PORKERS; i++) {
            uint8_t slot = (uint8_t)(24 + i);
            if (!porkers[i].active) {
                move_sprite(slot, 0, 0);
                continue;
            }
            porkers[i].y -= 4;
            if (porkers[i].y < 4) {
                porkers[i].active = 0;
                move_sprite(slot, 0, 0);
                continue;
            }

            /* Hitbox check vs Fluffy (24x24) */
            if (porkers[i].x + 6 >= fx && porkers[i].x <= fx + 22 &&
                porkers[i].y <= fy + 22 && porkers[i].y + 8 >= fy) {
                porkers[i].active = 0;
                move_sprite(slot, 0, 0);
                if (boss_hp > 0) boss_hp--;
                f_flash = 10;
                shake = 6;
                sfx_chomp();
                /* Crisp pushback right on Fluffy! */
                if (f_state == 2 && fy > 20) {
                    fy -= 12;
                } else if (fy > 12) {
                    fy -= 3;
                }
                draw_boss_hud(duo_hp, boss_hp);
                /* Crisp 3-frame GBC hit-stop! */
                draw_boss_fluffy(fx, (uint8_t)fy, (anim >> 3) & 1, 1, 0);
                vsync(); vsync(); vsync();
                continue;
            }

            set_sprite_tile(slot, SPR1_PORKER);
            set_sprite_prop(slot, (uint8_t)(OPAL_PORKY_SKIN | OAM_BANK1));
            move_sprite(slot, (uint8_t)(porkers[i].x + 8), (uint8_t)(porkers[i].y + 16));
        }

        /* 6. Camera shake decay */
        if (shake > 0) {
            shake--;
            move_bkg((uint8_t)(ARENA_CAM_X + ((shake & 1) ? 2 : -2)),
                     (uint8_t)(ARENA_CAM_Y + ((shake & 2) ? 2 : -2)));
        } else {
            move_bkg(ARENA_CAM_X, ARENA_CAM_Y);
        }

        /* 7. Render Duo + Fluffy sprites */
        {
            uint8_t kx = (px > 70) ? (uint8_t)(px - 14) : (uint8_t)(px + 20);
            uint8_t f_draw_x = (f_state == 1) ? (uint8_t)(fx + ((f_timer & 2) ? 1 : -1)) : fx;
            draw_boss_porky(px, DUO_Y, (anim >> 3) & 1, invuln);
            draw_boss_korndy(kx, (uint8_t)(DUO_Y + 2), anim, invuln);
            draw_boss_fluffy(f_draw_x, (uint8_t)fy, (anim >> 3) & 1, f_flash, 0);
        }
    }

    /* End-of-fight dramatic finish: Canon Cardiac Arrest! */
    if (boss_hp == 0) {
        /* Clear active projectiles */
        for (i = 0; i < MAX_PORKERS; i++) move_sprite((uint8_t)(24 + i), 0, 0);
        move_bkg(ARENA_CAM_X, ARENA_CAM_Y);

        /* Dramatic thump-thump heartbeat clutching chest */
        sfx_bump();
        for (i = 0; i < 14; i++) {
            vsync();
            draw_boss_fluffy((uint8_t)(fx + ((i & 1) ? 1 : -1)), (uint8_t)fy, 0, (i < 4) ? 1 : 0, 0);
        }
        sfx_bump();
        for (i = 0; i < 14; i++) {
            vsync();
            draw_boss_fluffy((uint8_t)(fx + ((i & 1) ? 2 : -2)), (uint8_t)fy, 1, (i < 6) ? 1 : 0, 0);
        }

        /* EKG flatline + Fluffy keels over upside-down onto the bridge! */
        sfx_flatline();
        for (i = 0; i < 20; i++) {
            vsync();
            draw_boss_fluffy(fx, (uint8_t)(fy + (i >> 1)), 0, (i & 2) ? 1 : 0, (i >= 8) ? 1 : 0);
        }

        /* Heavy collapse thud + screen shake */
        sfx_bump();
        for (i = 0; i < 8; i++) {
            vsync();
            move_bkg((uint8_t)(ARENA_CAM_X + ((i & 1) ? 3 : -3)),
                     (uint8_t)(ARENA_CAM_Y + ((i & 2) ? 2 : -2)));
            draw_boss_fluffy(fx, (uint8_t)(fy + 10), 0, 0, 1);
        }
        move_bkg(ARENA_CAM_X, ARENA_CAM_Y);

        /* Leave upside-down KO'd Fluffy sprawled on the bridge */
        for (i = 0; i < 16; i++) {
            vsync();
            draw_boss_fluffy(fx, (uint8_t)(fy + 10), 0, 0, 1);
        }
        move_bkg(ARENA_CAM_X, ARENA_CAM_Y);
        sfx_victory();
    }

    HIDE_WIN;
    for (i = 0; i < 40; i++) move_sprite(i, 0, 0);
    return (boss_hp == 0) ? 1 : 0;
}

/* =========================================================================
 * 4. ACT 1 COMPLETE — NEXT STOP: BRAMBLOS! CELEBRATORY SCREEN
 * ========================================================================= */
static void put_bg_str(uint8_t x, uint8_t y, const char *s, uint8_t pal) {
    uint8_t tbuf[20];
    uint8_t abuf[20];
    uint8_t n = 0;
    while (s[n] && n < 20) {
        tbuf[n] = char_to_tile(s[n]);
        abuf[n] = pal;
        n++;
    }
    VBK_REG = VBK_TILES;
    set_bkg_tiles(x, y, n, 1, tbuf);
    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_tiles(x, y, n, 1, abuf);
    VBK_REG = VBK_TILES;
}

void act1_complete_screen_run(void) BANKED {
    uint8_t x, y, t, keys, prev_keys;

    while (joypad() & (J_A | J_START)) vsync();

    screen_fade_out_black(bg_palettes, 8, spr_palettes, 8);
    HIDE_WIN;
    HIDE_SPRITES;
    move_bkg(0, 0);

    /* Fill 20x18 celebratory frame with warm title palette */
    for (y = 0; y < 18; y++) {
        for (x = 0; x < 20; x++) {
            if (y == 0 && x == 0) t = TILE_BOX_TL;
            else if (y == 0 && x == 19) t = TILE_BOX_TR;
            else if (y == 17 && x == 0) t = TILE_BOX_BL;
            else if (y == 17 && x == 19) t = TILE_BOX_BR;
            else if (y == 0) t = TILE_BOX_T;
            else if (y == 17) t = TILE_BOX_B;
            else if (x == 0) t = TILE_BOX_L;
            else if (x == 19) t = TILE_BOX_R;
            else t = TILE_SPACE;
            VBK_REG = VBK_TILES;
            set_bkg_tile_xy(x, y, t);
            VBK_REG = VBK_ATTRIBUTES;
            set_bkg_tile_xy(x, y, PAL_TITLE);
        }
    }
    VBK_REG = VBK_TILES;

    put_bg_str(2,  2, "* ACT 1 COMPLETE *", PAL_TITLE);
    put_bg_str(2,  5, "KORNDY & MR. PORKY", PAL_TITLE);
    put_bg_str(3,  6, "STICK TOGETHER!",    PAL_TITLE);
    put_bg_str(5,  9, "NEXT STOP:",         PAL_UI);
    put_bg_str(3, 11, "> BRAMBLOS <",       PAL_TITLE);
    put_bg_str(2, 14, "PRESS A TO EXPLORE", PAL_UI);
    put_bg_str(5, 15, "BURROWEN!",          PAL_UI);

    screen_fade_in_black(bg_palettes, 8, NULL, 0);
    sfx_victory();

    prev_keys = joypad();
    while (1) {
        vsync();
        keys = joypad();
        if ((keys & (J_A | J_START)) && !(prev_keys & (J_A | J_START))) {
            sfx_start();
            break;
        }
        prev_keys = keys;
    }

    screen_fade_out_black(bg_palettes, 8, NULL, 0);
}

/* =========================================================================
 * 5. BANK 6 TITLE SCREEN & COMEDIC SCREEN-SHAKE FX (Moved from Bank 0)
 * ========================================================================= */
static const palette_color_t pal_sepia_pop_b6[4] = {
    RGB(31, 24, 14), RGB(29, 14, 6), RGB(18, 5, 3), RGB(5, 1, 1),
};

static const palette_color_t pal_metal_rage_b6[4] = {
    RGB(28, 3, 3), RGB(18, 1, 1), RGB(8, 0, 0), RGB(0, 0, 0),
};

void fx_flash_shake_banked(uint8_t is_metal, uint8_t frames,
                           int16_t cam_x, int16_t cam_y) BANKED {
    const palette_color_t *pal4 = is_metal ? pal_metal_rage_b6 : pal_sepia_pop_b6;
    uint8_t i, p;
    static const int8_t shake_x[4] = { -3, 3, -2, 2 };
    static const int8_t shake_y[4] = {  2, -2, -3, 3 };

    vsync();
    for (p = 0; p < 8; p++) {
        set_bkg_palette(p, 1, pal4);
        set_sprite_palette(p, 1, pal4);
    }

    for (i = 0; i < frames; i++) {
        vsync();
        move_bkg((uint8_t)(cam_x + shake_x[i & 3]),
                 (uint8_t)(cam_y + shake_y[i & 3]));
    }

    vsync();
    set_bkg_palette(0, 8, bg_palettes);
    set_sprite_palette(0, 8, spr_palettes);
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
}

static palette_color_t lerp_rgb555(palette_color_t src, palette_color_t dst, uint8_t s) {
    uint8_t inv = (uint8_t)(16U - s);
    uint8_t r = (uint8_t)((((uint16_t)(src & 31U) * inv) + ((uint16_t)(dst & 31U) * s)) >> 4);
    uint8_t g = (uint8_t)((((uint16_t)((src >> 5) & 31U) * inv) + ((uint16_t)((dst >> 5) & 31U) * s)) >> 4);
    uint8_t b = (uint8_t)((((uint16_t)((src >> 10) & 31U) * inv) + ((uint16_t)((dst >> 10) & 31U) * s)) >> 4);
    return RGB(r, g, b);
}

void fx_microwave_flashback_banked(int16_t cam_x, int16_t cam_y,
                                   int16_t kx, int16_t ky) BANKED {
    static const int8_t shake_x[4] = { -3, 3, -2, 2 };
    static const int8_t shake_y[4] = {  2, -2, -3, 3 };
    static const uint8_t fade_s[9] = { 2, 4, 6, 8, 10, 12, 14, 15, 16 };
    static const char caption[19]  = "      2004...     ";
    palette_color_t tmp_bg[32], tmp_spr[32];
    uint8_t row0[20], row1[20], row2[20], attr[20];
    uint8_t i, f, oam;

    row0[0] = TILE_BOX_TL; row0[19] = TILE_BOX_TR;
    row1[0] = TILE_BOX_L;  row1[19] = TILE_BOX_R;
    row2[0] = TILE_BOX_BL; row2[19] = TILE_BOX_BR;
    for (i = 1; i < 19; i++) {
        row0[i] = TILE_BOX_T;
        row1[i] = char_to_tile(caption[i - 1]);
        row2[i] = TILE_BOX_B;
    }
    for (i = 0; i < 20; i++) attr[i] = 0;

    VBK_REG = VBK_TILES;
    set_win_tiles(0, 0, 20, 1, row0);
    set_win_tiles(0, 1, 20, 1, row1);
    set_win_tiles(0, 2, 20, 1, row2);
    VBK_REG = VBK_ATTRIBUTES;
    set_win_tiles(0, 0, 20, 1, attr);
    set_win_tiles(0, 1, 20, 1, attr);
    set_win_tiles(0, 2, 20, 1, attr);
    VBK_REG = VBK_TILES;

    vsync();
    move_win(7, 120);
    SHOW_WIN;
    oam = 0;
    oam = draw_korndy(oam, kx - cam_x, ky - cam_y, DIR_UP, 0, DISGUISE_NONE);
    oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG,
                         HEDGEHOG_INT_X - cam_x, HEDGEHOG_INT_Y - cam_y);
    hide_sprites_from(oam);

    /* Smooth 18-frame RGB555 interpolation from full color -> warm sepia */
    for (f = 0; f < 9; f++) {
        uint8_t s = fade_s[f];
        for (i = 0; i < 32; i++) {
            palette_color_t dst = pal_sepia_pop_b6[i & 3];
            tmp_bg[i]  = lerp_rgb555(bg_palettes[i],  dst, s);
            tmp_spr[i] = lerp_rgb555(spr_palettes[i], dst, s);
        }
        vsync();
        set_bkg_palette(0, 8, tmp_bg);
        set_sprite_palette(0, 8, tmp_spr);
        vsync();
    }

    /* 2004 sepia memory: 30f lean at microwave -> POP! + 20f shake -> 40f popped hold */
    for (f = 0; f < 90; f++) {
        int16_t cur_ky = ky;
        if (f >= 10 && f < 30) cur_ky = ky - 1;
        if (f == 30) sfx_pop();

        vsync();
        if (f >= 30 && f < 50) {
            move_bkg((uint8_t)(cam_x + shake_x[f & 3]),
                     (uint8_t)(cam_y + shake_y[f & 3]));
        } else if (f == 50) {
            move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
        }

        oam = 0;
        if (f < 30) {
            oam = draw_korndy(oam, kx - cam_x, cur_ky - cam_y, DIR_UP, 0, DISGUISE_NONE);
        } else {
            oam = draw_korndy(oam, kx - cam_x, ky - cam_y, DIR_DOWN, 0, DISGUISE_POPPED);
        }
        oam = draw_16x16_npc(oam, SPR_HEDGEHOG_BASE, OPAL_HEDGEHOG,
                             HEDGEHOG_INT_X - cam_x, HEDGEHOG_INT_Y - cam_y);
        hide_sprites_from(oam);
    }

    /* Punchy hard cut back to full color present kitchen */
    vsync();
    HIDE_WIN;
    set_bkg_palette(0, 8, bg_palettes);
    set_sprite_palette(0, 8, spr_palettes);
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
}

void fx_tremor_banked(uint8_t frames, int16_t cam_x, int16_t cam_y) BANKED {
    uint8_t i;
    static const int8_t shake[4] = { -2, 2, -1, 1 };
    for (i = 0; i < frames; i++) {
        vsync();
        move_bkg((uint8_t)(cam_x + shake[i & 3]), (uint8_t)cam_y);
    }
    vsync();
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
}

static void draw_title_bg_b6(void) {
    uint8_t x, y;

    DISPLAY_OFF;
    HIDE_WIN;
    hide_sprites_from(0);
    move_bkg(0, 0);

    for (y = 0; y < 18; y++) {
        for (x = 0; x < 20; x++) {
            VBK_REG = VBK_TILES;
            set_bkg_tile_xy(x, y, TILE_SPACE);
            VBK_REG = VBK_ATTRIBUTES;
            set_bkg_tile_xy(x, y, PAL_TITLE);
        }
    }

    for (x = 0; x < 20; x++) {
        VBK_REG = VBK_TILES;
        set_bkg_tile_xy(x, 1, TILE_ACCENT);
        set_bkg_tile_xy(x, 16, TILE_ACCENT);
        VBK_REG = VBK_ATTRIBUTES;
        set_bkg_tile_xy(x, 1, PAL_TITLE);
        set_bkg_tile_xy(x, 16, PAL_TITLE);
    }

    VBK_REG = VBK_TILES;
    set_bkg_tile_xy(2, 3, TILE_STAR);
    set_bkg_tile_xy(17, 3, TILE_STAR);
    set_bkg_tile_xy(3, 10, TILE_STAR);
    set_bkg_tile_xy(16, 10, TILE_STAR);

    put_bg_str(1, 3, "KORNDY & MR. PORKY", PAL_TITLE);
    put_bg_str(3, 5, "STICK TOGETHER",     PAL_TITLE);
    put_bg_str(4, 7, "- BURROWEN -",       PAL_TITLE);
#if DEV_BUILD
    put_bg_str(1, 15, "SELECT: SCENE JUMP", PAL_UI);
#endif

    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;
}

#if DEV_BUILD
static const char *const dev_scene_labels[SCENE_PRESET_COUNT] = {
    "1.S1: BUNGALOW",
    "2.S2: BURROWEN",
    "3.S3: MARKET",
    "4.S5: DEADLIFT",
    "5.S6: BRIDGE BOSS",
    "6.M4: BRAMBLOS",
    "7.M4: RAVINE POP",
    "8.M5: BULK DEPOT",
};

static uint8_t dev_scene_select_run_b6(void) {
    uint8_t x, y, t, i;
    uint8_t sel = 0;
    uint8_t keys, prev_keys;

    while (joypad() & J_SELECT) vsync();

    DISPLAY_OFF;
    HIDE_WIN;
    hide_sprites_from(0);
    move_bkg(0, 0);

    for (y = 0; y < 18; y++) {
        for (x = 0; x < 20; x++) {
            if (y == 0 && x == 0) t = TILE_BOX_TL;
            else if (y == 0 && x == 19) t = TILE_BOX_TR;
            else if (y == 17 && x == 0) t = TILE_BOX_BL;
            else if (y == 17 && x == 19) t = TILE_BOX_BR;
            else if (y == 0) t = TILE_BOX_T;
            else if (y == 17) t = TILE_BOX_B;
            else if (x == 0) t = TILE_BOX_L;
            else if (x == 19) t = TILE_BOX_R;
            else t = TILE_SPACE;
            VBK_REG = VBK_TILES;
            set_bkg_tile_xy(x, y, t);
            VBK_REG = VBK_ATTRIBUTES;
            set_bkg_tile_xy(x, y, PAL_UI);
        }
    }
    VBK_REG = VBK_TILES;

    put_bg_str(2, 2, "DEV SCENE SELECT", PAL_TITLE);
    for (i = 0; i < SCENE_PRESET_COUNT; i++) {
        uint8_t row = (uint8_t)(4 + i);
        uint8_t pal = (i == sel) ? PAL_TITLE : PAL_UI;
        put_bg_str(1, row, (i == sel) ? ">" : " ", pal);
        put_bg_str(2, row, dev_scene_labels[i], pal);
    }
    put_bg_str(2, 16, "A:GO    B:TITLE", PAL_UI);

    SHOW_BKG;
    HIDE_SPRITES;
    DISPLAY_ON;

    prev_keys = joypad();
    while (1) {
        uint8_t prev_sel = sel;
        vsync();
        keys = joypad();

        if ((keys & J_UP) && !(prev_keys & J_UP)) {
            sel = (sel == 0) ? (uint8_t)(SCENE_PRESET_COUNT - 1) : (uint8_t)(sel - 1);
            sfx_talk();
        } else if ((keys & J_DOWN) && !(prev_keys & J_DOWN)) {
            sel = (sel + 1 >= SCENE_PRESET_COUNT) ? 0 : (uint8_t)(sel + 1);
            sfx_talk();
        } else if ((keys & (J_A | J_START)) && !(prev_keys & (J_A | J_START))) {
            sfx_start();
            while (joypad() & (J_A | J_START)) vsync();
            return sel;
        } else if ((keys & J_B) && !(prev_keys & J_B)) {
            sfx_bump();
            while (joypad() & J_B) vsync();
            return 0xFF;
        }

        if (sel != prev_sel) {
            uint8_t old_row = (uint8_t)(4 + prev_sel);
            uint8_t new_row = (uint8_t)(4 + sel);
            put_bg_str(1, old_row, " ", PAL_UI);
            put_bg_str(2, old_row, dev_scene_labels[prev_sel], PAL_UI);
            put_bg_str(1, new_row, ">", PAL_TITLE);
            put_bg_str(2, new_row, dev_scene_labels[sel], PAL_TITLE);
        }

        prev_keys = keys;
    }
}
#endif

uint8_t title_screen_run_banked(void) BANKED {
    uint8_t y, tick = 0;
    uint8_t keys, prev_keys;

    draw_title_bg_b6();

    prev_keys = joypad();
    while (1) {
        uint8_t f, oam;
        vsync();
        tick++;

        f = (tick >> 4) & 1;
        oam = 0;
        oam = draw_korndy(oam, 58, 78, 0, f, DISGUISE_NONE);
        oam = draw_porky(oam,  88, 78, 0, (uint8_t)(1 - f));
        hide_sprites_from(oam);

        if ((tick & 0x1F) == 0) {
            if (tick & 0x20) {
                put_bg_str(4, 13, "           ", PAL_TITLE);
            } else {
                put_bg_str(4, 13, "PRESS START", PAL_TITLE);
            }
        }

        keys = joypad();
#if DEV_BUILD
        if ((keys & J_SELECT) && !(prev_keys & J_SELECT)) {
            uint8_t chosen;
            sfx_talk();
            chosen = dev_scene_select_run_b6();
            if (chosen != 0xFF) {
                return chosen;
            }
            draw_title_bg_b6();
            tick = 0;
            prev_keys = joypad();
            continue;
        }
#endif
        if (((keys & (J_START | J_A)) != 0) && ((prev_keys & (J_START | J_A)) == 0)) {
            sfx_start();
            put_bg_str(4, 13, "PRESS START", PAL_TITLE);
            for (y = 0; y < 20; y++) {
                vsync();
            }
            break;
        }
        prev_keys = keys;
    }

    while (joypad() & (J_START | J_A)) {
        vsync();
    }
    return SCENE_PRESET_S1_BUNGALOW;
}
