#include "scene_render.h"
#include "tiles.h"
#include "map_burrowen.h"
#include "conv_view.h"
#include "boss_fluffy.h"
#include "depot.h"

#define ACTOR_KORNDY     0
#define ACTOR_PORKY      1
#define ACTOR_PILLOWHEAD 2
#define ACTOR_HEDGEHOG   3
#define ACTOR_FLUFFY     4
#define ACTOR_PASTERICK  5
#define ACTOR_TOWNIE1    6
#define ACTOR_TOWNIE2    7
#define ACTOR_TOWNIE3    8
#define ACTOR_ALEXANDER  9
#define ACTOR_BRAD       10

static uint8_t draw_16x16_b1(uint8_t oam, uint8_t base_tile, uint8_t pal,
                             int16_t sx, int16_t sy) {
    uint8_t r, c;
    uint8_t prop = (uint8_t)(OAM_BANK1 | pal);
    if (sx < -16 || sx >= 168 || sy < -16 || sy >= 152) return oam;
    for (r = 0; r < 2; r++) {
        for (c = 0; c < 2; c++) {
            set_sprite_tile(oam, (uint8_t)(base_tile + r * 2 + c));
            set_sprite_prop(oam, prop);
            move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16 + r * 8));
            oam++;
        }
    }
    return oam;
}

static uint8_t draw_16x24_b1(uint8_t oam, uint8_t base_tile, uint8_t pal,
                             int16_t sx, int16_t sy) {
    uint8_t r, c;
    uint8_t prop = (uint8_t)(OAM_BANK1 | pal);
    if (sx < -16 || sx >= 168 || sy < -24 || sy >= 152) return oam;
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 2; c++) {
            set_sprite_tile(oam, (uint8_t)(base_tile + r * 2 + c));
            set_sprite_prop(oam, prop);
            move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16 + r * 8));
            oam++;
        }
    }
    return oam;
}

static uint8_t draw_camp_human_b7(uint8_t oam, uint8_t base_tile,
                                  uint8_t body_pal, int16_t sx, int16_t sy,
                                  uint8_t frame) {
    uint8_t r, c;
    uint8_t base = (uint8_t)(base_tile + frame * 6);
    if (sx < -16 || sx >= 168 || sy < -24 || sy >= 152) {
        return oam;
    }
    for (r = 0; r < 3; r++) {
        uint8_t pal = (r == 0) ? OPAL_HEDGEHOG
                    : (r == 1) ? OPAL_KORNDY_HEAD : body_pal;
        uint8_t prop = (uint8_t)(OAM_BANK1 | pal);
        for (c = 0; c < 2; c++) {
            set_sprite_tile(oam, (uint8_t)(base + r * 2 + c));
            set_sprite_prop(oam, prop);
            move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(sy + 16 + r * 8));
            oam++;
        }
    }
    return oam;
}

typedef struct {
    uint8_t kind;
    int16_t sx;
    int16_t sy;
    int16_t foot_y;
    uint8_t dir;
    uint8_t frame;
} ActorDraw;

static void sort_actors_by_foot_y_desc(ActorDraw *a, uint8_t n) {
    uint8_t i, j;
    for (i = 1; i < n; i++) {
        ActorDraw key = a[i];
        j = i;
        while (j > 0 && a[j - 1].foot_y < key.foot_y) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = key;
    }
}

static uint8_t draw_pop_fx_sprite(uint8_t oam, uint8_t tile, uint8_t pal,
                                  int16_t sx, int16_t sy) {
    uint8_t prop, bx, by, r, c;
    if (tile == 0) return oam;
    if (sx < -16 || sx >= 168 || sy < -16 || sy >= 152) return oam;
    prop = (uint8_t)(OAM_BANK1 | pal);
    bx = (uint8_t)(sx + 8);
    by = (uint8_t)(sy + 16);
    if (tile >= SPR1_POP_ZIPPO && tile < SPR1_POP_SMOKE_L) {
        if (oam + 3 >= 40) return oam;
        for (r = 0; r < 2; r++) {
            for (c = 0; c < 2; c++) {
                set_sprite_tile(oam, tile++);
                set_sprite_prop(oam, prop);
                move_sprite(oam, (uint8_t)(bx + (c << 3)), (uint8_t)(by + (r << 3)));
                oam++;
            }
        }
    } else if (oam < 40) {
        set_sprite_tile(oam, tile);
        set_sprite_prop(oam, prop);
        move_sprite(oam, bx, by);
        oam++;
    }
    return oam;
}

static uint8_t draw_korndy_pop_fx(uint8_t oam, uint8_t k_start, int16_t sx, int16_t sy,
                                  const SceneRenderState *s) {
    if (s->korndy_hot_red) {
        uint8_t t_idx;
        for (t_idx = k_start; t_idx < (uint8_t)(k_start + 4) && t_idx < oam; t_idx++) {
            set_sprite_prop(t_idx, (uint8_t)((get_sprite_prop(t_idx) & 0xF8U) | OPAL_EXTRA));
        }
    }
    if (s->pop_cooldown > 0 && oam < 40) {
        uint8_t rise = (uint8_t)((s->npc_ticks >> 2) & 7);
        set_sprite_tile(oam, SPR1_POP_SMOKE_S);
        set_sprite_prop(oam, (uint8_t)(OAM_BANK1 | OPAL_KORNDY_SHOES));
        move_sprite(oam, (uint8_t)(sx + 12 + ((s->npc_ticks & 8) ? 1 : -1)),
                         (uint8_t)(sy + 4 - rise));
        oam++;
    }
    if (s->pop_pfft_timer > 0 && oam < 40) {
        uint8_t pf = (uint8_t)(14 - s->pop_pfft_timer);
        set_sprite_tile(oam, SPR1_POP_SMOKE_S);
        set_sprite_prop(oam, (uint8_t)(OAM_BANK1 | OPAL_KORNDY_SHOES));
        move_sprite(oam, (uint8_t)(sx + 4 - (pf >> 1)),
                         (uint8_t)(sy + 6 - (pf >> 1)));
        oam++;
    }
    if (s->pop_ready_sparkle > 0 && oam + 1 < 40) {
        uint8_t sp_off = (uint8_t)((18 - s->pop_ready_sparkle) >> 2);
        set_sprite_tile(oam, SPR1_POP_SPARK);
        set_sprite_prop(oam, (uint8_t)(OAM_BANK1 | OPAL_KORNDY_BODY));
        move_sprite(oam, (uint8_t)(sx + 4 - sp_off), (uint8_t)(sy + 6 - sp_off));
        oam++;
        set_sprite_tile(oam, SPR1_POP_SPARK);
        set_sprite_prop(oam, (uint8_t)(OAM_BANK1 | OPAL_KORNDY_BODY));
        move_sprite(oam, (uint8_t)(sx + 20 + sp_off), (uint8_t)(sy + 10 - sp_off));
        oam++;
    }
    return oam;
}

static uint8_t draw_depot_props_b7(uint8_t oam, const SceneRenderState *s,
                                   int16_t cam_x, int16_t cam_y) {
    if (s->map_id == MAP_BRAMBLOS_YARD) {
        if (depot_state.crate_state == PROP_GROUND) {
            oam = draw_16x16_b1(oam, SPR1_DEPOT_CRATE, OPAL_HEDGEHOG,
                                depot_state.crate_x - cam_x,
                                (depot_state.crate_y - depot_state.crate_z) - cam_y);
        } else if (depot_state.crate_state == PROP_CARRIED && s->lead_char == CHAR_PORKY) {
            oam = draw_16x16_b1(oam, SPR1_DEPOT_CRATE, OPAL_HEDGEHOG,
                                (s->lead_x + 4) - cam_x,
                                (s->lead_y - 14 + (s->lead_frame ? 1 : 0)) - cam_y);
        }
        if (depot_state.drum_state == PROP_GROUND || depot_state.drum_state == PROP_TOSSED) {
            oam = draw_16x16_b1(oam, SPR1_DEPOT_DRUM, OPAL_KORNDY_SHOES,
                                depot_state.drum_x - cam_x,
                                (depot_state.drum_y - depot_state.drum_z) - cam_y);
        } else if (depot_state.drum_state == PROP_CARRIED && s->lead_char == CHAR_PORKY) {
            oam = draw_16x16_b1(oam, SPR1_DEPOT_DRUM, OPAL_KORNDY_SHOES,
                                (s->lead_x + 4) - cam_x,
                                (s->lead_y - 14 + (s->lead_frame ? 1 : 0)) - cam_y);
        }
        if (depot_state.nuke_active) {
            oam = draw_16x24_b1(oam, SPR1_DEPOT_MUSHROOM, OPAL_EXTRA,
                                depot_state.nuke_x - cam_x,
                                depot_state.nuke_y - cam_y);
        }
    } else if (s->map_id == MAP_BRAMBLOS_DEPOT) {
        oam = draw_16x16_b1(oam, SPR1_DEPOT_DRUM, OPAL_KORNDY_SHOES,
                            depot_state.chute_drum_x - cam_x, 44 - cam_y);
        if (s->npc_ticks & 0x08) {
            oam = draw_ground_prop(oam, (s->npc_ticks & 0x10) ? SPR1_POP_ZAP : SPR1_POP_SPARK,
                                   OPAL_KORNDY_SHOES, 196 - cam_x, 48 - cam_y,
                                   (uint8_t)((s->npc_ticks >> 2) & 1));
        }
        if (depot_state.tv_on_cart) {
            oam = draw_16x16_b1(oam, SPR1_TV_BASE, OPAL_PORKY_SKIN,
                                DEPOT_TV_X - cam_x, DEPOT_TV_Y - cam_y);
        }
        if (depot_state.scooter_vis) {
            oam = draw_16x16_b1(oam, SPR1_DEPOT_SCOOTER, OPAL_KORNDY_SHOES,
                                depot_state.scooter_x - cam_x,
                                depot_state.scooter_y - cam_y);
        }
        if (depot_state.tv_on_scooter) {
            oam = draw_16x16_b1(oam, SPR1_TV_BASE, OPAL_PORKY_SKIN,
                                (depot_state.scooter_x - 10) - cam_x,
                                (depot_state.scooter_y - 4) - cam_y);
        }
    }
    return oam;
}

static uint8_t populate_map_actors_b7(ActorDraw *actors, uint8_t count,
                                      const SceneRenderState *s,
                                      int16_t cam_x, int16_t cam_y) {
    if (s->map_id == MAP_BUNGALOW) {
        actors[count].kind   = ACTOR_HEDGEHOG;
        actors[count].sx     = HEDGEHOG_INT_X - cam_x;
        actors[count].sy     = HEDGEHOG_INT_Y - cam_y;
        actors[count].foot_y = HEDGEHOG_INT_Y + 14;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
        count++;
    } else if (s->map_id == MAP_MARKET) {
        actors[count].kind   = ACTOR_PILLOWHEAD;
        actors[count].sx     = MARKET_PILLOWHEAD_X - cam_x;
        actors[count].sy     = MARKET_PILLOWHEAD_Y - cam_y;
        actors[count].foot_y = MARKET_PILLOWHEAD_Y + 15;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->npc_ticks & 0x40) ? 1 : 0;
        count++;

        if (s->cur_rift_state <= RIFT_OPEN) {
            actors[count].kind   = ACTOR_PASTERICK;
            actors[count].sx     = PASTERICK_X - cam_x;
            actors[count].sy     = PASTERICK_Y - cam_y;
            actors[count].foot_y = PASTERICK_Y + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
            count++;
        }

        if (s->cur_rift_state == RIFT_NONE) {
            actors[count].kind   = ACTOR_TOWNIE1;
            actors[count].sx     = TOWNIE1_X - cam_x;
            actors[count].sy     = TOWNIE1_Y - cam_y;
            actors[count].foot_y = TOWNIE1_Y + 15;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
            count++;

            actors[count].kind   = ACTOR_TOWNIE2;
            actors[count].sx     = TOWNIE2_X - cam_x;
            actors[count].sy     = TOWNIE2_Y - cam_y;
            actors[count].foot_y = TOWNIE2_Y + 15;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (s->npc_ticks & 0x40) ? 1 : 0;
            count++;

            actors[count].kind   = ACTOR_TOWNIE3;
            actors[count].sx     = TOWNIE3_X - cam_x;
            actors[count].sy     = TOWNIE3_Y - cam_y;
            actors[count].foot_y = TOWNIE3_Y + 15;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
            count++;
        }
    } else if (s->map_id == MAP_BRIDGE) {
        actors[count].kind   = ACTOR_FLUFFY;
        if (!s->cur_boss_done) {
            actors[count].sx     = 116 - cam_x;
            actors[count].sy     = 84 - cam_y;
            actors[count].foot_y = 84 + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
        } else {
            actors[count].sx     = 132 - cam_x;
            actors[count].sy     = 92 - cam_y;
            actors[count].foot_y = 92 + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = 2;
        }
        count++;
    } else if (s->map_id == MAP_BRAMBLOS_CAMP) {
        actors[count].kind   = ACTOR_PILLOWHEAD;
        actors[count].sx     = CAMP_PILLOWHEAD_X - cam_x;
        actors[count].sy     = CAMP_PILLOWHEAD_Y - cam_y;
        actors[count].foot_y = CAMP_PILLOWHEAD_Y + 15;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->npc_ticks & 0x40) ? 1 : 0;
        count++;

        actors[count].kind   = ACTOR_ALEXANDER;
        actors[count].sx     = CAMP_ALEXANDER_X - cam_x;
        actors[count].sy     = CAMP_ALEXANDER_Y - cam_y;
        actors[count].foot_y = CAMP_ALEXANDER_Y + 23;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
        count++;

        actors[count].kind   = ACTOR_BRAD;
        actors[count].sx     = CAMP_BRAD_X - cam_x;
        actors[count].sy     = CAMP_BRAD_Y - cam_y;
        actors[count].foot_y = CAMP_BRAD_Y + 23;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->npc_ticks & 0x40) ? 1 : 0;
        count++;

        actors[count].kind   = ACTOR_HEDGEHOG;
        actors[count].sx     = CAMP_HH1_X - cam_x;
        actors[count].sy     = CAMP_HH1_Y - cam_y;
        actors[count].foot_y = CAMP_HH1_Y + 14;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
        count++;

        actors[count].kind   = ACTOR_HEDGEHOG;
        actors[count].sx     = CAMP_HH2_X - cam_x;
        actors[count].sy     = CAMP_HH2_Y - cam_y;
        actors[count].foot_y = CAMP_HH2_Y + 14;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->npc_ticks & 0x10) ? 1 : 0;
        count++;
    } else if (s->map_id == MAP_BRAMBLOS_RAVINE) {
        actors[count].kind   = ACTOR_HEDGEHOG;
        actors[count].sx     = s->ravine_hh_x - cam_x;
        actors[count].sy     = (s->ravine_hh_y - s->ravine_hh_z) - cam_y;
        actors[count].foot_y = s->ravine_hh_y + 14;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->ravine_hh_z > 0 || (s->npc_ticks & 0x20)) ? 1 : 0;
        count++;
    } else if (s->map_id == MAP_BRAMBLOS_YARD) {
        actors[count].kind   = ACTOR_HEDGEHOG;
        actors[count].sx     = depot_state.hh_x - cam_x;
        actors[count].sy     = (depot_state.hh_y - depot_state.hh_z) - cam_y;
        actors[count].foot_y = depot_state.hh_y + 14;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (depot_state.hh_z > 0 || (s->npc_ticks & 0x20)) ? 1 : 0;
        count++;
    } else if (s->map_id == MAP_BRAMBLOS_DEPOT) {
        if (depot_state.pasterick_vis) {
            actors[count].kind   = ACTOR_PASTERICK;
            actors[count].sx     = depot_state.pasterick_x - cam_x;
            actors[count].sy     = depot_state.pasterick_y - cam_y;
            actors[count].foot_y = depot_state.pasterick_y + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
            count++;
        }
        if (depot_state.boss_duo_out) {
            actors[count].kind   = ACTOR_ALEXANDER;
            actors[count].sx     = DEPOT_ALEX_X - cam_x;
            actors[count].sy     = DEPOT_ALEX_Y - cam_y;
            actors[count].foot_y = DEPOT_ALEX_Y + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
            count++;

            actors[count].kind   = ACTOR_BRAD;
            actors[count].sx     = DEPOT_BRAD_X - cam_x;
            actors[count].sy     = DEPOT_BRAD_Y - cam_y;
            actors[count].foot_y = DEPOT_BRAD_Y + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (s->npc_ticks & 0x40) ? 1 : 0;
            count++;
        }
    } else {
        actors[count].kind   = ACTOR_PILLOWHEAD;
        actors[count].sx     = PILLOWHEAD_X - cam_x;
        actors[count].sy     = PILLOWHEAD_Y - cam_y;
        actors[count].foot_y = PILLOWHEAD_Y + 15;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->npc_ticks & 0x40) ? 1 : 0;
        count++;

        actors[count].kind   = ACTOR_HEDGEHOG;
        actors[count].sx     = HEDGEHOG_X - cam_x;
        actors[count].sy     = HEDGEHOG_Y - cam_y;
        actors[count].foot_y = HEDGEHOG_Y + 14;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (s->npc_ticks & 0x20) ? 1 : 0;
        count++;

        if (s->megaphone_heard) {
            int16_t fx = s->fluffy_cleared ? FLUFFY_ASIDE_X : FLUFFY_GUARD_X;
            int16_t fy = s->fluffy_cleared ? FLUFFY_ASIDE_Y : FLUFFY_GUARD_Y;
            actors[count].kind   = ACTOR_FLUFFY;
            actors[count].sx     = fx - cam_x;
            actors[count].sy     = fy - cam_y;
            actors[count].foot_y = fy + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (s->npc_ticks & 0x40) ? 1 : 0;
            count++;
        }
    }
    return count;
}

void render_scene_banked(SceneRenderState *s) BANKED {
    int16_t cam_x, cam_y;
    uint8_t count = 0, i, oam;
    ActorDraw actors[8];

    if (s->map_id == MAP_BUNGALOW) {
        cam_x = 0;
        cam_y = (int16_t)s->bungalow_cam_y;
    } else {
        cam_x = s->lead_x - 72;
        cam_y = s->lead_y - 64;
        if (cam_x < 0) cam_x = 0;
        if (cam_x > 96) cam_x = 96;
        if (cam_y < 0) cam_y = 0;
        if (cam_y > 112) cam_y = 112;
    }

    actors[count].kind   = (s->lead_char == CHAR_KORNDY) ? ACTOR_KORNDY : ACTOR_PORKY;
    actors[count].sx     = s->lead_x - cam_x;
    actors[count].sy     = (s->lead_y - s->lead_z) - cam_y;
    actors[count].foot_y = s->lead_y + 15;
    actors[count].dir    = s->lead_dir;
    actors[count].frame  = s->lead_frame;
    count++;

    if (s->porky_joined) {
        actors[count].kind   = (s->lead_char == CHAR_KORNDY) ? ACTOR_PORKY : ACTOR_KORNDY;
        actors[count].sx     = s->fol_x - cam_x;
        actors[count].sy     = (s->fol_y - ((s->map_id == MAP_BRAMBLOS_YARD) ? depot_state.fol_z : 0)) - cam_y;
        actors[count].foot_y = s->fol_y + 15;
        actors[count].dir    = s->fol_dir;
        actors[count].frame  = s->moved ? s->fol_frame : 0;
        count++;
    }

    count = populate_map_actors_b7(actors, count, s, cam_x, cam_y);

    sort_actors_by_foot_y_desc(actors, count);

    /* Build shadow OAM BEFORE vsync() so VBlank OAM DMA and move_bkg() lock to the same frame */
    oam = 0;
    /* High-priority Popping trigger props & blast FX (drawn in front of characters) */
    oam = draw_pop_fx_sprite(oam, s->pop_fx_tile, s->pop_fx_pal,
                             s->pop_fx_x - cam_x, s->pop_fx_y - cam_y);
    oam = draw_pop_fx_sprite(oam, s->pop_fx2_tile, s->pop_fx2_pal,
                             s->pop_fx2_x - cam_x, s->pop_fx2_y - cam_y);
    if (s->couch_snuggle) {
        oam = draw_ground_prop(oam, SPR1_SNUGGLE_ARM, OPAL_PORKY_SKIN,
                               (s->lead_x - cam_x) - 1, (s->lead_y - cam_y) - 15,
                               (uint8_t)((s->npc_ticks >> 3) & 1));
    }
    if (s->carrying_booth == 1) {
        oam = draw_carried_booth(oam, (s->lead_x - cam_x) - 4,
                                 (s->lead_y - cam_y) - 14 + (s->lead_frame ? 1 : 0));
    }
    for (i = 0; i < count; i++) {
        if (actors[i].sx < -24 || actors[i].sx >= 168 ||
            actors[i].sy < -24 || actors[i].sy >= 152) {
            continue;
        }
        switch (actors[i].kind) {
            case ACTOR_KORNDY: {
                uint8_t k_start = oam;
                uint8_t disg = (s->pop_cooldown > 0) ? DISGUISE_POPPED : s->active_disguise;
                oam = draw_korndy(oam, actors[i].sx, actors[i].sy,
                                  actors[i].dir, actors[i].frame, disg);
                oam = draw_korndy_pop_fx(oam, k_start, actors[i].sx, actors[i].sy, s);
                break;
            }
            case ACTOR_PORKY:
                oam = draw_porky(oam, actors[i].sx, actors[i].sy,
                                 actors[i].dir, actors[i].frame);
                break;
            case ACTOR_PILLOWHEAD:
                oam = draw_16x16_npc(oam,
                    (uint8_t)(SPR_PILLOWHEAD_BASE + actors[i].frame * 4),
                    OPAL_PILLOWHEAD, actors[i].sx, actors[i].sy);
                break;
            case ACTOR_HEDGEHOG:
            case ACTOR_TOWNIE1:
            case ACTOR_TOWNIE2:
            case ACTOR_TOWNIE3:
                oam = draw_16x16_npc(oam,
                    (uint8_t)(SPR_HEDGEHOG_BASE + actors[i].frame * 4),
                    OPAL_HEDGEHOG, actors[i].sx, actors[i].sy);
                break;
            case ACTOR_FLUFFY:
                oam = draw_fluffy(oam, actors[i].sx, actors[i].sy, actors[i].frame);
                break;
            case ACTOR_PASTERICK:
                oam = draw_pasterick(oam, actors[i].sx, actors[i].sy, actors[i].frame);
                break;
            case ACTOR_ALEXANDER:
                oam = draw_camp_human_b7(oam, SPR1_ALEXANDER_BASE, OPAL_PILLOWHEAD,
                                         actors[i].sx, actors[i].sy, actors[i].frame);
                break;
            case ACTOR_BRAD:
                oam = draw_camp_human_b7(oam, SPR1_BRAD_BASE, OPAL_PORKY_PANTS,
                                         actors[i].sx, actors[i].sy, actors[i].frame);
                break;
        }
    }

    if (s->map_id == MAP_BURROWEN && s->disguises_unlocked) {
        uint8_t bob = (s->npc_ticks & 0x20) ? 1 : 0;
        if (s->active_disguise != DISGUISE_TAXI) {
            oam = draw_ground_prop(oam, SPR1_DISG_TAXI, OPAL_KORNDY_BODY,
                                   PROP_TAXI_X - cam_x, PROP_TAXI_Y - cam_y, bob);
        }
        if (s->active_disguise != DISGUISE_DUCK) {
            oam = draw_ground_prop(oam, SPR1_DISG_DUCK_F, OPAL_EXTRA,
                                   PROP_DUCK_X - cam_x, PROP_DUCK_Y - cam_y, (uint8_t)(1 - bob));
        }
        if (s->active_disguise != DISGUISE_PENCIL) {
            oam = draw_ground_prop(oam, SPR1_DISG_PENCIL, OPAL_PORKY_SKIN,
                                   PROP_PENCIL_X - cam_x, PROP_PENCIL_Y - cam_y, bob);
        }
        if (s->active_disguise != DISGUISE_BANANA) {
            oam = draw_ground_prop(oam, SPR1_DISG_BANANA, OPAL_KORNDY_BODY,
                                   PROP_BANANA_X - cam_x, PROP_BANANA_Y - cam_y, (uint8_t)(1 - bob));
        }
    }

    if (s->map_id == MAP_MARKET && s->cur_rift_state == RIFT_CLEARED && s->carrying_booth == 0) {
        oam = draw_carried_booth(oam, s->booth_x - cam_x, s->booth_y - cam_y);
    }

    if (s->map_id >= MAP_BRAMBLOS_YARD) {
        oam = draw_depot_props_b7(oam, s, cam_x, cam_y);
    }

    hide_sprites_from(oam);

    vsync();
    move_bkg((uint8_t)(cam_x + s->shake_x), (uint8_t)(cam_y + s->shake_y));

    s->out_cam_x = cam_x;
    s->out_cam_y = cam_y;
}
