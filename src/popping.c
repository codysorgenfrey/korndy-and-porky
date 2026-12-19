#pragma bank 8

#include "popping.h"
#include "boss_fluffy.h"
#include "tiles.h"
#include "map_burrowen.h"
#include "dialogue.h"
#include "scripts.h"
#include "sound.h"
#include "conv_view.h"

/* Weighty 24-frame parabolic arc Z-heights (peak 26px) */
static const int8_t pop_arc_z[24] = {
     4,  8, 12, 15, 18, 20, 22, 24,
    25, 26, 26, 26, 26, 25, 24, 22,
    20, 18, 15, 12,  8,  5,  2,  0
};

/* Small comedic radial rattle hop for nearby hedgehog */
static const int8_t hh_hop_z[16] = {
    2, 4, 6, 7, 8, 8, 7, 6,
    4, 2, 0, 2, 3, 2, 1, 0
};

static uint8_t spot_walkable_b8(int16_t x, int16_t y) {
    if (x < 24 || x > 216 || y < 24 || y > 224) return 0;
    if (map_is_solid_px(x + 3,  y + 7))  return 0;
    if (map_is_solid_px(x + 12, y + 7))  return 0;
    if (map_is_solid_px(x + 3,  y + 14)) return 0;
    if (map_is_solid_px(x + 12, y + 14)) return 0;
    return 1;
}

static void sync_and_render_b8(PopState *ps, SceneRenderState *rs,
                               int16_t lx, int16_t ly, uint8_t ldir, uint8_t lchar,
                               uint8_t lframe,
                               int16_t fx, int16_t fy, uint8_t fdir, uint8_t fframe,
                               uint8_t moved) {
    rs->lead_x            = lx;
    rs->lead_y            = ly;
    rs->lead_dir          = ldir;
    rs->lead_char         = lchar;
    rs->lead_frame        = lframe;
    rs->fol_x             = fx;
    rs->fol_y             = fy;
    rs->fol_dir           = fdir;
    rs->fol_frame         = fframe;
    rs->moved             = moved;
    rs->ravine_hh_x       = ps->hh_x;
    rs->ravine_hh_y       = ps->hh_y;
    rs->ravine_hh_z       = ps->hh_z;
    rs->pop_cooldown      = ps->cooldown;
    rs->pop_pfft_timer    = ps->pfft_timer;
    rs->pop_ready_sparkle = ps->ready_sparkle;
    rs->npc_ticks++;
    render_scene_banked(rs);
}

static void clear_pop_fx_b8(SceneRenderState *rs) {
    rs->pop_fx_tile    = 0;
    rs->pop_fx2_tile   = 0;
    rs->korndy_hot_red = 0;
    rs->lead_z         = 0;
    rs->shake_x        = 0;
    rs->shake_y        = 0;
}

void pop_init_b8(PopState *ps) BANKED {
    ps->unlocked        = 0;
    ps->cutscene_done   = 0;
    ps->trigger_idx     = 0;
    ps->cooldown        = 0;
    ps->pfft_timer      = 0;
    ps->ready_sparkle   = 0;
    ps->solo_porky      = 0;
    ps->korndy_wait_x   = 112;
    ps->korndy_wait_y   = 132;
    ps->korndy_wait_dir = DIR_UP;
    ps->hh_x            = RAVINE_HH_START_X;
    ps->hh_y            = RAVINE_HH_START_Y;
    ps->hh_z            = 0;
    ps->hh_rattle_timer = 0;
}

void pop_tick_b8(PopState *ps) BANKED {
    if (ps->cooldown > 0) {
        ps->cooldown--;
        if (ps->cooldown == 0) {
            /* Fresh yellow cob snaps back with quick sparkle & chirp! */
            ps->ready_sparkle = 18;
            sfx_sparkle();
        }
    }
    if (ps->pfft_timer > 0) {
        ps->pfft_timer--;
    }
    if (ps->ready_sparkle > 0) {
        ps->ready_sparkle--;
    }
    if (ps->hh_rattle_timer > 0) {
        ps->hh_rattle_timer--;
        ps->hh_z = hh_hop_z[15 - ps->hh_rattle_timer];
    } else {
        ps->hh_z = 0;
    }
}

/* Play 1 of 5 rotating deadpan Mr. Porky Pop-trigger micro-animations */
static void play_trigger_anim_b8(PopState *ps, SceneRenderState *rs,
                                 uint8_t trig,
                                 int16_t kx, int16_t ky, uint8_t kdir,
                                 int16_t px, int16_t py,
                                 uint8_t lchar) {
    uint8_t f;
    uint8_t pdir = (px >= kx) ? DIR_LEFT : DIR_RIGHT;
    int16_t mid_x = (kx + px) >> 1;
    int16_t mid_y = (ky + py) >> 1;

    for (f = 0; f < 30; f++) {
        int16_t cur_px = px;
        int16_t cur_kx = kx;
        rs->pop_fx_tile    = 0;
        rs->pop_fx2_tile   = 0;
        rs->korndy_hot_red = 0;
        rs->shake_x        = 0;
        rs->shake_y        = 0;

        if (trig == 0) {
            /* 1. Giant 16x16 Chrome Zippo lighter flicked under Korndy's corn chin */
            rs->pop_fx_tile = SPR1_POP_ZIPPO;
            rs->pop_fx_pal  = OPAL_EXTRA;
            rs->pop_fx_x    = kx + ((px >= kx) ? 8 : -8);
            rs->pop_fx_y    = ky - 2 - ((f >= 18) ? 3 : 0);
            if (f == 18) sfx_zippo();
        } else if (trig == 1) {
            /* 2. Giant 16x16 Stone-faced Mr. Porky haymaker fist */
            if (f < 12) {
                cur_px = px + ((px >= kx) ? 3 : -3);
            } else {
                cur_px = px + ((px >= kx) ? -4 : 4);
                rs->pop_fx_tile = SPR1_POP_FIST;
                rs->pop_fx_pal  = OPAL_PORKY_SKIN;
                rs->pop_fx_x    = kx + ((f < 16) ? -4 : 0);
                rs->pop_fx_y    = ky - 2;
                if (f == 12) {
                    sfx_bump();
                    rs->shake_x = 2;
                }
            }
        } else if (trig == 2) {
            /* 3. Giant 16x16 Twin defibrillator paddles rubbed together & zapping Korndy */
            rs->pop_fx_tile = SPR1_POP_DEFIB;
            rs->pop_fx_pal  = OPAL_KORNDY_SHOES;
            if (f < 15) {
                /* Rub paddles together with sparks */
                rs->pop_fx_x = mid_x - 4 + ((f & 2) ? 2 : -2);
                rs->pop_fx_y = mid_y - 4;
                if (f & 4) {
                    rs->pop_fx2_tile = SPR1_POP_ZAP;
                    rs->pop_fx2_pal  = OPAL_KORNDY_BODY;
                    rs->pop_fx2_x    = mid_x;
                    rs->pop_fx2_y    = mid_y - 10;
                }
                if (f == 4) sfx_equip();
            } else {
                /* Zap Korndy's temples! */
                rs->pop_fx_x     = kx;
                rs->pop_fx_y     = ky - 6;
                rs->pop_fx2_tile = SPR1_POP_ZAP;
                rs->pop_fx2_pal  = OPAL_KORNDY_BODY;
                rs->pop_fx2_x    = kx + ((f & 2) ? -4 : 12);
                rs->pop_fx2_y    = ky - 8;
                cur_kx           = kx + ((f & 1) ? 1 : -1);
                if (f == 15) sfx_rage();
            }
        } else if (trig == 3) {
            /* 4. Giant 16x16 Nuclear hot sauce bottle poured onto Korndy's kernels */
            rs->pop_fx_tile = SPR1_POP_SAUCE;
            rs->pop_fx_pal  = OPAL_EXTRA;
            rs->pop_fx_x    = kx;
            rs->pop_fx_y    = ky - 16 + ((f < 12) ? (int16_t)(f >> 1) : 6);
            if (f >= 12) {
                rs->korndy_hot_red = 1;
                cur_kx = kx + ((f & 1) ? 1 : -1);
            }
            if (f == 12 || f == 20) sfx_talk();
        } else {
            /* 5. Giant 16x16 Max-volume heavy-metal headphones jammed onto Korndy's ears */
            rs->pop_fx_tile = SPR1_POP_PHONES;
            rs->pop_fx_pal  = OPAL_KORNDY_SHOES;
            rs->pop_fx_x    = kx;
            rs->pop_fx_y    = (f < 12) ? (ky - 16 + (int16_t)f) : (ky - 4);
            if (f >= 12) {
                rs->pop_fx2_tile = SPR1_POP_ZAP;
                rs->pop_fx2_pal  = OPAL_KORNDY_BODY;
                rs->pop_fx2_x    = kx + ((f & 2) ? -6 : 14);
                rs->pop_fx2_y    = ky - 6;
                cur_kx           = kx + ((f & 1) ? 2 : -2);
                rs->shake_x      = (f & 1) ? 1 : -1;
                if (f == 12) sfx_rage();
            }
        }

        if (lchar == CHAR_KORNDY) {
            sync_and_render_b8(ps, rs, cur_kx, ky, kdir, CHAR_KORNDY, 0,
                               cur_px, py, pdir, 0, 0);
        } else {
            sync_and_render_b8(ps, rs, cur_px, py, pdir, CHAR_PORKY, 0,
                               cur_kx, ky, kdir, 0, 0);
        }
    }
    clear_pop_fx_b8(rs);
}

void pop_play_trigger_b8(PopState *ps, SceneRenderState *rs,
                         int16_t lead_x, int16_t lead_y,
                         uint8_t lead_dir, uint8_t lead_char,
                         int16_t fol_x, int16_t fol_y) BANKED {
    int16_t kx = (lead_char == CHAR_KORNDY) ? lead_x : fol_x;
    int16_t ky = (lead_char == CHAR_KORNDY) ? lead_y : fol_y;
    int16_t px = (lead_char == CHAR_KORNDY) ? fol_x  : lead_x;
    int16_t py = (lead_char == CHAR_KORNDY) ? fol_y  : lead_y;
    uint8_t trig = ps->trigger_idx;
    ps->trigger_idx = (uint8_t)((ps->trigger_idx + 1) % POP_TRIGGER_COUNT);
    play_trigger_anim_b8(ps, rs, trig, kx, ky, lead_dir, px, py, lead_char);
}

/* Compute landing spot along `dir` (44..68px across a gap, or safe fallback on flat ground) */
static void find_launch_target_b8(int16_t sx, int16_t sy, uint8_t dir,
                                  int16_t *out_x, int16_t *out_y) {
    int8_t dx = 0, dy = 0;
    int16_t d;

    if (dir == DIR_UP)    dy = -1;
    if (dir == DIR_DOWN)  dy =  1;
    if (dir == DIR_LEFT)  dx = -1;
    if (dir == DIR_RIGHT) dx =  1;

    /* Prefer ~56px arc straight across a 2-tile ravine, scanning 52..68px first */
    for (d = 56; d <= 68; d += 4) {
        int16_t tx = sx + (int16_t)dx * d;
        int16_t ty = sy + (int16_t)dy * d;
        if (spot_walkable_b8(tx, ty)) {
            *out_x = tx;
            *out_y = ty;
            return;
        }
    }
    /* Otherwise scan shorter distances 52 down to 8 so we never land inside a wall/ravine */
    for (d = 52; d >= 8; d -= 4) {
        int16_t tx = sx + (int16_t)dx * d;
        int16_t ty = sy + (int16_t)dy * d;
        if (spot_walkable_b8(tx, ty)) {
            *out_x = tx;
            *out_y = ty;
            return;
        }
    }
    *out_x = sx;
    *out_y = sy;
}

void pop_run_ravine_cutscene_b8(PopState *ps, SceneRenderState *rs,
                                int16_t *lead_x, int16_t *lead_y,
                                uint8_t *lead_dir, uint8_t *lead_char,
                                int16_t *fol_x, int16_t *fol_y,
                                uint8_t *fol_dir) BANKED {
    int16_t kx = 112, ky = 132;
    int16_t px = 132, py = 132;
    int16_t land_x = 124, land_y = 72;
    uint8_t f;

    /* 1. Korndy paces dramatically left and right along the ravine edge! */
    for (f = 0; f < 40; f++) {
        uint8_t kdir;
        if (f < 10) {
            kx--;
            kdir = DIR_LEFT;
        } else if (f < 30) {
            kx++;
            kdir = DIR_RIGHT;
        } else {
            kx--;
            kdir = DIR_LEFT;
        }
        sync_and_render_b8(ps, rs, kx, ky, kdir, CHAR_KORNDY, (uint8_t)((f >> 2) & 1),
                           px, py, DIR_UP, 0, 0);
    }
    kx = 112;
    sync_and_render_b8(ps, rs, kx, ky, DIR_UP, CHAR_KORNDY, 0,
                       px, py, DIR_UP, 0, 0);

    dialogue_show_pages(dlg_ravine_pace, 2);

    /* 2. Silent Mr. Porky turns deadpan toward Korndy & pulls out chrome Zippo lighter */
    for (f = 0; f < 24; f++) {
        rs->pop_fx_tile = (f >= 8) ? SPR1_POP_ZIPPO : 0;
        rs->pop_fx_pal  = OPAL_EXTRA;
        rs->pop_fx_x    = kx + 10;
        rs->pop_fx_y    = ky - 2;
        if (f == 8) sfx_zippo();
        sync_and_render_b8(ps, rs, kx, ky, DIR_RIGHT, CHAR_KORNDY, 0,
                           px, py, DIR_LEFT, 0, 0);
    }

    dialogue_show_pages(dlg_ravine_zippo, 2);

    /* 3. Mr. Porky flicks the Zippo under Korndy's chin -> KABOOM!! */
    for (f = 0; f < 12; f++) {
        rs->pop_fx_tile = SPR1_POP_ZIPPO;
        rs->pop_fx_pal  = OPAL_EXTRA;
        rs->pop_fx_x    = kx + 8;
        rs->pop_fx_y    = ky - 5;
        if (f == 2) sfx_zippo();
        sync_and_render_b8(ps, rs, kx, ky, DIR_RIGHT, CHAR_KORNDY, 0,
                           px, py, DIR_LEFT, 0, 0);
    }

    /* KABOOM! Korndy violently POPS, launching Mr. Porky in a weighty parabolic arc! */
    sfx_pop();
    ps->cooldown        = POP_COOLDOWN_FRAMES;
    ps->hh_rattle_timer = 16;

    for (f = 0; f < 24; f++) {
        int16_t cur_px = px + (int16_t)(((land_x - px) * (int16_t)(f + 1)) / 24);
        int16_t cur_py = py + (int16_t)(((land_y - py) * (int16_t)(f + 1)) / 24);
        if (ps->hh_rattle_timer > 0) {
            ps->hh_rattle_timer--;
            ps->hh_z = hh_hop_z[15 - ps->hh_rattle_timer];
        } else {
            ps->hh_z = 0;
        }
        rs->lead_z = pop_arc_z[f];
        if (f < 10) {
            rs->pop_fx_tile  = SPR1_POP_BLAST;
            rs->pop_fx_pal   = OPAL_EXTRA;
            rs->pop_fx_x     = kx + 4;
            rs->pop_fx_y     = ky - 4;
            rs->pop_fx2_tile = SPR1_POP_SMOKE_L;
            rs->pop_fx2_pal  = OPAL_KORNDY_SHOES;
            rs->pop_fx2_x    = kx + 10;
            rs->pop_fx2_y    = ky - 8 - (int16_t)f;
            rs->shake_x      = (f & 1) ? 2 : -2;
            rs->shake_y      = (f & 2) ? 1 : -1;
        } else {
            rs->pop_fx_tile  = 0;
            rs->pop_fx2_tile = 0;
            rs->shake_x      = 0;
            rs->shake_y      = 0;
        }
        sync_and_render_b8(ps, rs, cur_px, cur_py, DIR_UP, CHAR_PORKY, 0,
                           kx, ky, DIR_UP, 0, 0);
    }

    /* Heavy landing thud on far ledge! */
    clear_pop_fx_b8(rs);
    sfx_bump();
    for (f = 0; f < 8; f++) {
        rs->shake_y = (f < 4) ? ((f & 1) ? 2 : -2) : 0;
        sync_and_render_b8(ps, rs, land_x, land_y, DIR_DOWN, CHAR_PORKY, 0,
                           kx, ky, DIR_UP, 0, 0);
    }
    rs->shake_y = 0;

    /* Korndy shakes off the smoke -> snaps back to yellow cob with sparkle & chirp! */
    ps->cooldown      = 0;
    ps->ready_sparkle = 18;
    sfx_sparkle();
    for (f = 0; f < 18; f++) {
        if (ps->ready_sparkle > 0) ps->ready_sparkle--;
        sync_and_render_b8(ps, rs, land_x, land_y, DIR_DOWN, CHAR_PORKY, 0,
                           kx, ky, DIR_UP, 0, 0);
    }

    dialogue_show_pages(dlg_ravine_unlock, 2);

    /* Unlock On-Demand Popping & hand solo control directly to Mr. Porky on far ledge! */
    ps->unlocked        = 1;
    ps->cutscene_done   = 1;
    ps->trigger_idx     = 1; /* Next press shows Stone-Faced Haymaker! */
    ps->solo_porky      = 1;
    ps->korndy_wait_x   = kx;
    ps->korndy_wait_y   = ky;
    ps->korndy_wait_dir = DIR_UP;

    *lead_char = CHAR_PORKY;
    *lead_x    = land_x;
    *lead_y    = land_y;
    *lead_dir  = DIR_UP;
    *fol_x     = kx;
    *fol_y     = ky;
    *fol_dir   = DIR_UP;
}

/* Check if the launchable hedgehog is directly in front of Korndy/lead (~1 tile in `dir`) */
static uint8_t hedgehog_in_front_b8(const PopState *ps, uint8_t map_id,
                                    int16_t rx, int16_t ry, uint8_t dir) {
    int16_t dx, dy;
    if (map_id != MAP_BRAMBLOS_RAVINE) return 0;
    dx = ps->hh_x - rx;
    dy = ps->hh_y - ry;
    if (dir == DIR_UP)    return (dy <= -4 && dy >= -30 && dx >= -18 && dx <= 18);
    if (dir == DIR_DOWN)  return (dy >=  4 && dy <=  30 && dx >= -18 && dx <= 18);
    if (dir == DIR_LEFT)  return (dx <= -4 && dx >= -30 && dy >= -18 && dy <= 18);
    if (dir == DIR_RIGHT) return (dx >=  4 && dx <=  30 && dy >= -18 && dy <= 18);
    return 0;
}

uint8_t pop_trigger_b_b8(PopState *ps, SceneRenderState *rs,
                         int16_t *lead_x, int16_t *lead_y,
                         uint8_t *lead_dir, uint8_t *lead_char,
                         int16_t *fol_x, int16_t *fol_y,
                         uint8_t *fol_dir) BANKED {
    int16_t kx, ky, px, py;
    uint8_t dir = *lead_dir;
    uint8_t trig, hh_front, f;

    if (!ps->unlocked) return 0;

    if (ps->solo_porky) {
        /* Mr. Porky is already separated across the gap */
        sfx_bump();
        return 0;
    }

    if (ps->cooldown > 0) {
        /* Diegetic Cooldown: early B press gives a tiny "pfft" puff of smoke! */
        ps->pfft_timer = 14;
        sfx_pfft();
        return 0;
    }

    if (*lead_char == CHAR_KORNDY) {
        kx = *lead_x; ky = *lead_y;
        px = *fol_x;  py = *fol_y;
    } else {
        px = *lead_x; py = *lead_y;
        kx = *fol_x;  ky = *fol_y;
    }

    /* 1. Play 1 of 5 rotating deadpan Mr. Porky trigger micro-animations */
    trig = ps->trigger_idx;
    ps->trigger_idx = (uint8_t)((ps->trigger_idx + 1) % POP_TRIGGER_COUNT);
    play_trigger_anim_b8(ps, rs, trig, kx, ky, dir, px, py, *lead_char);

    /* 2. Check directional launch priority: hedgehog directly in front (~1 tile) vs Mr. Porky */
    hh_front = hedgehog_in_front_b8(ps, rs->map_id, *lead_x, *lead_y, dir) ||
               hedgehog_in_front_b8(ps, rs->map_id, kx, ky, dir);

    sfx_pop();
    ps->cooldown = POP_COOLDOWN_FRAMES;

    if (hh_front) {
        /* Launch the HEDGEHOG in a parabolic arc while Mr. Porky hops back a few px deadpan! */
        int16_t hh_sx = ps->hh_x;
        int16_t hh_sy = ps->hh_y;
        int16_t hh_lx, hh_ly;
        int8_t back_dx = 0, back_dy = 0;

        find_launch_target_b8(hh_sx, hh_sy, dir, &hh_lx, &hh_ly);
        if (dir == DIR_UP)    back_dy =  1;
        if (dir == DIR_DOWN)  back_dy = -1;
        if (dir == DIR_LEFT)  back_dx =  1;
        if (dir == DIR_RIGHT) back_dx = -1;

        for (f = 0; f < 24; f++) {
            int16_t wobble_px = px + (int16_t)back_dx * ((f < 8) ? (int16_t)(f >> 1) : ((f < 16) ? (int16_t)((16 - f) >> 1) : 0));
            int16_t wobble_py = py + (int16_t)back_dy * ((f < 8) ? (int16_t)(f >> 1) : ((f < 16) ? (int16_t)((16 - f) >> 1) : 0));
            ps->hh_x = hh_sx + (int16_t)(((hh_lx - hh_sx) * (int16_t)(f + 1)) / 24);
            ps->hh_y = hh_sy + (int16_t)(((hh_ly - hh_sy) * (int16_t)(f + 1)) / 24);
            ps->hh_z = pop_arc_z[f];

            if (f < 8) {
                rs->pop_fx_tile  = SPR1_POP_BLAST;
                rs->pop_fx_pal   = OPAL_EXTRA;
                rs->pop_fx_x     = kx + 4;
                rs->pop_fx_y     = ky - 4;
                rs->pop_fx2_tile = SPR1_POP_SMOKE_L;
                rs->pop_fx2_pal  = OPAL_KORNDY_SHOES;
                rs->pop_fx2_x    = kx + 8;
                rs->pop_fx2_y    = ky - 8 - (int16_t)f;
                rs->shake_x      = (f & 1) ? 2 : -2;
            } else {
                rs->pop_fx_tile  = 0;
                rs->pop_fx2_tile = 0;
                rs->shake_x      = 0;
            }

            if (*lead_char == CHAR_KORNDY) {
                sync_and_render_b8(ps, rs, kx, ky, dir, CHAR_KORNDY, 0,
                                   wobble_px, wobble_py, dir, 0, 0);
            } else {
                sync_and_render_b8(ps, rs, wobble_px, wobble_py, dir, CHAR_PORKY, 0,
                                   kx, ky, dir, 0, 0);
            }
        }
        ps->hh_x = hh_lx;
        ps->hh_y = hh_ly;
        ps->hh_z = 0;
        clear_pop_fx_b8(rs);
        sfx_bump();
        map_set_ravine_state(map_is_ravine_bridge_dropped(), ps->hh_x, ps->hh_y);
        return 1;
    } else {
        /* Launch MR. PORKY forward in facing direction! */
        int16_t land_x, land_y;
        int16_t mid_x, mid_y;
        uint8_t separated = 0;

        find_launch_target_b8(kx, ky, dir, &land_x, &land_y);

        /* Radial juice: nearby hedgehog within ~56px does a tiny comedic hop! */
        if (rs->map_id == MAP_BRAMBLOS_RAVINE) {
            int16_t hdx = ps->hh_x - kx;
            int16_t hdy = ps->hh_y - ky;
            if (hdx < 0) hdx = -hdx;
            if (hdy < 0) hdy = -hdy;
            if (hdx <= 56 && hdy <= 56) {
                ps->hh_rattle_timer = 16;
            }
        }

        for (f = 0; f < 24; f++) {
            int16_t cur_px = px + (int16_t)(((land_x - px) * (int16_t)(f + 1)) / 24);
            int16_t cur_py = py + (int16_t)(((land_y - py) * (int16_t)(f + 1)) / 24);
            if (ps->hh_rattle_timer > 0) {
                ps->hh_rattle_timer--;
                ps->hh_z = hh_hop_z[15 - ps->hh_rattle_timer];
            } else {
                ps->hh_z = 0;
            }
            rs->lead_z = pop_arc_z[f];
            if (f < 8) {
                rs->pop_fx_tile  = SPR1_POP_BLAST;
                rs->pop_fx_pal   = OPAL_EXTRA;
                rs->pop_fx_x     = kx + 4;
                rs->pop_fx_y     = ky - 4;
                rs->pop_fx2_tile = SPR1_POP_SMOKE_L;
                rs->pop_fx2_pal  = OPAL_KORNDY_SHOES;
                rs->pop_fx2_x    = kx + 10;
                rs->pop_fx2_y    = ky - 8 - (int16_t)f;
                rs->shake_x      = (f & 1) ? 2 : -2;
                rs->shake_y      = (f & 2) ? 1 : -1;
            } else {
                rs->pop_fx_tile  = 0;
                rs->pop_fx2_tile = 0;
                rs->shake_x      = 0;
                rs->shake_y      = 0;
            }
            sync_and_render_b8(ps, rs, cur_px, cur_py, dir, CHAR_PORKY, 0,
                               kx, ky, dir, 0, 0);
        }

        clear_pop_fx_b8(rs);
        sfx_bump();
        for (f = 0; f < 6; f++) {
            rs->shake_y = (f < 4) ? ((f & 1) ? 2 : -2) : 0;
            sync_and_render_b8(ps, rs, land_x, land_y, dir, CHAR_PORKY, 0,
                               kx, ky, dir, 0, 0);
        }
        rs->shake_y = 0;

        /* Check if a ravine/solid obstacle separates Korndy from Mr. Porky */
        mid_x = (kx + land_x) >> 1;
        mid_y = (ky + land_y) >> 1;
        if (map_is_solid_px(mid_x + 8, mid_y + 10)) {
            separated = 1;
        }

        if (separated) {
            /* Control switches directly to Mr. Porky while Korndy waits on the near bank! */
            ps->solo_porky      = 1;
            ps->korndy_wait_x   = kx;
            ps->korndy_wait_y   = ky;
            ps->korndy_wait_dir = dir;
            *lead_char = CHAR_PORKY;
            *lead_x    = land_x;
            *lead_y    = land_y;
            *lead_dir  = dir;
            *fol_x     = kx;
            *fol_y     = ky;
            *fol_dir   = dir;
        } else {
            /* Flat ground: Mr. Porky lands ahead and duo stays together smoothly */
            *lead_char = CHAR_PORKY;
            *lead_x    = land_x;
            *lead_y    = land_y;
            *lead_dir  = dir;
            *fol_x     = kx;
            *fol_y     = ky;
            *fol_dir   = dir;
        }
        return 2;
    }
}

void pop_run_bridge_drop_and_rejoin_b8(PopState *ps, SceneRenderState *rs,
                                       int16_t *lead_x, int16_t *lead_y,
                                       uint8_t *lead_dir, uint8_t *lead_char,
                                       int16_t *fol_x, int16_t *fol_y,
                                       uint8_t *fol_dir) BANKED {
    uint8_t f;

    /* 1. Chunky switch clicks down & log bridge drops across the 2-tile ravine! */
    sfx_switch();
    map_drop_ravine_bridge();
    for (f = 0; f < 16; f++) {
        rs->shake_y = (f < 10) ? ((f & 1) ? 2 : -2) : 0;
        sync_and_render_b8(ps, rs, *lead_x, *lead_y, *lead_dir, *lead_char, 0,
                           *fol_x, *fol_y, *fol_dir, 0, 0);
    }
    rs->shake_y = 0;

    dialogue_show_pages(dlg_ravine_bridge_drop, 1);

    /* 2. If Korndy is waiting on the near bank, he automatically jogs across to rejoin! */
    if (ps->solo_porky) {
        int16_t kx = ps->korndy_wait_x;
        int16_t ky = ps->korndy_wait_y;
        uint8_t kdir = DIR_RIGHT;
        uint8_t step = 0;
        int16_t target_x = *lead_x;
        int16_t target_y = *lead_y;
        int16_t safe_y;

        /* Pick a guaranteed walkable spot right beside Mr. Porky (never in ravine or trees!) */
        if (spot_walkable_b8(*lead_x - 16, *lead_y)) {
            target_x = *lead_x - 16; target_y = *lead_y;
        } else if (spot_walkable_b8(*lead_x, *lead_y - 16)) {
            target_x = *lead_x; target_y = *lead_y - 16;
        } else if (spot_walkable_b8(*lead_x + 16, *lead_y)) {
            target_x = *lead_x + 16; target_y = *lead_y;
        } else if (spot_walkable_b8(*lead_x, *lead_y + 16)) {
            target_x = *lead_x; target_y = *lead_y + 16;
        }

        safe_y = (target_y <= 76) ? target_y : 76;

        /* Phase A: jog horizontally to bridge south entrance x=120 */
        while (kx != 120) {
            if (kx < 120) { kx += 2; if (kx > 120) kx = 120; kdir = DIR_RIGHT; }
            else          { kx -= 2; if (kx < 120) kx = 120; kdir = DIR_LEFT;  }
            step++;
            sync_and_render_b8(ps, rs, *lead_x, *lead_y, DIR_DOWN, CHAR_PORKY, 0,
                               kx, ky, kdir, (uint8_t)((step >> 2) & 1), 1);
        }
        /* Phase B: jog straight north across the new log bridge into safe far-ledge clearing */
        while (ky > safe_y) {
            ky -= 2;
            if (ky < safe_y) ky = safe_y;
            step++;
            sync_and_render_b8(ps, rs, *lead_x, *lead_y, DIR_DOWN, CHAR_PORKY, 0,
                               kx, ky, DIR_UP, (uint8_t)((step >> 2) & 1), 1);
        }
        /* Phase C: jog horizontally to target_x on the clear far ledge */
        while (kx != target_x) {
            if (kx < target_x) { kx += 2; if (kx > target_x) kx = target_x; kdir = DIR_RIGHT; }
            else               { kx -= 2; if (kx < target_x) kx = target_x; kdir = DIR_LEFT;  }
            step++;
            sync_and_render_b8(ps, rs, *lead_x, *lead_y, DIR_LEFT, CHAR_PORKY, 0,
                               kx, ky, kdir, (uint8_t)((step >> 2) & 1), 1);
        }
        /* Phase D: adjust vertically to target_y if needed */
        while (ky != target_y) {
            if (ky < target_y) { ky += 2; if (ky > target_y) ky = target_y; kdir = DIR_DOWN; }
            else               { ky -= 2; if (ky < target_y) ky = target_y; kdir = DIR_UP;   }
            step++;
            sync_and_render_b8(ps, rs, *lead_x, *lead_y, DIR_LEFT, CHAR_PORKY, 0,
                               kx, ky, kdir, (uint8_t)((step >> 2) & 1), 1);
        }

        ps->solo_porky = 0;
        *fol_x   = kx;
        *fol_y   = ky;
        *fol_dir = kdir;
        sfx_heal();
        sync_and_render_b8(ps, rs, *lead_x, *lead_y, DIR_DOWN, CHAR_PORKY, 0,
                           *fol_x, *fol_y, DIR_DOWN, 0, 0);
    }
}
