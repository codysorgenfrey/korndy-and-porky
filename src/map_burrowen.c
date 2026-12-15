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
    map_build_banked(map_id, st_rift_state, burrowen_map);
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
        t == TILE_BRIDGE_PLANK || t == TILE_RIFT_PATCH) {
        return 0;
    }
    return 1;
}

uint8_t map_is_solid_px(int16_t px, int16_t py) {
    return map_is_solid_px_banked(burrowen_map, active_map,
                                  st_megaphone, st_fluffy_clear,
                                  st_rift_state, px, py);
}

uint8_t map_check_interact(int16_t px, int16_t py) {
    return map_check_interact_banked(burrowen_map, active_map,
                                     st_megaphone, st_fluffy_met,
                                     st_fluffy_clear, st_disguise,
                                     st_rift_state, px, py);
}
