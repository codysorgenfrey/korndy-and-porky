#pragma bank 9

#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include "depot.h"
#include "map_burrowen.h"
#include "tiles.h"
#include "scene_render.h"
#include "dialogue.h"
#include "scripts.h"
#include "sound.h"
#include "conv_view.h"

#define DIR_DOWN  0
#define DIR_UP    1
#define DIR_LEFT  2
#define DIR_RIGHT 3

DepotState depot_state;

static const palette_color_t white_flash_pal[8 * 4] = {
    RGB(31,31,31), RGB(31,31,31), RGB(31,31,31), RGB(31,31,31),
    RGB(31,31,31), RGB(31,31,31), RGB(31,31,31), RGB(31,31,31),
    RGB(31,31,31), RGB(31,31,31), RGB(31,31,31), RGB(31,31,31),
    RGB(31,31,31), RGB(31,31,31), RGB(31,31,31), RGB(31,31,31),
    RGB(31,31,31), RGB(31,31,31), RGB(31,31,31), RGB(31,31,31),
    RGB(31,31,31), RGB(31,31,31), RGB(31,31,31), RGB(31,31,31),
    RGB(31,31,31), RGB(31,31,31), RGB(31,31,31), RGB(31,31,31),
    RGB(31,31,31), RGB(31,31,31), RGB(31,31,31), RGB(31,31,31),
};

static const int8_t arc_z_b9[24] = {
    0, 4, 8, 12, 16, 20, 24, 27, 29, 31, 32, 32,
    32, 31, 29, 27, 24, 20, 16, 12, 8, 4, 1, 0
};

static void set_t9(uint8_t *buf, uint8_t x, uint8_t y, uint8_t t) {
    if (x < MAP_W && y < MAP_H) {
        buf[(uint16_t)y * MAP_W + x] = t;
    }
}

static void fill_r9(uint8_t *buf, uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t t) {
    uint8_t ix, iy;
    for (iy = y; iy < y + h; iy++) {
        for (ix = x; ix < x + w; ix++) {
            set_t9(buf, ix, iy, t);
        }
    }
}

static void place_pine9(uint8_t *buf, uint8_t x, uint8_t y) {
    set_t9(buf, x,     y,     TILE_PINE_TL);
    set_t9(buf, x + 1, y,     TILE_PINE_TR);
    set_t9(buf, x,     y + 1, TILE_PINE_BL);
    set_t9(buf, x + 1, y + 1, TILE_PINE_BR);
}

static void place_drum9(uint8_t *buf, uint8_t x, uint8_t y) {
    set_t9(buf, x,     y,     TILE_PASTE_DRUM);
    set_t9(buf, x + 1, y,     TILE_PASTE_DRUM_TR);
    set_t9(buf, x,     y + 1, TILE_PASTE_DRUM_BL);
    set_t9(buf, x + 1, y + 1, TILE_PASTE_DRUM_BR);
}

static int16_t last_cam_x_b9 = 0;
static int16_t last_cam_y_b9 = 0;

static void render_depot_frame_b9(uint8_t map_id,
                                  uint8_t lead_char,
                                  int16_t lead_x, int16_t lead_y, uint8_t lead_dir,
                                  int8_t lead_z,
                                  int16_t fol_x, int16_t fol_y, uint8_t fol_dir,
                                  uint8_t active_disguise,
                                  uint8_t walk_frame, uint8_t moved,
                                  uint8_t npc_ticks,
                                  int8_t shake_x, int8_t shake_y,
                                  const PopState *ps,
                                  uint8_t fx_tile, uint8_t fx_pal, int16_t fx_x, int16_t fx_y) {
    SceneRenderState rs;
    rs.map_id             = map_id;
    rs.disguises_unlocked = 1;
    rs.lead_x             = lead_x;
    rs.lead_y             = lead_y;
    rs.lead_dir           = lead_dir;
    rs.lead_char          = lead_char;
    rs.lead_frame         = walk_frame;
    rs.moved              = moved;
    rs.fol_x              = fol_x;
    rs.fol_y              = fol_y;
    rs.fol_dir            = fol_dir;
    rs.fol_frame          = walk_frame;
    rs.npc_ticks          = npc_ticks;
    rs.porky_joined       = 1;
    rs.megaphone_heard    = 1;
    rs.fluffy_cleared     = 1;
    rs.active_disguise    = active_disguise;
    rs.cur_rift_state     = RIFT_CLEARED;
    rs.cur_boss_done      = 1;
    rs.bungalow_cam_y     = 0;
    rs.couch_snuggle      = 0;
    rs.carrying_booth     = 0;
    rs.booth_x            = 0;
    rs.booth_y            = 0;
    rs.ravine_hh_x        = depot_state.hh_x;
    rs.ravine_hh_y        = depot_state.hh_y;
    rs.ravine_hh_z        = depot_state.hh_z;
    rs.lead_z             = lead_z;
    rs.shake_x            = shake_x;
    rs.shake_y            = shake_y;
    rs.pop_cooldown       = ps->cooldown;
    rs.pop_pfft_timer     = ps->pfft_timer;
    rs.pop_ready_sparkle  = ps->ready_sparkle;
    rs.korndy_hot_red     = 0;
    rs.pop_fx_tile        = fx_tile;
    rs.pop_fx_pal         = fx_pal;
    rs.pop_fx_x           = fx_x;
    rs.pop_fx_y           = fx_y;
    rs.pop_fx2_tile       = 0;
    rs.pop_fx2_pal        = 0;
    rs.pop_fx2_x          = 0;
    rs.pop_fx2_y          = 0;
    render_scene_banked(&rs);
    last_cam_x_b9 = rs.out_cam_x;
    last_cam_y_b9 = rs.out_cam_y;
    wait_vbl_done();
}

void depot_init_b9(void) BANKED {
    depot_state.crate_x             = YARD_CRATE_START_X;
    depot_state.crate_y             = YARD_CRATE_START_Y;
    depot_state.crate_z             = 0;
    depot_state.crate_state         = PROP_GROUND;

    depot_state.hh_x                = YARD_HH_START_X;
    depot_state.hh_y                = YARD_HH_START_Y;
    depot_state.hh_z                = 0;
    depot_state.hh_on_switch        = 0;

    depot_state.drum_x              = YARD_DRUM_START_X;
    depot_state.drum_y              = YARD_DRUM_START_Y;
    depot_state.drum_z              = 0;
    depot_state.drum_state          = PROP_GROUND;

    depot_state.west_switch_dn      = 0;
    depot_state.east_switch_dn      = 0;
    depot_state.main_bridge_dropped = 0;
    depot_state.east_return_dropped = 0;

    depot_state.nuke_active         = 0;
    depot_state.nuke_x              = 0;
    depot_state.nuke_y              = 0;

    depot_state.depot_cutscene_done = 0;
    depot_state.tv_on_cart          = 1;
    depot_state.boss_duo_out        = 0;
    depot_state.chute_drum_x        = 136;
    depot_state.chute_tick          = 0;

    depot_state.pasterick_vis       = 0;
    depot_state.scooter_vis         = 0;
    depot_state.tv_on_scooter       = 0;
    depot_state.pasterick_x         = 148;
    depot_state.pasterick_y         = 44;
    depot_state.scooter_x           = 132;
    depot_state.scooter_y           = 44;
    depot_state.fol_z               = 0;
}

/* =========================================================================
 * MAP 6: MAP_BRAMBLOS_YARD (Scene 3 — Two-Wing Ravine Puzzle Yard)
 * ========================================================================= */
static void build_bramblos_yard_b9(uint8_t *buf) {
    uint8_t x, y;

    /* 1. Base PNW evergreen pine floor */
    fill_r9(buf, 0, 0, MAP_W, MAP_H, TILE_PINE_FLOOR);

    /* 2. Dense pine tree perimeter (north depot exit + west entrance trail) */
    for (x = 0; x < MAP_W; x += 2) {
        if (x < 14 || x >= 18) {
            place_pine9(buf, x, 0);
            place_pine9(buf, x, 2);
        }
        place_pine9(buf, x, 28);
        place_pine9(buf, x, 30);
    }
    for (y = 4; y < 28; y += 2) {
        if (y < 18 || y >= 22) {
            place_pine9(buf, 0, y);
            place_pine9(buf, 2, y);
        }
        place_pine9(buf, 28, y);
        place_pine9(buf, 30, y);
    }

    /* 3. West entrance trail + Central staging bank + West & East near wings */
    fill_r9(buf, 0, 18, 5, 4, TILE_MOSS_DIRT);
    set_t9(buf, 4, 17, TILE_ARCH_L);
    set_t9(buf, 4, 22, TILE_ARCH_R);
    fill_r9(buf, 5, 16, 22, 9, TILE_MOSS_DIRT);
    /* Decorative ferns & stumps on near bank */
    set_t9(buf, 4,  23, TILE_FERN);
    set_t9(buf, 27, 23, TILE_FERN);
    set_t9(buf, 4,  16, TILE_STUMP);
    set_t9(buf, 27, 18, TILE_STUMP);
    set_t9(buf, 12, 22, TILE_SIGN);
    set_t9(buf, 13, 16, TILE_RAVINE_POST);
    set_t9(buf, 18, 16, TILE_RAVINE_POST);

    /* 4. Deep 2-logical-tile (4-row) Ravine spanning edge-to-edge (x=0..31, y=12..15) */
    fill_r9(buf, 0, 12, MAP_W, 1, TILE_RAVINE_TOP);
    fill_r9(buf, 0, 13, MAP_W, 2, TILE_RAVINE_VOID);
    fill_r9(buf, 0, 15, MAP_W, 1, TILE_RAVINE_BOT);

    /* 5. Far Bank (y=5..11) */
    /* West Switch Island (x=5..11, y=6..11) isolated by boulders at x=12..13 */
    fill_r9(buf, 5, 6, 7, 6, TILE_MOSS_DIRT);
    fill_r9(buf, 12, 5, 2, 7, TILE_CAMP_ROCK);
    /* Slick leaking PASTE(TM) puddles around West Weight Switch */
    set_t9(buf, 6, 8,  TILE_PASTE_PUDDLE);
    set_t9(buf, 9, 8,  TILE_PASTE_PUDDLE);
    set_t9(buf, 7, 10, TILE_PASTE_PUDDLE);
    set_t9(buf, 8, 10, TILE_PASTE_PUDDLE);
    set_t9(buf, 6, 9,  TILE_PASTE_PUDDLE);
    set_t9(buf, 9, 9,  TILE_PASTE_PUDDLE);
    /* West Weight Switch at (7..8, 8..9) */
    if (depot_state.west_switch_dn) {
        set_t9(buf, 7, 8, TILE_SWITCH_DN);
        set_t9(buf, 8, 8, TILE_SWITCH_DN_TR);
        set_t9(buf, 7, 9, TILE_SWITCH_DN_BL);
        set_t9(buf, 8, 9, TILE_SWITCH_DN_BR);
    } else {
        set_t9(buf, 7, 8, TILE_SWITCH_PASTE_TL);
        set_t9(buf, 8, 8, TILE_SWITCH_PASTE_TR);
        set_t9(buf, 7, 9, TILE_SWITCH_PASTE_BL);
        set_t9(buf, 8, 9, TILE_SWITCH_PASTE_BR);
    }
    /* Leaking PASTE(TM) drum at back-left of West Island */
    place_drum9(buf, 5, 5);

    /* Center Gate + East Ledge (x=14..26, y=5..11) */
    fill_r9(buf, 14, 5, 13, 7, TILE_MOSS_DIRT);
    /* Exterior facade of the PASTE(TM) Bulk Depot warehouse building (x=10..21, y=0..4) */
    fill_r9(buf, 10, 0, 12, 1, TILE_INT_WALL_TOP);
    fill_r9(buf, 10, 1, 12, 3, TILE_DEPOT_WALL);
    fill_r9(buf, 13, 4, 6,  1, TILE_DEPOT_STRIPE);
    set_t9(buf, 13, 3, TILE_ARCH_L);
    set_t9(buf, 18, 3, TILE_ARCH_R);

    /* East Weight Switch at (23..24, 7..8) */
    if (depot_state.east_switch_dn) {
        set_t9(buf, 23, 7, TILE_SWITCH_DN);
        set_t9(buf, 24, 7, TILE_SWITCH_DN_TR);
        set_t9(buf, 23, 8, TILE_SWITCH_DN_BL);
        set_t9(buf, 24, 8, TILE_SWITCH_DN_BR);
    } else {
        set_t9(buf, 23, 7, TILE_SWITCH_UP);
        set_t9(buf, 24, 7, TILE_SWITCH_UP_TR);
        set_t9(buf, 23, 8, TILE_SWITCH_UP_BL);
        set_t9(buf, 24, 8, TILE_SWITCH_UP_BR);
    }

    /* 6. Bridges & Depot Bay Door state */
    if (depot_state.main_bridge_dropped) {
        fill_r9(buf, 14, 12, 4, 4, TILE_LOG_BRIDGE);
        /* Open warehouse bay doorway leading inside MAP_BRAMBLOS_DEPOT */
        fill_r9(buf, 14, 2, 4, 2, TILE_DEPOT_FLOOR);
    } else {
        /* Closed corrugated steel bay door until BOTH locks are set */
        fill_r9(buf, 14, 2, 4, 2, TILE_DEPOT_WALL);
    }
    if (depot_state.east_return_dropped) {
        fill_r9(buf, 22, 12, 2, 4, TILE_LOG_BRIDGE);
    }
}

/* =========================================================================
 * MAP 7: MAP_BRAMBLOS_DEPOT (Scene 4 — Bramblos Bulk Depot & M6 Boss Arena)
 * ========================================================================= */
static void build_bramblos_depot_b9(uint8_t *buf) {
    uint8_t y;

    /* 1. Indoor warehouse black void surround (classic RPG interior) */
    fill_r9(buf, 0, 0, MAP_W, MAP_H, TILE_BLACK);

    /* 2. Enclosed PASTE(TM) Bulk Depot Warehouse Shell (x=2..29, y=2..28) */
    fill_r9(buf, 2, 2, 28, 27, TILE_INT_WALL_TOP);
    /* Corrugated steel interior walls (2-tile-tall north wall, 1-tile side & south walls) */
    fill_r9(buf, 3, 3, 26, 25, TILE_DEPOT_WALL);

    /* Sterile Corporate Beige Concrete Interior Floor (x=4..27, y=5..26) */
    fill_r9(buf, 4, 5, 24, 22, TILE_DEPOT_FLOOR);

    /* South Entrance Bay Doorway back to MAP_BRAMBLOS_YARD (x=14..17, y=27..28) */
    fill_r9(buf, 14, 27, 4, 2, TILE_DEPOT_FLOOR);
    fill_r9(buf, 14, 27, 4, 1, TILE_DEPOT_STRIPE);
    set_t9(buf, 13, 27, TILE_ARCH_L);
    set_t9(buf, 18, 27, TILE_ARCH_R);

    /* East Urchmere Waterfront Loading Bay Door (x=28..29, y=14..17) */
    fill_r9(buf, 28, 14, 2, 4, TILE_DEPOT_STRIPE);
    set_t9(buf, 28, 13, TILE_ARCH_L);
    set_t9(buf, 28, 18, TILE_ARCH_R);

    /* Industrial caution stripes across lower depot apron */
    fill_r9(buf, 5, 25, 22, 1, TILE_DEPOT_STRIPE);
    fill_r9(buf, 14, 12, 4, 1, TILE_DEPOT_STRIPE);

    /* 3. Raised Loading Dock / Stacked PASTE(TM) Shipping Pallets (x=5..12, y=6..10)
     *    Too high to walk onto (TILE_DOCK_EDGE drop-off), reachable via Popping!
     *    Ready for Milestone 6's Alexander & Brad Duo Boss Fight! */
    fill_r9(buf, 5, 6, 8, 5, TILE_DOCK_TOP);
    fill_r9(buf, 5, 11, 9, 1, TILE_DOCK_EDGE);
    fill_r9(buf, 13, 6, 1, 5, TILE_DOCK_EDGE);

    /* 4. PASTE(TM) Freight Cart near north gate (x=14..15, y=6) */
    set_t9(buf, 14, 6, TILE_CART_L);
    set_t9(buf, 15, 6, TILE_CART_R);

    /* 5. Sap-Drum Loading Chute (x=17..23, y=6..7) feeding straight into Baseline(TM) Rift */
    set_t9(buf, 17, 6, TILE_CHUTE_L);
    set_t9(buf, 17, 7, TILE_CHUTE_L);
    fill_r9(buf, 18, 6, 5, 2, TILE_CHUTE_M);
    set_t9(buf, 23, 6, TILE_CHUTE_R);
    set_t9(buf, 23, 7, TILE_CHUTE_R);

    /* 6. Humming Gray-Beige Baseline(TM) Rift at back-right of depot (x=24..26, y=5..8) */
    for (y = 5; y <= 8; y++) {
        set_t9(buf, 24, y, TILE_RIFT_L);
        set_t9(buf, 25, y, TILE_RIFT_M);
        set_t9(buf, 26, y, TILE_RIFT_R);
    }

    /* 7. Zone 2 Report Clipboard Manifest (inspectable!) at (15, 13) */
    set_t9(buf, 15, 13, TILE_CLIPBOARD);

    /* 8. Side stacked PASTE(TM) sap drums framing the Milestone 6 boss floor */
    place_drum9(buf, 4,  18);
    place_drum9(buf, 4,  21);
    place_drum9(buf, 26, 18);
    place_drum9(buf, 26, 21);
    set_t9(buf, 6,  14, TILE_PASTE_PUDDLE);
    set_t9(buf, 24, 15, TILE_PASTE_PUDDLE);
}

void depot_build_map_b9(uint8_t map_id, uint8_t *buf) BANKED {
    if (map_id == MAP_BRAMBLOS_YARD) {
        build_bramblos_yard_b9(buf);
    } else if (map_id == MAP_BRAMBLOS_DEPOT) {
        build_bramblos_depot_b9(buf);
    }
}

uint8_t depot_is_solid_px_b9(uint8_t map_id, int16_t px, int16_t py) BANKED {
    if (map_id == MAP_BRAMBLOS_YARD) {
        if (depot_state.crate_state == PROP_GROUND) {
            if (px >= depot_state.crate_x + 1 && px <= depot_state.crate_x + 14 &&
                py >= depot_state.crate_y + 2 && py <= depot_state.crate_y + 14) {
                return 1;
            }
        }
        if (!depot_state.hh_on_switch) {
            if (px >= depot_state.hh_x + 2 && px <= depot_state.hh_x + 13 &&
                py >= depot_state.hh_y + 4 && py <= depot_state.hh_y + 14) {
                return 1;
            }
        }
        if (depot_state.drum_state == PROP_GROUND || depot_state.drum_state == PROP_TOSSED) {
            if (px >= depot_state.drum_x + 1 && px <= depot_state.drum_x + 14 &&
                py >= depot_state.drum_y + 2 && py <= depot_state.drum_y + 14) {
                return 1;
            }
        }
    } else if (map_id == MAP_BRAMBLOS_DEPOT) {
        if (depot_state.boss_duo_out) {
            if (px >= DEPOT_ALEX_X + 2 && px <= DEPOT_ALEX_X + 13 &&
                py >= DEPOT_ALEX_Y + 8 && py <= DEPOT_ALEX_Y + 23) {
                return 1;
            }
            if (px >= DEPOT_BRAD_X + 2 && px <= DEPOT_BRAD_X + 13 &&
                py >= DEPOT_BRAD_Y + 8 && py <= DEPOT_BRAD_Y + 23) {
                return 1;
            }
            /* Block north Urchmere gate until Milestone 6 boss is defeated */
            if (py < 36 && px >= 104 && px <= 144) return 1;
        }
    }
    return 0;
}

uint8_t depot_check_interact_b9(const uint8_t *buf, uint8_t map_id,
                                int16_t px, int16_t py) BANKED {
    uint8_t tx, ty, t;
    if (px < 0 || py < 0 || px >= (MAP_W * 8) || py >= (MAP_H * 8)) return INTERACT_NONE;
    tx = (uint8_t)(px >> 3);
    ty = (uint8_t)(py >> 3);
    t  = buf[(uint16_t)ty * MAP_W + tx];

    if (map_id == MAP_BRAMBLOS_YARD) {
        if (depot_state.crate_state == PROP_GROUND &&
            px >= depot_state.crate_x - 4 && px <= depot_state.crate_x + 19 &&
            py >= depot_state.crate_y - 4 && py <= depot_state.crate_y + 19) {
            return INTERACT_YARD_CRATE;
        }
        if ((depot_state.drum_state == PROP_GROUND || depot_state.drum_state == PROP_TOSSED) &&
            px >= depot_state.drum_x - 4 && px <= depot_state.drum_x + 19 &&
            py >= depot_state.drum_y - 4 && py <= depot_state.drum_y + 19) {
            return INTERACT_YARD_DRUM;
        }
        if (px >= depot_state.hh_x - 4 && px <= depot_state.hh_x + 19 &&
            py >= depot_state.hh_y - 4 && py <= depot_state.hh_y + 19) {
            return INTERACT_YARD_HH;
        }
        if (t == TILE_SIGN) return INTERACT_YARD_SIGN;
        if (t >= TILE_SWITCH_PASTE_TL && t <= TILE_SWITCH_PASTE_BR) return INTERACT_YARD_WSWITCH;
        if (t == TILE_SWITCH_UP || (t >= TILE_SWITCH_UP_TR && t <= TILE_SWITCH_UP_BR)) return INTERACT_YARD_ESWITCH;
    } else if (map_id == MAP_BRAMBLOS_DEPOT) {
        if (depot_state.boss_duo_out) {
            if (px >= DEPOT_ALEX_X - 4 && px <= DEPOT_ALEX_X + 19 &&
                py >= DEPOT_ALEX_Y - 2 && py <= DEPOT_ALEX_Y + 26) {
                return INTERACT_DEPOT_ALEX;
            }
            if (px >= DEPOT_BRAD_X - 4 && px <= DEPOT_BRAD_X + 19 &&
                py >= DEPOT_BRAD_Y - 2 && py <= DEPOT_BRAD_Y + 26) {
                return INTERACT_DEPOT_BRAD;
            }
        }
        if (t == TILE_CLIPBOARD) return INTERACT_DEPOT_CLIP;
        if (t == TILE_RIFT_L || t == TILE_RIFT_M || t == TILE_RIFT_R) return INTERACT_DEPOT_RIFT;
        if (t >= TILE_CHUTE_L && t <= TILE_CHUTE_R) return INTERACT_DEPOT_CHUTE;
        if (t == TILE_CART_L || t == TILE_CART_R) return INTERACT_DEPOT_TV;
    }
    return INTERACT_NONE;
}

/* Live-update helpers for bridges & switches */
static void depress_west_switch_b9(void) {
    depot_state.west_switch_dn = 1;
    map_set_tile_live(7, 8, TILE_SWITCH_DN,    PAL_WOOD);
    map_set_tile_live(8, 8, TILE_SWITCH_DN_TR, PAL_WOOD);
    map_set_tile_live(7, 9, TILE_SWITCH_DN_BL, PAL_WOOD);
    map_set_tile_live(8, 9, TILE_SWITCH_DN_BR, PAL_WOOD);
}

static void depress_east_switch_b9(void) {
    depot_state.east_switch_dn = 1;
    map_set_tile_live(23, 7, TILE_SWITCH_DN,    PAL_WOOD);
    map_set_tile_live(24, 7, TILE_SWITCH_DN_TR, PAL_WOOD);
    map_set_tile_live(23, 8, TILE_SWITCH_DN_BL, PAL_WOOD);
    map_set_tile_live(24, 8, TILE_SWITCH_DN_BR, PAL_WOOD);
}

static void drop_main_depot_bridge_b9(void) {
    uint8_t x, y;
    depot_state.main_bridge_dropped = 1;
    for (y = 12; y <= 15; y++) {
        for (x = 14; x <= 17; x++) {
            map_set_tile_live(x, y, TILE_LOG_BRIDGE, PAL_WOOD);
        }
    }
    /* Open the PASTE(TM) Bulk Depot warehouse bay door at y=2..3 */
    for (y = 2; y <= 3; y++) {
        for (x = 14; x <= 17; x++) {
            map_set_tile_live(x, y, TILE_DEPOT_FLOOR, PAL_UI);
        }
    }
}

static void drop_east_return_plank_b9(void) {
    uint8_t x, y;
    depot_state.east_return_dropped = 1;
    for (y = 12; y <= 15; y++) {
        for (x = 22; x <= 23; x++) {
            map_set_tile_live(x, y, TILE_LOG_BRIDGE, PAL_WOOD);
        }
    }
}

/* Smoothly jog Korndy across bridge to rejoin Mr. Porky */
static void jog_korndy_rejoin_b9(uint8_t *lead_char,
                                 int16_t *lead_x, int16_t *lead_y, uint8_t lead_dir,
                                 int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                                 uint8_t active_disguise,
                                 uint8_t *anim_tick, uint8_t *walk_frame,
                                 PopState *ps,
                                 int16_t bridge_x) {
    uint8_t step;
    /* 1. Jog horizontally to bridge column */
    for (step = 0; step < 96; step++) {
        if (*fol_x < bridge_x)      { (*fol_x) += 2; *fol_dir = DIR_RIGHT; }
        else if (*fol_x > bridge_x) { (*fol_x) -= 2; *fol_dir = DIR_LEFT; }
        else break;
        if (*fol_x >= bridge_x - 1 && *fol_x <= bridge_x + 1) *fol_x = bridge_x;
        (*anim_tick)++;
        if ((*anim_tick & 7U) == 0) *walk_frame ^= 1U;
        render_depot_frame_b9(MAP_BRAMBLOS_YARD, *lead_char, *lead_x, *lead_y, lead_dir, 0,
                              *fol_x, *fol_y, *fol_dir, active_disguise, *walk_frame, 1,
                              *anim_tick, 0, 0, ps, 0, 0, 0, 0);
    }
    /* 2. Jog north across the log bridge onto the far bank */
    *fol_dir = DIR_UP;
    while (*fol_y > 68) {
        (*fol_y) -= 2;
        (*anim_tick)++;
        if ((*anim_tick & 7U) == 0) *walk_frame ^= 1U;
        render_depot_frame_b9(MAP_BRAMBLOS_YARD, *lead_char, *lead_x, *lead_y, lead_dir, 0,
                              *fol_x, *fol_y, *fol_dir, active_disguise, *walk_frame, 1,
                              *anim_tick, 0, 0, ps, 0, 0, 0, 0);
    }
    /* 3. Jog over to stand right next to Mr. Porky */
    for (step = 0; step < 80; step++) {
        int16_t tx = *lead_x - 18;
        if (*fol_x < tx)      { (*fol_x) += 2; *fol_dir = DIR_RIGHT; }
        else if (*fol_x > tx) { (*fol_x) -= 2; *fol_dir = DIR_LEFT; }
        else break;
        if (*fol_x >= tx - 1 && *fol_x <= tx + 1) *fol_x = tx;
        (*anim_tick)++;
        if ((*anim_tick & 7U) == 0) *walk_frame ^= 1U;
        render_depot_frame_b9(MAP_BRAMBLOS_YARD, *lead_char, *lead_x, *lead_y, lead_dir, 0,
                              *fol_x, *fol_y, *fol_dir, active_disguise, *walk_frame, 1,
                              *anim_tick, 0, 0, ps, 0, 0, 0, 0);
    }
    ps->solo_porky = 0;
}

/* =========================================================================
 * OPTIONAL GAG: Atomic Mushroom Cloud when PASTE Crate is chucked into ravine!
 * ========================================================================= */
static void run_atomic_mushroom_gag_b9(int16_t end_x,
                                       uint8_t lead_char,
                                       int16_t lead_x, int16_t lead_y, uint8_t lead_dir,
                                       int16_t fol_x, int16_t fol_y, uint8_t fol_dir,
                                       uint8_t active_disguise,
                                       uint8_t *anim_tick, uint8_t walk_frame,
                                       PopState *ps) {
    uint8_t f;
    /* 1. Beat of dead silence (24 frames) */
    depot_state.crate_state = PROP_NUKED;
    for (f = 0; f < 24; f++) {
        (*anim_tick)++;
        render_depot_frame_b9(MAP_BRAMBLOS_YARD, lead_char, lead_x, lead_y, lead_dir, 0,
                              fol_x, fol_y, fol_dir, active_disguise, walk_frame, 0,
                              *anim_tick, 0, 0, ps, 0, 0, 0, 0);
    }

    /* 2. Blinding white screen flash + boom! */
    sfx_pop();
    set_bkg_palette(0, 8, white_flash_pal);
    set_sprite_palette(0, 8, white_flash_pal);
    for (f = 0; f < 6; f++) {
        wait_vbl_done();
    }
    set_bkg_palette(0, 8, bg_palettes_bramblos);
    set_sprite_palette(0, 8, spr_palettes);

    /* 3. Inexplicable Atomic Mushroom Cloud slowly rising out of the canyon! */
    depot_state.nuke_active = 1;
    depot_state.nuke_x      = end_x;
    depot_state.nuke_y      = 106;
    for (f = 0; f < 68; f++) {
        int8_t sx = (f < 28) ? ((f & 2) ? 2 : -2) : 0;
        int8_t sy = (f < 28) ? ((f & 1) ? 1 : -1) : 0;
        if ((f & 1) == 0 && depot_state.nuke_y > 76) {
            depot_state.nuke_y--;
        }
        if (f == 18 || f == 36) sfx_bump();
        (*anim_tick)++;
        render_depot_frame_b9(MAP_BRAMBLOS_YARD, lead_char, lead_x, lead_y, lead_dir, 0,
                              fol_x, fol_y, fol_dir, active_disguise, walk_frame, 0,
                              *anim_tick, sx, sy, ps, 0, 0, 0, 0);
    }

    dialogue_show_pages(dlg_yard_nuke_gag, 2);
    depot_state.nuke_active = 0;
}

/* =========================================================================
 * A-BUTTON: Mr. Porky Deadlift Lift & Toss (West Crate & East Bulk Drum)
 * ========================================================================= */
uint8_t depot_handle_a_b9(uint8_t map_id,
                          uint8_t *lead_char,
                          int16_t *lead_x, int16_t *lead_y, uint8_t lead_dir,
                          int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                          uint8_t active_disguise,
                          uint8_t *anim_tick, uint8_t *walk_frame,
                          PopState *ps) BANKED {
    int16_t dx = 0, dy = 0, start_x, start_y, end_x, end_y;
    uint8_t f;

    if (map_id != MAP_BRAMBLOS_YARD) return 0;

    /* 1. If Mr. Porky is carrying the West Crate -> TOSS IT! */
    if (*lead_char == 1 && depot_state.crate_state == PROP_CARRIED) {
        if (lead_dir == DIR_UP)         dy = -34;
        else if (lead_dir == DIR_DOWN)  dy = 26;
        else if (lead_dir == DIR_LEFT)  dx = -28;
        else                            dx = 28;

        start_x = *lead_x + 4;
        start_y = *lead_y - 12;
        end_x   = *lead_x + 4 + dx;
        end_y   = *lead_y + 4 + dy;
        if (end_x < 36)  end_x = 36;
        if (end_x > 212) end_x = 212;
        if (end_y < 96 && lead_dir == DIR_UP) end_y = 104; /* Straight into ravine! */
        if (end_y > 196) end_y = 196;

        sfx_toss();
        depot_state.crate_state = PROP_GROUND;
        for (f = 0; f < 16; f++) {
            depot_state.crate_x = start_x + ((end_x - start_x) * (int16_t)f) / 15;
            depot_state.crate_y = start_y + ((end_y - start_y) * (int16_t)f) / 15;
            depot_state.crate_z = (int8_t)(14 - (int16_t)f);
            (*anim_tick)++;
            render_depot_frame_b9(MAP_BRAMBLOS_YARD, *lead_char, *lead_x, *lead_y, lead_dir, 0,
                                  *fol_x, *fol_y, *fol_dir, active_disguise, *walk_frame, 0,
                                  *anim_tick, 0, 0, ps, 0, 0, 0, 0);
        }
        depot_state.crate_z = 0;

        /* Check if chucked into the ravine (y in 96..127) -> ATOMIC MUSHROOM CLOUD GAG! */
        if (depot_state.crate_y >= 92 && depot_state.crate_y <= 126) {
            run_atomic_mushroom_gag_b9(depot_state.crate_x, *lead_char,
                                       *lead_x, *lead_y, lead_dir,
                                       *fol_x, *fol_y, *fol_dir,
                                       active_disguise, anim_tick, *walk_frame, ps);
        } else {
            sfx_bump();
        }
        return 1;
    }

    /* 2. If Mr. Porky is carrying the East Bulk Drum -> TOSS IT ASIDE! */
    if (*lead_char == 1 && depot_state.drum_state == PROP_CARRIED) {
        if (lead_dir == DIR_UP)         dy = -24;
        else if (lead_dir == DIR_DOWN)  dy = 28;
        else if (lead_dir == DIR_LEFT)  dx = -28;
        else                            dx = 28;

        start_x = *lead_x + 4;
        start_y = *lead_y - 12;
        end_x   = *lead_x + 4 + dx;
        end_y   = *lead_y + 4 + dy;
        if (end_x < 120) end_x = 120;
        if (end_x > 206) end_x = 206;
        if (end_y < 44)  end_y = 44;
        if (end_y > 112) end_y = 104;

        sfx_toss();
        depot_state.drum_state = PROP_TOSSED;
        for (f = 0; f < 16; f++) {
            depot_state.drum_x = start_x + ((end_x - start_x) * (int16_t)f) / 15;
            depot_state.drum_y = start_y + ((end_y - start_y) * (int16_t)f) / 15;
            depot_state.drum_z = (int8_t)(14 - (int16_t)f);
            (*anim_tick)++;
            render_depot_frame_b9(MAP_BRAMBLOS_YARD, *lead_char, *lead_x, *lead_y, lead_dir, 0,
                                  *fol_x, *fol_y, *fol_dir, active_disguise, *walk_frame, 0,
                                  *anim_tick, 0, 0, ps, 0, 0, 0, 0);
        }
        depot_state.drum_z = 0;
        if (depot_state.drum_y >= 94) {
            /* Dropped down into ravine */
            depot_state.drum_state = PROP_NUKED;
            sfx_bump();
        } else {
            sfx_bump();
        }
        return 1;
    }

    /* 3. Check if facing West Crate or East Drum to LIFT it! */
    {
        int16_t cx = *lead_x + ((*lead_char == 1) ? 12 : 8);
        int16_t cy = *lead_y + 18;
        if (lead_dir == DIR_UP)         cy -= 14;
        else if (lead_dir == DIR_DOWN)  cy += 14;
        else if (lead_dir == DIR_LEFT)  cx -= 14;
        else                            cx += 14;

        if (depot_state.crate_state == PROP_GROUND &&
            cx >= depot_state.crate_x - 6 && cx <= depot_state.crate_x + 22 &&
            cy >= depot_state.crate_y - 6 && cy <= depot_state.crate_y + 22) {
            if (*lead_char == 0) {
                dialogue_show_pages(dlg_yard_heavy_korndy, 2);
            } else {
                sfx_bump();
                depot_state.crate_state = PROP_CARRIED;
            }
            return 1;
        }
        if ((depot_state.drum_state == PROP_GROUND || depot_state.drum_state == PROP_TOSSED) &&
            cx >= depot_state.drum_x - 6 && cx <= depot_state.drum_x + 22 &&
            cy >= depot_state.drum_y - 6 && cy <= depot_state.drum_y + 22) {
            if (*lead_char == 0) {
                dialogue_show_pages(dlg_yard_heavy_korndy, 2);
            } else {
                sfx_bump();
                depot_state.drum_state = PROP_CARRIED;
            }
            return 1;
        }
    }
    return 0;
}

/* =========================================================================
 * B-BUTTON: Korndy On-Demand Popping in Puzzle Yard & Bulk Depot
 * Returns 1 if handled by a Milestone 5 puzzle/dock target, 0 to fall back
 * to standard pop_trigger_b_b8() on open ground.
 * ========================================================================= */
uint8_t depot_handle_b_pop_b9(uint8_t map_id,
                              uint8_t *lead_char,
                              int16_t *lead_x, int16_t *lead_y, uint8_t lead_dir,
                              int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                              uint8_t active_disguise,
                              uint8_t *anim_tick, uint8_t *walk_frame,
                              PopState *ps) BANKED {
    uint8_t f;

    if (!ps->unlocked) return 1;

    /* Solo Mr. Porky or Porky carrying a heavy prop cannot pop! */
    if (ps->solo_porky ||
        depot_state.crate_state == PROP_CARRIED ||
        depot_state.drum_state == PROP_CARRIED) {
        sfx_bump();
        return 1;
    }

    if (ps->cooldown > 0) {
        ps->pfft_timer = 14;
        sfx_pfft();
        return 1;
    }

    /* MAP_BRAMBLOS_DEPOT: Preview Pop-Launch up onto / off Raised Loading Dock! */
    if (map_id == MAP_BRAMBLOS_DEPOT) {
        /* South edge -> hop UP onto raised loading dock */
        if (lead_dir == DIR_UP && *lead_x >= 36 && *lead_x <= 108 && *lead_y >= 78 && *lead_y <= 120) {
            int16_t sy = *lead_y;
            sfx_pop();
            sfx_toss();
            for (f = 0; f < 18; f++) {
                *lead_y = sy + ((58 - sy) * (int16_t)f) / 17;
                (*anim_tick)++;
                render_depot_frame_b9(MAP_BRAMBLOS_DEPOT, *lead_char, *lead_x, *lead_y, DIR_UP,
                                      arc_z_b9[f], *fol_x, *fol_y, *fol_dir,
                                      active_disguise, *walk_frame, 0, *anim_tick, 0, 0, ps,
                                      0, 0, 0, 0);
            }
            *fol_x = *lead_x - 16;
            *fol_y = *lead_y;
            if (*fol_x < 42) *fol_x = 42;
            ps->cooldown = POP_COOLDOWN_FRAMES;
            return 1;
        }
        /* South edge -> hop DOWN off raised loading dock */
        if (lead_dir == DIR_DOWN && *lead_x >= 36 && *lead_x <= 108 && *lead_y >= 44 && *lead_y <= 84) {
            int16_t sy = *lead_y;
            sfx_toss();
            for (f = 0; f < 16; f++) {
                *lead_y = sy + ((100 - sy) * (int16_t)f) / 15;
                (*anim_tick)++;
                render_depot_frame_b9(MAP_BRAMBLOS_DEPOT, *lead_char, *lead_x, *lead_y, DIR_DOWN,
                                      arc_z_b9[f], *fol_x, *fol_y, *fol_dir,
                                      active_disguise, *walk_frame, 0, *anim_tick, 0, 0, ps,
                                      0, 0, 0, 0);
            }
            *fol_x = *lead_x - 16;
            *fol_y = *lead_y;
            ps->cooldown = POP_COOLDOWN_FRAMES;
            return 1;
        }
        /* East edge -> hop UP onto raised loading dock */
        if (lead_dir == DIR_LEFT && *lead_x >= 104 && *lead_x <= 136 && *lead_y >= 44 && *lead_y <= 88) {
            int16_t sx = *lead_x;
            sfx_pop();
            sfx_toss();
            for (f = 0; f < 16; f++) {
                *lead_x = sx + ((84 - sx) * (int16_t)f) / 15;
                (*anim_tick)++;
                render_depot_frame_b9(MAP_BRAMBLOS_DEPOT, *lead_char, *lead_x, *lead_y, DIR_LEFT,
                                      arc_z_b9[f], *fol_x, *fol_y, *fol_dir,
                                      active_disguise, *walk_frame, 0, *anim_tick, 0, 0, ps,
                                      0, 0, 0, 0);
            }
            *fol_x = *lead_x - 16;
            *fol_y = *lead_y;
            if (*fol_x < 42) *fol_x = 42;
            ps->cooldown = POP_COOLDOWN_FRAMES;
            return 1;
        }
        /* East edge -> hop OFF raised loading dock */
        if (lead_dir == DIR_RIGHT && *lead_x >= 40 && *lead_x <= 104 && *lead_y >= 44 && *lead_y <= 88) {
            int16_t sx = *lead_x;
            sfx_toss();
            for (f = 0; f < 16; f++) {
                *lead_x = sx + ((116 - sx) * (int16_t)f) / 15;
                (*anim_tick)++;
                render_depot_frame_b9(MAP_BRAMBLOS_DEPOT, *lead_char, *lead_x, *lead_y, DIR_RIGHT,
                                      arc_z_b9[f], *fol_x, *fol_y, *fol_dir,
                                      active_disguise, *walk_frame, 0, *anim_tick, 0, 0, ps,
                                      0, 0, 0, 0);
            }
            *fol_x = *lead_x + 16;
            *fol_y = *lead_y;
            ps->cooldown = POP_COOLDOWN_FRAMES;
            return 1;
        }
        return 0;
    }

    /* MAP_BRAMBLOS_YARD: Scene 3 Two-Wing Ravine Puzzle Popping! */
    if (map_id == MAP_BRAMBLOS_YARD) {
        int16_t kx = (*lead_char == 0) ? *lead_x : *fol_x;
        int16_t ky = (*lead_char == 0) ? *lead_y : *fol_y;

        /* 1. WEST WING: Hedgehog Pop-Shot across West Ravine onto slick West Switch! */
        if (!depot_state.hh_on_switch && lead_dir == DIR_UP &&
            ((*lead_x >= depot_state.hh_x - 20 && *lead_x <= depot_state.hh_x + 22 &&
              *lead_y >= depot_state.hh_y - 12 && *lead_y <= depot_state.hh_y + 34) ||
             (kx >= depot_state.hh_x - 20 && kx <= depot_state.hh_x + 22 &&
              ky >= depot_state.hh_y - 12 && ky <= depot_state.hh_y + 34))) {

            /* Is the heavy PASTE(TM) crate still blocking the hedgehog from the ravine edge? */
            if (depot_state.crate_state == PROP_GROUND &&
                depot_state.crate_x >= depot_state.hh_x - 16 &&
                depot_state.crate_x <= depot_state.hh_x + 16 &&
                depot_state.crate_y < depot_state.hh_y &&
                depot_state.crate_y >= 118) {
                sfx_pop();
                sfx_bump();
                ps->cooldown = POP_COOLDOWN_FRAMES;
                dialogue_show_pages(dlg_yard_crate_blocking, 1);
                return 1;
            }

            /* Clear shot! Launch the PASTE(TM)-immune hedgehog onto the slick West Switch! */
            sfx_pop();
            sfx_toss();
            {
                int16_t sx = depot_state.hh_x;
                int16_t sy = depot_state.hh_y;
                for (f = 0; f < 24; f++) {
                    depot_state.hh_x = sx + ((YARD_WSWITCH_X - sx) * (int16_t)f) / 23;
                    depot_state.hh_y = sy + ((YARD_WSWITCH_Y - sy) * (int16_t)f) / 23;
                    depot_state.hh_z = arc_z_b9[f];
                    (*anim_tick)++;
                    render_depot_frame_b9(MAP_BRAMBLOS_YARD, *lead_char, *lead_x, *lead_y, lead_dir, 0,
                                          *fol_x, *fol_y, *fol_dir, active_disguise, *walk_frame, 0,
                                          *anim_tick, (f < 5) ? 2 : 0, 0, ps,
                                          (f < 8) ? SPR1_POP_BLAST : 0, OPAL_EXTRA, kx, ky - 4);
                }
                depot_state.hh_x         = YARD_WSWITCH_X;
                depot_state.hh_y         = YARD_WSWITCH_Y;
                depot_state.hh_z         = 0;
                depot_state.hh_on_switch = 1;
            }
            sfx_switch();
            depress_west_switch_b9();
            ps->cooldown = POP_COOLDOWN_FRAMES;
            dialogue_show_pages(dlg_yard_hh_landed, 2);

            /* If East Switch was ALREADY pressed earlier, drop the Main Depot Log Bridge now! */
            if (depot_state.east_switch_dn && !depot_state.main_bridge_dropped) {
                sfx_switch();
                drop_main_depot_bridge_b9();
                dialogue_show_pages(dlg_yard_both_locks, 1);
            }
            return 1;
        }

        /* 2. WEST WING GAG: Pop-Launching Mr. Porky onto the slick PASTE(TM) West Switch!
         *    He lands, skids on the slick PASTE puddle, and immediately slips right back across! */
        if (lead_dir == DIR_UP && *lead_x >= 36 && *lead_x <= 104 &&
            *lead_y >= 110 && *lead_y <= 164) {
            int16_t porky_sx = (*lead_char == 1) ? *lead_x : *fol_x;
            int16_t porky_sy = (*lead_char == 1) ? *lead_y : *fol_y;
            int16_t tx = YARD_WSWITCH_X - 4;
            int16_t ty = YARD_WSWITCH_Y - 4;

            sfx_pop();
            sfx_toss();
            /* Fly north onto the slick PASTE(TM) West Switch */
            for (f = 0; f < 24; f++) {
                int16_t nx = porky_sx + ((tx - porky_sx) * (int16_t)f) / 23;
                int16_t ny = porky_sy + ((ty - porky_sy) * (int16_t)f) / 23;
                if (*lead_char == 1) { *lead_x = nx; *lead_y = ny; }
                else                 { *fol_x  = nx; *fol_y  = ny; depot_state.fol_z = arc_z_b9[f]; }
                (*anim_tick)++;
                render_depot_frame_b9(MAP_BRAMBLOS_YARD, *lead_char, *lead_x, *lead_y, lead_dir,
                                      (*lead_char == 1) ? arc_z_b9[f] : 0,
                                      *fol_x, *fol_y, *fol_dir, active_disguise, *walk_frame, 0,
                                      *anim_tick, 0, 0, ps, 0, 0, 0, 0);
            }
            depot_state.fol_z = 0;

            /* Comical skid-wobble on the slick PASTE(TM) puddle! */
            sfx_bump();
            for (f = 0; f < 14; f++) {
                int8_t wob = (f & 2) ? 3 : -3;
                if (*lead_char == 1) *lead_x = tx + wob;
                else                 *fol_x  = tx + wob;
                (*anim_tick)++;
                render_depot_frame_b9(MAP_BRAMBLOS_YARD, *lead_char, *lead_x, *lead_y, DIR_DOWN, 0,
                                      *fol_x, *fol_y, DIR_DOWN, active_disguise, *walk_frame, 1,
                                      *anim_tick, 0, 0, ps, 0, 0, 0, 0);
            }

            /* Immediately slip right back across the ravine onto the near bank! */
            sfx_toss();
            for (f = 0; f < 18; f++) {
                int16_t nx = tx + ((porky_sx - tx) * (int16_t)f) / 17;
                int16_t ny = ty + ((porky_sy - ty) * (int16_t)f) / 17;
                if (*lead_char == 1) { *lead_x = nx; *lead_y = ny; }
                else                 { *fol_x  = nx; *fol_y  = ny; depot_state.fol_z = arc_z_b9[f] / 2; }
                (*anim_tick)++;
                render_depot_frame_b9(MAP_BRAMBLOS_YARD, *lead_char, *lead_x, *lead_y, DIR_DOWN,
                                      (*lead_char == 1) ? (arc_z_b9[f] / 2) : 0,
                                      *fol_x, *fol_y, DIR_DOWN, active_disguise, *walk_frame, 1,
                                      *anim_tick, 0, 0, ps, 0, 0, 0, 0);
            }
            depot_state.fol_z = 0;
            sfx_bump();
            ps->cooldown = POP_COOLDOWN_FRAMES;
            dialogue_show_pages(dlg_yard_porky_slip, 2);
            return 1;
        }

        /* 3. EAST / CENTER WING: Pop-Launch Mr. Porky across Ravine onto East Ledge! */
        if (lead_dir == DIR_UP && *lead_x >= 105 && *lead_x <= 216 &&
            *lead_y >= 110 && *lead_y <= 168) {
            int16_t porky_sx = (*lead_char == 1) ? *lead_x : *fol_x;
            int16_t porky_sy = (*lead_char == 1) ? *lead_y : *fol_y;
            int16_t korndy_x = (*lead_char == 0) ? *lead_x : *fol_x;
            int16_t korndy_y = (*lead_char == 0) ? *lead_y : *fol_y;
            int16_t tx = (*lead_x < 120) ? 120 : ((*lead_x > 196) ? 196 : *lead_x);
            int16_t ty = 64;

            /* Switch control to Mr. Porky as he launches onto the East Ledge! */
            *lead_char = 1;
            *lead_x    = porky_sx;
            *lead_y    = porky_sy;
            *fol_x     = korndy_x;
            *fol_y     = korndy_y;
            *fol_dir   = DIR_UP;

            sfx_pop();
            sfx_toss();
            for (f = 0; f < 24; f++) {
                *lead_x = porky_sx + ((tx - porky_sx) * (int16_t)f) / 23;
                *lead_y = porky_sy + ((ty - porky_sy) * (int16_t)f) / 23;
                (*anim_tick)++;
                render_depot_frame_b9(MAP_BRAMBLOS_YARD, 1, *lead_x, *lead_y, DIR_UP,
                                      arc_z_b9[f], *fol_x, *fol_y, DIR_UP,
                                      active_disguise, *walk_frame, 0, *anim_tick,
                                      (f < 5) ? 2 : 0, 0, ps,
                                      (f < 8) ? SPR1_POP_BLAST : 0, OPAL_EXTRA, korndy_x, korndy_y - 4);
            }
            sfx_bump();
            *lead_x = tx;
            *lead_y = ty;
            if (!depot_state.main_bridge_dropped && !depot_state.east_return_dropped) {
                ps->solo_porky      = 1;
                ps->korndy_wait_x   = korndy_x;
                ps->korndy_wait_y   = korndy_y;
                ps->korndy_wait_dir = DIR_UP;
            }
            ps->cooldown = POP_COOLDOWN_FRAMES;
            return 1;
        }
    }

    return 0;
}

/* =========================================================================
 * SCENE 4 CUTSCENE: Pillowhead's TV, Pasterick's Backstory Slip #2,
 *                   PASTE(TM) Scooter Getaway & Alexander & Brad Cliffhanger!
 * ========================================================================= */
void depot_run_scene4_cutscene_b9(uint8_t *lead_char,
                                  int16_t *lead_x, int16_t *lead_y, uint8_t *lead_dir,
                                  int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                                  uint8_t active_disguise,
                                  uint8_t *anim_tick, uint8_t *walk_frame,
                                  PopState *ps) BANKED {
    uint8_t f;
    (void)walk_frame;

    if (depot_state.depot_cutscene_done) return;
    depot_state.depot_cutscene_done = 1;

    *lead_dir = DIR_UP;
    *fol_dir  = DIR_UP;
    render_depot_frame_b9(MAP_BRAMBLOS_DEPOT, *lead_char, *lead_x, *lead_y, DIR_UP, 0,
                          *fol_x, *fol_y, DIR_UP, active_disguise, 0, 0,
                          *anim_tick, 0, 0, ps, 0, 0, 0, 0);

    /* 1. Pink Pillow Girlfriend glaring out from Pillowhead's TV on the freight cart! */
    conv_view_run(*lead_char, CONV_NPC_TV, active_disguise, CONV_NO_RUMBLE,
                  dlg_depot_tv_intro, 2, last_cam_x_b9, last_cam_y_b9);

    /* 2. Pasterick steps out beside the freight cart & spots Korndy! */
    depot_state.pasterick_vis = 1;
    depot_state.scooter_vis   = 1;
    depot_state.scooter_x     = 140;
    depot_state.scooter_y     = 38;
    depot_state.pasterick_x   = 176;
    depot_state.pasterick_y   = 38;
    for (f = 0; f < 24; f++) {
        if (depot_state.pasterick_x > 128) depot_state.pasterick_x -= 2;
        (*anim_tick)++;
        render_depot_frame_b9(MAP_BRAMBLOS_DEPOT, *lead_char, *lead_x, *lead_y, DIR_UP, 0,
                              *fol_x, *fol_y, DIR_UP, active_disguise, 0, 0,
                              *anim_tick, 0, 0, ps, 0, 0, 0, 0);
    }

    /* Backstory Slip #2: "BATCH NO. 04?!" */
    conv_view_run(*lead_char, CONV_NPC_PASTERICK, active_disguise, CONV_NO_RUMBLE,
                  dlg_depot_pasterick_slip, 3, last_cam_x_b9, last_cam_y_b9);

    /* 3. Pasterick straps Pillowhead's TV onto his sleek beige PASTE(TM) Scooter! */
    sfx_bump();
    depot_state.tv_on_cart    = 0;
    depot_state.tv_on_scooter = 1;
    depot_state.pasterick_x   = depot_state.scooter_x - 2;
    depot_state.pasterick_y   = depot_state.scooter_y - 10;
    for (f = 0; f < 16; f++) {
        (*anim_tick)++;
        render_depot_frame_b9(MAP_BRAMBLOS_DEPOT, *lead_char, *lead_x, *lead_y, DIR_UP, 0,
                              *fol_x, *fol_y, DIR_UP, active_disguise, 0, 0,
                              *anim_tick, 0, 0, ps,
                              SPR1_POP_SMOKE_S, OPAL_KORNDY_SHOES,
                              depot_state.scooter_x - 6, depot_state.scooter_y + 8);
    }

    /* Pink Pillow Girlfriend: "HEY WATCH YOUR HANDS YOU IDIOT!" */
    dialogue_show_pages(dlg_depot_scooter_tv, 1);

    /* Pasterick's Urchmere Waterfront fishing tournament farewell! */
    conv_view_run(*lead_char, CONV_NPC_PASTERICK, active_disguise, CONV_NO_RUMBLE,
                  dlg_depot_scooter_exit, 4, last_cam_x_b9, last_cam_y_b9);

    /* 4. PASTE(TM) Scooter peels out EAST through the Urchmere Bay Door! */
    sfx_toss();
    for (f = 0; f < 46; f++) {
        if (depot_state.scooter_y < 114) {
            depot_state.scooter_y += 3;
            depot_state.pasterick_y += 3;
        } else {
            depot_state.scooter_x += 4;
            depot_state.pasterick_x += 4;
        }
        (*anim_tick)++;
        render_depot_frame_b9(MAP_BRAMBLOS_DEPOT, *lead_char, *lead_x, *lead_y, DIR_UP, 0,
                              *fol_x, *fol_y, DIR_UP, active_disguise, 0, 0,
                              *anim_tick, (f < 10) ? ((f & 1) ? 1 : -1) : 0, 0, ps,
                              SPR1_POP_SMOKE_L, OPAL_KORNDY_SHOES,
                              depot_state.scooter_x - 8, depot_state.scooter_y + 8);
    }
    depot_state.pasterick_vis = 0;
    depot_state.scooter_vis   = 0;
    depot_state.tv_on_scooter = 0;

    /* 5. Boss-Trigger Cliffhanger: Alexander (lower floor) & Brad (raised dock) step out! */
    sfx_bump();
    depot_state.boss_duo_out = 1;
    for (f = 0; f < 20; f++) {
        (*anim_tick)++;
        render_depot_frame_b9(MAP_BRAMBLOS_DEPOT, *lead_char, *lead_x, *lead_y, DIR_UP, 0,
                              *fol_x, *fol_y, DIR_UP, active_disguise, 0, 0,
                              *anim_tick, (f < 8) ? ((f & 1) ? 2 : -2) : 0, 0, ps,
                              0, 0, 0, 0);
    }
    dialogue_show_pages(dlg_depot_boss_cliff, 3);
}

void depot_handle_interact_b9(uint8_t target,
                              uint8_t *lead_char,
                              int16_t *lead_x, int16_t *lead_y, uint8_t *lead_dir,
                              int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                              uint8_t active_disguise,
                              uint8_t *anim_tick, uint8_t *walk_frame,
                              PopState *ps) BANKED {
    switch (target) {
        case INTERACT_YARD_SIGN:
            dialogue_show_pages(dlg_yard_sign, 2);
            break;
        case INTERACT_YARD_HH:
            dialogue_show_pages(dlg_yard_hh_hint, 2);
            break;
        case INTERACT_YARD_WSWITCH:
            dialogue_show_pages(dlg_yard_wswitch_slick, 1);
            break;
        case INTERACT_YARD_ESWITCH:
            dialogue_show_pages(dlg_yard_eswitch_drum, 1);
            break;
        case INTERACT_DEPOT_CLIP:
            dialogue_show_pages(dlg_depot_clipboard, 3);
            break;
        case INTERACT_DEPOT_RIFT:
            dialogue_show_pages(dlg_depot_rift, 2);
            break;
        case INTERACT_DEPOT_CHUTE:
            dialogue_show_pages(dlg_depot_chute, 1);
            break;
        case INTERACT_DEPOT_TV:
            if (!depot_state.depot_cutscene_done) {
                depot_run_scene4_cutscene_b9(lead_char, lead_x, lead_y, lead_dir,
                                             fol_x, fol_y, fol_dir, active_disguise,
                                             anim_tick, walk_frame, ps);
            }
            break;
        case INTERACT_DEPOT_ALEX:
            dialogue_show_pages(dlg_depot_alex_idle, 1);
            break;
        case INTERACT_DEPOT_BRAD:
            dialogue_show_pages(dlg_depot_brad_idle, 1);
            break;
        default:
            break;
    }
}

/* =========================================================================
 * PER-FRAME TICK: East Switch Check, Animated Sap-Drum Chute & Scene 4 Trigger
 * ========================================================================= */
void depot_tick_b9(uint8_t map_id,
                   uint8_t *lead_char,
                   int16_t *lead_x, int16_t *lead_y, uint8_t *lead_dir,
                   int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                   uint8_t active_disguise,
                   uint8_t *anim_tick, uint8_t *walk_frame,
                   PopState *ps) BANKED {
    if (map_id == MAP_BRAMBLOS_YARD) {
        /* Check if Mr. Porky steps onto the uncovered East Switch (tiles 23..24, 7..8 -> px 184..200, 56..72) */
        if (!depot_state.east_switch_dn &&
            depot_state.drum_state != PROP_GROUND &&
            *lead_char == 1 &&
            *lead_x >= 170 && *lead_x <= 204 &&
            *lead_y >= 42 && *lead_y <= 76) {
            sfx_switch();
            depress_east_switch_b9();

            if (depot_state.west_switch_dn) {
                /* BOTH switches engaged -> drop Main Depot Log Bridge & jog Korndy across! */
                drop_main_depot_bridge_b9();
                dialogue_show_pages(dlg_yard_both_locks, 1);
                if (ps->solo_porky) {
                    jog_korndy_rejoin_b9(lead_char, lead_x, lead_y, *lead_dir,
                                         fol_x, fol_y, fol_dir, active_disguise,
                                         anim_tick, walk_frame, ps, 120);
                }
            } else {
                /* Solved East Wing first -> drop East Return Plank & jog Korndy up (zero softlock!) */
                drop_east_return_plank_b9();
                dialogue_show_pages(dlg_yard_east_first, 2);
                if (ps->solo_porky) {
                    jog_korndy_rejoin_b9(lead_char, lead_x, lead_y, *lead_dir,
                                         fol_x, fol_y, fol_dir, active_disguise,
                                         anim_tick, walk_frame, ps, 176);
                }
            }
        }
    } else if (map_id == MAP_BRAMBLOS_DEPOT) {
        /* Animate sap-drum sliding along the loading chute straight into the Baseline(TM) Rift! */
        depot_state.chute_tick++;
        if ((depot_state.chute_tick & 1U) == 0) {
            depot_state.chute_drum_x++;
            if (depot_state.chute_drum_x > 192) {
                depot_state.chute_drum_x = 136;
            }
        }

        /* Trigger Scene 4 Pasterick Cameo Cutscene upon approaching upper depot clearing */
        if (!depot_state.depot_cutscene_done && *lead_y <= 116) {
            depot_run_scene4_cutscene_b9(lead_char, lead_x, lead_y, lead_dir,
                                         fol_x, fol_y, fol_dir, active_disguise,
                                         anim_tick, walk_frame, ps);
        }
    }
}
