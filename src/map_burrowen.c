#include "map_burrowen.h"
#include "tiles.h"
#include <gb/gb.h>
#include <gb/cgb.h>

static uint8_t burrowen_map[MAP_W * MAP_H];
static uint8_t active_map      = MAP_BUNGALOW;
static uint8_t st_megaphone    = 0;
static uint8_t st_fluffy_met   = 0;
static uint8_t st_fluffy_clear = 0;
static uint8_t st_disguise     = DISGUISE_NONE;
static uint8_t st_rift_state   = RIFT_NONE;
static uint8_t st_boss_done    = 0;
static uint8_t st_ravine_bridge = 0;
static int16_t st_ravine_hh_x  = RAVINE_HH_START_X;
static int16_t st_ravine_hh_y  = RAVINE_HH_START_Y;

void map_set_gate_state(uint8_t megaphone_heard, uint8_t fluffy_met,
                        uint8_t fluffy_cleared, uint8_t active_disguise) {
    st_megaphone    = megaphone_heard;
    st_fluffy_met   = fluffy_met;
    st_fluffy_clear = fluffy_cleared;
    st_disguise     = active_disguise;
}

void map_set_m3_state(uint8_t rift_state, uint8_t fluffy_boss_done) {
    st_rift_state = rift_state;
    st_boss_done  = fluffy_boss_done;
}

void map_set_ravine_state(uint8_t bridge_dropped, int16_t hh_x, int16_t hh_y) {
    st_ravine_bridge = bridge_dropped;
    st_ravine_hh_x   = hh_x;
    st_ravine_hh_y   = hh_y;
}

uint8_t map_is_ravine_bridge_dropped(void) {
    return st_ravine_bridge;
}

void map_drop_ravine_bridge(void) {
    uint8_t x, y;
    uint8_t tile_row[4];
    uint8_t attr_row[4];
    uint8_t sw_tiles[2];
    uint8_t sw_attrs[2];

    st_ravine_bridge = 1;
    if (active_map != MAP_BRAMBLOS_RAVINE) return;

    /* Depress 16x16 (2x2) chunky floor switch at (19..20, 8..9) */
    sw_tiles[0] = TILE_SWITCH_DN;
    sw_tiles[1] = TILE_SWITCH_DN_TR;
    sw_attrs[0] = PAL_WOOD;
    sw_attrs[1] = PAL_WOOD;
    burrowen_map[(uint16_t)(RAVINE_SWITCH_TY - 1) * MAP_W + RAVINE_SWITCH_TX]     = TILE_SWITCH_DN;
    burrowen_map[(uint16_t)(RAVINE_SWITCH_TY - 1) * MAP_W + RAVINE_SWITCH_TX + 1] = TILE_SWITCH_DN_TR;
    VBK_REG = VBK_TILES;
    set_bkg_tiles(RAVINE_SWITCH_TX, (uint8_t)(RAVINE_SWITCH_TY - 1), 2, 1, sw_tiles);
    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_tiles(RAVINE_SWITCH_TX, (uint8_t)(RAVINE_SWITCH_TY - 1), 2, 1, sw_attrs);

    sw_tiles[0] = TILE_SWITCH_DN_BL;
    sw_tiles[1] = TILE_SWITCH_DN_BR;
    burrowen_map[(uint16_t)RAVINE_SWITCH_TY * MAP_W + RAVINE_SWITCH_TX]     = TILE_SWITCH_DN_BL;
    burrowen_map[(uint16_t)RAVINE_SWITCH_TY * MAP_W + RAVINE_SWITCH_TX + 1] = TILE_SWITCH_DN_BR;
    VBK_REG = VBK_TILES;
    set_bkg_tiles(RAVINE_SWITCH_TX, RAVINE_SWITCH_TY, 2, 1, sw_tiles);
    VBK_REG = VBK_ATTRIBUTES;
    set_bkg_tiles(RAVINE_SWITCH_TX, RAVINE_SWITCH_TY, 2, 1, sw_attrs);

    /* Drop log bridge across the 2-logical-tile ravine (x=14..17, y=12..15) */
    for (x = 0; x < 4; x++) {
        tile_row[x] = TILE_LOG_BRIDGE;
        attr_row[x] = PAL_WOOD;
    }
    for (y = RAVINE_BRIDGE_Y_TOP; y <= RAVINE_BRIDGE_Y_BOT; y++) {
        for (x = 14; x <= 17; x++) {
            burrowen_map[(uint16_t)y * MAP_W + x] = TILE_LOG_BRIDGE;
        }
        VBK_REG = VBK_TILES;
        set_bkg_tiles(14, y, 4, 1, tile_row);
        VBK_REG = VBK_ATTRIBUTES;
        set_bkg_tiles(14, y, 4, 1, attr_row);
    }
    VBK_REG = VBK_TILES;
}

uint8_t map_disguises_unlocked(void) {
    return st_fluffy_met;
}

static void map_upload_vram(void) {
    uint8_t attr_row[MAP_W];
    uint8_t y;

    VBK_REG = VBK_TILES;
    set_bkg_tiles(0, 0, MAP_W, MAP_H, burrowen_map);

    VBK_REG = VBK_ATTRIBUTES;
    for (y = 0; y < MAP_H; y++) {
        map_fill_attrs_banked(burrowen_map, attr_row, y);
        set_bkg_tiles(0, y, MAP_W, 1, attr_row);
    }
    VBK_REG = VBK_TILES;
}

void map_load(uint8_t map_id) {
    active_map = map_id;
    map_build_banked(map_id, st_rift_state, st_ravine_bridge, burrowen_map);
    map_upload_vram();
}

uint8_t map_current(void) {
    return active_map;
}

uint8_t map_is_solid_tile(uint8_t tx, uint8_t ty) {
    uint8_t t;
    if (tx >= MAP_W || ty >= MAP_H) return 1;
    t = burrowen_map[(uint16_t)ty * MAP_W + tx];
    if ((t >= TILE_GRASS && t <= TILE_COBBLE) ||
        t == TILE_PORCH || t == TILE_INT_FLOOR ||
        t == TILE_RUG || t == TILE_DOORMAT ||
        t == TILE_BRIDGE_PLANK || t == TILE_RIFT_PATCH ||
        t == TILE_PINE_FLOOR || t == TILE_FERN ||
        t == TILE_MOSS_DIRT || t == TILE_CAMP_HEARTH ||
        t == TILE_SWITCH_UP || t == TILE_SWITCH_DN ||
        t == TILE_LOG_BRIDGE) {
        return 0;
    }
    return 1;
}

uint8_t map_is_solid_px(int16_t px, int16_t py) {
    return map_is_solid_px_banked(burrowen_map, active_map,
                                  st_megaphone, st_fluffy_clear,
                                  st_rift_state,
                                  st_ravine_hh_x, st_ravine_hh_y,
                                  px, py);
}

uint8_t map_check_interact(int16_t px, int16_t py) {
    return map_check_interact_banked(burrowen_map, active_map,
                                     st_megaphone, st_fluffy_met,
                                     st_fluffy_clear, st_disguise,
                                     st_rift_state,
                                     st_ravine_hh_x, st_ravine_hh_y,
                                     px, py);
}
