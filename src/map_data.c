#pragma bank 3

#include <gb/gb.h>
#include <stdint.h>
#include "map_burrowen.h"
#include "tiles.h"

static void set_t(uint8_t *buf, uint8_t x, uint8_t y, uint8_t t) {
    if (x < MAP_W && y < MAP_H) {
        buf[(uint16_t)y * MAP_W + x] = t;
    }
}

static void fill_r(uint8_t *buf, uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t t) {
    uint8_t ix, iy;
    for (iy = y; iy < y + h; iy++) {
        for (ix = x; ix < x + w; ix++) {
            set_t(buf, ix, iy, t);
        }
    }
}

static void place_tree_b3(uint8_t *buf, uint8_t x, uint8_t y) {
    set_t(buf, x,     y,     TILE_TREE_TL);
    set_t(buf, x + 1, y,     TILE_TREE_TR);
    set_t(buf, x,     y + 1, TILE_TREE_BL);
    set_t(buf, x + 1, y + 1, TILE_TREE_BR);
}

static void place_pine_b3(uint8_t *buf, uint8_t x, uint8_t y) {
    set_t(buf, x,     y,     TILE_PINE_TL);
    set_t(buf, x + 1, y,     TILE_PINE_TR);
    set_t(buf, x,     y + 1, TILE_PINE_BL);
    set_t(buf, x + 1, y + 1, TILE_PINE_BR);
}

static void place_tapped_pine_b3(uint8_t *buf, uint8_t x, uint8_t y) {
    set_t(buf, x,     y,     TILE_TAPPED_TL);
    set_t(buf, x + 1, y,     TILE_TAPPED_TR);
    set_t(buf, x,     y + 1, TILE_TAPPED_BL);
    set_t(buf, x + 1, y + 1, TILE_TAPPED_BR);
}

static void place_tent_b3(uint8_t *buf, uint8_t x, uint8_t y) {
    set_t(buf, x,     y,     TILE_TENT_TL);
    set_t(buf, x + 1, y,     TILE_TENT_TR);
    set_t(buf, x,     y + 1, TILE_TENT_BL);
    set_t(buf, x + 1, y + 1, TILE_TENT_BR);
}

static void place_drum_b3(uint8_t *buf, uint8_t x, uint8_t y) {
    set_t(buf, x,     y,     TILE_PASTE_DRUM);
    set_t(buf, x + 1, y,     TILE_PASTE_DRUM_TR);
    set_t(buf, x,     y + 1, TILE_PASTE_DRUM_BL);
    set_t(buf, x + 1, y + 1, TILE_PASTE_DRUM_BR);
}

static void place_stall_b3(uint8_t *buf, uint8_t x, uint8_t y) {
    set_t(buf, x,     y,     TILE_STALL_AWN_L);
    set_t(buf, x + 1, y,     TILE_STALL_AWN_M);
    set_t(buf, x + 2, y,     TILE_STALL_AWN_R);
    set_t(buf, x,     y + 1, TILE_STALL_CTR_L);
    set_t(buf, x + 1, y + 1, TILE_STALL_CTR_M);
    set_t(buf, x + 2, y + 1, TILE_STALL_CTR_R);
}

static uint8_t tile_palette_b3(uint8_t t) {
    if (t >= TILE_GRASS && t <= TILE_FLOWERS) return PAL_GRASS;
    if (t >= TILE_TREE_TL && t <= TILE_HEDGE) return PAL_GRASS;
    if ((t >= TILE_PINE_TL && t <= TILE_PINE_BR) ||
        t == TILE_BRAMBLE || t == TILE_PINE_FLOOR || t == TILE_FERN) {
        return PAL_GRASS;
    }
    if ((t >= TILE_PATH && t <= TILE_COBBLE) ||
        t == TILE_FENCE_H || t == TILE_FENCE_POST ||
        t == TILE_DOOR_TOP || t == TILE_DOOR_BOT ||
        t == TILE_PORCH || t == TILE_COFFEE ||
        t == TILE_SIGN || t == TILE_ARCH_L || t == TILE_ARCH_R ||
        t == TILE_INT_FLOOR || t == TILE_NIGHTSTAND ||
        t == TILE_TABLE_L || t == TILE_TABLE_R ||
        t == TILE_PASTE_CRATE ||
        t == TILE_EMPTY_CRATE ||
        t == TILE_LOG_BENCH ||
        t == TILE_PASTE_JAR ||
        t == TILE_STUMP || t == TILE_MOSS_DIRT ||
        t == TILE_SWITCH_DN || t == TILE_LOG_BRIDGE || t == TILE_RAVINE_POST ||
        (t >= TILE_RAVINE_TOP && t <= TILE_RAVINE_BOT) ||
        (t >= TILE_SWITCH_DN_TR && t <= TILE_SWITCH_DN_BR) ||
        (t >= TILE_BRIDGE_PLANK && t <= TILE_BRIDGE_RAIL_R) ||
        (t >= TILE_STALL_CTR_L && t <= TILE_STALL_CTR_R) ||
        t == TILE_DOCK_TOP || t == TILE_DOCK_EDGE) {
        return PAL_WOOD;
    }
    if ((t >= TILE_ROOF_L && t <= TILE_WALL_R) ||
        t == TILE_MAILBOX || t == TILE_CHIMNEY ||
        t == TILE_INT_WALL || t == TILE_COUNTER || t == TILE_DOORMAT ||
        t == TILE_SWITCH_UP ||
        (t >= TILE_SWITCH_UP_TR && t <= TILE_SWITCH_UP_BR) ||
        (t >= TILE_TENT_TL && t <= TILE_CAMPFIRE) ||
        (t >= TILE_STALL_AWN_L && t <= TILE_STALL_AWN_R) ||
        t == TILE_DEPOT_STRIPE) {
        return PAL_HOUSE;
    }
    if (t == TILE_WINDOW || (t >= TILE_WATER && t <= TILE_LILYPAD) ||
        t == TILE_CAMP_ROCK || t == TILE_CAMP_HEARTH ||
        (t >= TILE_CHUTE_L && t <= TILE_CHUTE_R) ||
        (t >= TILE_CART_L && t <= TILE_DEPOT_WALL)) {
        return PAL_WATER;
    }
    if ((t >= TILE_COUCH_TL && t <= TILE_COUCH_BR) ||
        (t >= TILE_BED_TL && t <= TILE_BED_BR)) {
        return PAL_COUCH;
    }
    if (t == TILE_CORN_PHOTO) return PAL_GRASS;
    if ((t >= TILE_TV_TL && t <= TILE_TV_BR) ||
        t == TILE_MICROWAVE || t == TILE_SCORCH_WALL ||
        t == TILE_PASTE_MAILBOX ||
        (t >= TILE_TAPPED_TL && t <= TILE_PASTE_DRUM) ||
        (t >= TILE_PASTE_DRUM_TR && t <= TILE_PASTE_DRUM_BR) ||
        (t >= TILE_SAP_HOSE_WAVE && t <= TILE_SAP_HOSE_DR) ||
        (t >= TILE_PASTE_PUDDLE && t <= TILE_SWITCH_PASTE_BR)) {
        return PAL_TV;
    }
    if (t == TILE_RUG || t == TILE_POSTER_L || t == TILE_POSTER_R || t == TILE_BLACK) {
        return PAL_TITLE;
    }
    if (t >= TILE_PASTE_TOP_L && t <= TILE_PASTE_CTR_R) {
        return PAL_UI;
    }
    return PAL_UI;
}

static void build_bungalow_b3(uint8_t *buf) {
    /* 1. Outer black void (entire 32x32 map) */
    fill_r(buf, 0, 0, MAP_W, MAP_H, TILE_BLACK);

    /* 2. Cozy 16x14 room walls & warm wood plank floor (x=2..17, y=2..15) */
    fill_r(buf, 2, 2, 16, 14, TILE_INT_WALL_TOP);
    fill_r(buf, 3, 3, 14, 2,  TILE_INT_WALL);
    fill_r(buf, 3, 5, 14, 10, TILE_INT_FLOOR);

    /* 3. Back wall decor: Framed Cornfield Photo + Heavy Metal Poster + Window + Scorch Stain */
    set_t(buf, 5,  4, TILE_CORN_PHOTO);
    set_t(buf, 6,  4, TILE_POSTER_L);
    set_t(buf, 7,  4, TILE_POSTER_R);
    set_t(buf, 9,  3, TILE_WINDOW);
    set_t(buf, 10, 3, TILE_WINDOW);
    set_t(buf, 14, 4, TILE_SCORCH_WALL);

    /* 4. Korndy's Bed (x=3..4, y=5..6) & Nightstand beneath Cornfield Photo (x=5, y=5) */
    set_t(buf, 3, 5, TILE_BED_TL);
    set_t(buf, 4, 5, TILE_BED_TR);
    set_t(buf, 3, 6, TILE_BED_BL);
    set_t(buf, 4, 6, TILE_BED_BR);
    set_t(buf, 5, 5, TILE_NIGHTSTAND);

    /* 5. Kitchen Counter (x=12..16, y=5) with Scorched Microwave (x=14, y=5) */
    fill_r(buf, 12, 5, 5, 1, TILE_COUNTER);
    set_t(buf, 14, 5, TILE_MICROWAVE);

    /* 6. Loud Bright Yellow Rug (x=7..12, y=8..11) */
    fill_r(buf, 7, 8, 6, 4, TILE_RUG);

    /* 7. Kitchen Table (x=13..14, y=10) - Tiny Hedgehog sprite sits on top! */
    set_t(buf, 13, 10, TILE_TABLE_L);
    set_t(buf, 14, 10, TILE_TABLE_R);

    /* 8. Front Door Exit Mat (x=9..10, y=14..15) */
    set_t(buf, 9,  14, TILE_DOORMAT);
    set_t(buf, 10, 14, TILE_DOORMAT);
    set_t(buf, 9,  15, TILE_DOORMAT);
    set_t(buf, 10, 15, TILE_DOORMAT);
}

static void build_burrowen_b3(uint8_t *buf) {
    uint8_t x, y;

    /* 1. Base sunny grass with subtle natural clover/tuft variation */
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            if (((x * 7 + y * 13) & 7) == 0) {
                set_t(buf, x, y, TILE_GRASS_TUFT);
            } else {
                set_t(buf, x, y, TILE_GRASS);
            }
        }
    }

    /* 2. Perimeter trees (2x2), leaving North Exit open at x=14..17 */
    for (x = 0; x < MAP_W; x += 2) {
        if (x < 14 || x >= 18) {
            place_tree_b3(buf, x, 0);
        }
        place_tree_b3(buf, x, MAP_H - 2);
    }
    for (y = 2; y < MAP_H - 2; y += 2) {
        place_tree_b3(buf, 0, y);
        place_tree_b3(buf, MAP_W - 2, y);
    }

    /* 3. Bordered Walking Paths */
    fill_r(buf, 14, 0, 1, 24, TILE_PATH_W);
    fill_r(buf, 15, 0, 2, 24, TILE_PATH);
    fill_r(buf, 17, 0, 1, 24, TILE_PATH_E);

    fill_r(buf, 6, 13, 20, 1, TILE_PATH_N);
    fill_r(buf, 6, 14, 20, 1, TILE_PATH);
    fill_r(buf, 6, 15, 20, 1, TILE_PATH_S);
    set_t(buf, 6, 14, TILE_PATH_W);
    set_t(buf, 25, 14, TILE_PATH_E);

    fill_r(buf, 13, 13, 6, 4, TILE_COBBLE);

    fill_r(buf, 7, 10, 1, 3, TILE_PATH_W);
    fill_r(buf, 8, 10, 1, 3, TILE_PATH_E);
    set_t(buf, 7, 13, TILE_PATH);
    set_t(buf, 8, 13, TILE_PATH);

    set_t(buf, 21, 12, TILE_PATH_W);
    set_t(buf, 22, 12, TILE_PATH);
    set_t(buf, 23, 12, TILE_PATH);
    set_t(buf, 24, 12, TILE_PATH_E);
    fill_r(buf, 21, 13, 4, 1, TILE_PATH);

    fill_r(buf, 14, 23, 12, 1, TILE_PATH_N);
    fill_r(buf, 14, 24, 12, 1, TILE_PATH_S);
    fill_r(buf, 24, 15, 1, 9, TILE_PATH_W);
    fill_r(buf, 25, 15, 1, 9, TILE_PATH_E);
    set_t(buf, 24, 23, TILE_PATH);
    set_t(buf, 15, 23, TILE_PATH);
    set_t(buf, 16, 23, TILE_PATH);

    /* 4. North Exit Archway (Fluffy's Gate to Farmers Market) */
    set_t(buf, 13, 2, TILE_ARCH_L);
    set_t(buf, 18, 2, TILE_ARCH_R);
    set_t(buf, 12, 2, TILE_HEDGE);
    set_t(buf, 19, 2, TILE_HEDGE);

    /* 5. Korndy's Cozy Bungalow (x=4..10, y=3..9) */
    set_t(buf, 9, 3, TILE_CHIMNEY);
    set_t(buf, 4, 4, TILE_ROOF_L);
    fill_r(buf, 5, 4, 5, 1, TILE_ROOF_M);
    set_t(buf, 10, 4, TILE_ROOF_R);
    set_t(buf, 4, 5, TILE_ROOF_L);
    fill_r(buf, 5, 5, 5, 1, TILE_ROOF_M);
    set_t(buf, 10, 5, TILE_ROOF_R);

    fill_r(buf, 4, 6, 1, 3, TILE_WALL);
    fill_r(buf, 5, 6, 5, 3, TILE_WALL_M);
    fill_r(buf, 10, 6, 1, 3, TILE_WALL_R);
    set_t(buf, 5, 7, TILE_WINDOW);
    set_t(buf, 9, 7, TILE_WINDOW);
    set_t(buf, 7, 7, TILE_DOOR_TOP);
    set_t(buf, 7, 8, TILE_DOOR_BOT);

    fill_r(buf, 5, 9, 5, 1, TILE_PORCH);
    set_t(buf, 10, 9, TILE_MAILBOX);
    set_t(buf, 3, 8, TILE_HEDGE);
    set_t(buf, 3, 9, TILE_HEDGE);

    /* 6. Pillowhead's Outdoor Couch Hangout (x=20..26, y=7..11) */
    fill_r(buf, 20, 7, 7, 1, TILE_HEDGE);
    fill_r(buf, 20, 11, 6, 1, TILE_PORCH);
    set_t(buf, 20, 10, TILE_COFFEE);
    set_t(buf, 21, 9, TILE_COUCH_TL);
    set_t(buf, 22, 9, TILE_COUCH_TM);
    set_t(buf, 23, 9, TILE_COUCH_TR);
    set_t(buf, 21, 10, TILE_COUCH_BL);
    set_t(buf, 22, 10, TILE_COUCH_BM);
    set_t(buf, 23, 10, TILE_COUCH_BR);
    set_t(buf, 24, 9, TILE_TV_TL);
    set_t(buf, 25, 9, TILE_TV_TR);
    set_t(buf, 24, 10, TILE_TV_BL);
    set_t(buf, 25, 10, TILE_TV_BR);

    /* 7. Wooden Signpost at Central Crossroads */
    set_t(buf, 13, 12, TILE_SIGN);

    /* 8. Sparkling Burrowen Pond (SW: x=5..10, y=20..25) */
    fill_r(buf, 5, 20, 6, 1, TILE_WATER_N);
    fill_r(buf, 5, 21, 6, 5, TILE_WATER);
    set_t(buf, 6, 22, TILE_LILYPAD);
    set_t(buf, 9, 23, TILE_LILYPAD);
    set_t(buf, 7, 24, TILE_LILYPAD);
    set_t(buf, 4, 19, TILE_FENCE_POST);
    fill_r(buf, 5, 19, 6, 1, TILE_FENCE_H);
    set_t(buf, 11, 19, TILE_FENCE_POST);

    /* 9. Decorative Trees, Hedges & Sunny Flower Patches */
    place_tree_b3(buf, 26, 3);
    place_tree_b3(buf, 27, 18);
    place_tree_b3(buf, 4, 27);
    place_tree_b3(buf, 19, 26);

    set_t(buf, 11, 5, TILE_FLOWERS);
    set_t(buf, 12, 6, TILE_FLOWERS);
    set_t(buf, 5, 11, TILE_FLOWERS);
    set_t(buf, 6, 11, TILE_FLOWERS);
    set_t(buf, 18, 17, TILE_FLOWERS);
    set_t(buf, 20, 17, TILE_FLOWERS);
    set_t(buf, 21, 16, TILE_FLOWERS);
    set_t(buf, 19, 19, TILE_FLOWERS);
    set_t(buf, 20, 19, TILE_FLOWERS);
    set_t(buf, 12, 21, TILE_FLOWERS);
    set_t(buf, 12, 22, TILE_FLOWERS);
    set_t(buf, 8, 27, TILE_FLOWERS);
    set_t(buf, 9, 27, TILE_FLOWERS);
    set_t(buf, 22, 20, TILE_HEDGE);
    set_t(buf, 22, 21, TILE_HEDGE);
    set_t(buf, 17, 20, TILE_HEDGE);
}

static void build_market_b3(uint8_t *buf, uint8_t rift_state) {
    uint8_t x, y;

    /* 1. Sunny Farmers Market lawn base */
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            if (((x * 5 + y * 11) & 7) == 0) {
                set_t(buf, x, y, TILE_GRASS_TUFT);
            } else {
                set_t(buf, x, y, TILE_GRASS);
            }
        }
    }

    /* 2. Perimeter trees (2x2), leaving South Exit open at x=14..17;
       once Rift opens/resolves (Scene 4+), North Bridge Exit opens at x=14..17! */
    for (x = 0; x < MAP_W; x += 2) {
        if (rift_state < RIFT_BLOCKED || x < 14 || x >= 18) {
            place_tree_b3(buf, x, 0);
        }
        if (x < 14 || x >= 18) {
            place_tree_b3(buf, x, MAP_H - 2);
        }
    }
    for (y = 2; y < MAP_H - 2; y += 2) {
        place_tree_b3(buf, 0, y);
        place_tree_b3(buf, MAP_W - 2, y);
    }

    /* 3. Bustling Market Promenade & Cross-Boulevards */
    {
        uint8_t top_y = (rift_state >= RIFT_BLOCKED) ? 0 : 7;
        fill_r(buf, 13, top_y, 1, (uint8_t)(MAP_H - top_y), TILE_PATH_W);
        fill_r(buf, 14, top_y, 4, (uint8_t)(MAP_H - top_y), TILE_PATH);
        fill_r(buf, 18, top_y, 1, (uint8_t)(MAP_H - top_y), TILE_PATH_E);
    }

    fill_r(buf, 4, 14, 24, 1, TILE_PATH_N);
    fill_r(buf, 4, 15, 24, 2, TILE_PATH);
    fill_r(buf, 4, 17, 24, 1, TILE_PATH_S);

    fill_r(buf, 4, 23, 24, 1, TILE_PATH_N);
    fill_r(buf, 4, 24, 24, 2, TILE_PATH);
    fill_r(buf, 4, 26, 24, 1, TILE_PATH_S);

    /* Central Market Cobblestone Plaza */
    fill_r(buf, 12, 13, 8, 6, TILE_COBBLE);
    fill_r(buf, 12, 8,  8, 3, TILE_COBBLE);

    /* South Gate Archway returning to Burrowen */
    set_t(buf, 13, 29, TILE_ARCH_L);
    set_t(buf, 18, 29, TILE_ARCH_R);
    set_t(buf, 12, 29, TILE_HEDGE);
    set_t(buf, 19, 29, TILE_HEDGE);

    /* 4. Pasterick's PASTE(TM) Demo Booth / Baseline Rift / Overturned Wreckage */
    if (rift_state == RIFT_NONE) {
        set_t(buf, 13, 5, TILE_PASTE_TOP_L);
        set_t(buf, 14, 5, TILE_PASTE_TOP_M);
        set_t(buf, 15, 5, TILE_PASTE_TOP_M);
        set_t(buf, 16, 5, TILE_PASTE_TOP_M);
        set_t(buf, 17, 5, TILE_PASTE_TOP_M);
        set_t(buf, 18, 5, TILE_PASTE_TOP_R);
        set_t(buf, 13, 6, TILE_PASTE_CTR_L);
        set_t(buf, 14, 6, TILE_PASTE_CTR_M);
        set_t(buf, 15, 6, TILE_PASTE_CTR_M);
        set_t(buf, 16, 6, TILE_PASTE_CTR_M);
        set_t(buf, 17, 6, TILE_PASTE_CTR_M);
        set_t(buf, 18, 6, TILE_PASTE_CTR_R);
        set_t(buf, 12, 6, TILE_PASTE_CRATE);
        set_t(buf, 19, 6, TILE_PASTE_CRATE);
    } else if (rift_state == RIFT_OPEN) {
        /* Scene 4: Jagged gray-beige Baseline Rift torn open in Market Plaza! */
        set_t(buf, 14, 7, TILE_RIFT_L);
        set_t(buf, 15, 7, TILE_RIFT_M);
        set_t(buf, 16, 7, TILE_RIFT_M);
        set_t(buf, 17, 7, TILE_RIFT_R);
        set_t(buf, 14, 8, TILE_RIFT_L);
        set_t(buf, 15, 8, TILE_RIFT_M);
        set_t(buf, 16, 8, TILE_RIFT_M);
        set_t(buf, 17, 8, TILE_RIFT_R);
        /* Booth overturned just behind it */
        set_t(buf, 14, 4, TILE_WRECK_TL);
        set_t(buf, 15, 4, TILE_WRECK_TM);
        set_t(buf, 16, 4, TILE_WRECK_TM);
        set_t(buf, 17, 4, TILE_WRECK_TR);
        set_t(buf, 14, 5, TILE_WRECK_BL);
        set_t(buf, 15, 5, TILE_WRECK_BM);
        set_t(buf, 16, 5, TILE_WRECK_BM);
        set_t(buf, 17, 5, TILE_WRECK_BR);
    } else {
        /* Scene 5+: Rift spackled over with smooth beige PASTE; North Bridge archway open */
        fill_r(buf, 14, 7, 4, 2, TILE_RIFT_PATCH);
        set_t(buf, 13, 2, TILE_ARCH_L);
        set_t(buf, 18, 2, TILE_ARCH_R);
        if (rift_state == RIFT_BLOCKED) {
            /* Organic Deadlift Tutorial: Overturned booth blocks North Bridge exit! */
            set_t(buf, 14, 3, TILE_WRECK_TL);
            set_t(buf, 15, 3, TILE_WRECK_TM);
            set_t(buf, 16, 3, TILE_WRECK_TM);
            set_t(buf, 17, 3, TILE_WRECK_TR);
            set_t(buf, 14, 4, TILE_WRECK_BL);
            set_t(buf, 15, 4, TILE_WRECK_BM);
            set_t(buf, 16, 4, TILE_WRECK_BM);
            set_t(buf, 17, 4, TILE_WRECK_BR);
        }
    }
    set_t(buf, 11, 7, TILE_SIGN);

    /* 5. Pillowhead's Couch Hangout (West Plaza, x=5..10, y=19..22) */
    fill_r(buf, 5, 22, 6, 1, TILE_PORCH);
    set_t(buf, 5, 21, TILE_COFFEE);
    set_t(buf, 6, 20, TILE_COUCH_TL);
    set_t(buf, 7, 20, TILE_COUCH_TM);
    set_t(buf, 8, 20, TILE_COUCH_TR);
    set_t(buf, 6, 21, TILE_COUCH_BL);
    set_t(buf, 7, 21, TILE_COUCH_BM);
    set_t(buf, 8, 21, TILE_COUCH_BR);
    if (rift_state >= RIFT_BLOCKED) {
        /* Scene 5: PASTE Confiscated Pillowhead's Pink Pillow TV! Only a bare crate remains! */
        set_t(buf, 9,  20, TILE_EMPTY_CRATE);
        set_t(buf, 10, 20, TILE_GRASS);
        set_t(buf, 9,  21, TILE_EMPTY_CRATE);
        set_t(buf, 10, 21, TILE_GRASS);
    } else {
        set_t(buf, 9,  20, TILE_TV_TL);
        set_t(buf, 10, 20, TILE_TV_TR);
        set_t(buf, 9,  21, TILE_TV_BL);
        set_t(buf, 10, 21, TILE_TV_BR);
    }

    /* 6. Colorful Farmers Market Stalls — flush alongside the boulevards & plaza! */
    place_stall_b3(buf, 6,  12);  /* West Upper: Butter & Boiling Pots Stand */
    place_stall_b3(buf, 21, 12);  /* East Upper: Quill Knits Hedgehog Ponchos */
    place_stall_b3(buf, 21, 21);  /* East Lower: Suspiciously Identical Jam Stand */
    place_stall_b3(buf, 9,  9);   /* West Promenade: Live Corn Shucking Demo */

    /* 7. Freshly PASTE(TM)-Painted Mailbox & Crates flush along the paths */
    set_t(buf, 25, 13, TILE_PASTE_MAILBOX);
    set_t(buf, 9,  13, TILE_PASTE_CRATE);
    set_t(buf, 20, 13, TILE_PASTE_CRATE);

    /* 8. Market Welcome Sign, Fences, Flowers & Bushes */
    set_t(buf, 12, 27, TILE_SIGN);
    set_t(buf, 4,  28, TILE_FENCE_POST);
    fill_r(buf, 5, 28, 6, 1, TILE_FENCE_H);
    set_t(buf, 11, 28, TILE_FENCE_POST);
    set_t(buf, 20, 28, TILE_FENCE_POST);
    fill_r(buf, 21, 28, 6, 1, TILE_FENCE_H);
    set_t(buf, 27, 28, TILE_FENCE_POST);

    set_t(buf, 5,  6,  TILE_FLOWERS);
    set_t(buf, 6,  7,  TILE_FLOWERS);
    set_t(buf, 25, 6,  TILE_FLOWERS);
    set_t(buf, 26, 7,  TILE_FLOWERS);
    set_t(buf, 11, 20, TILE_FLOWERS);
    set_t(buf, 20, 22, TILE_FLOWERS);
    set_t(buf, 4,  5,  TILE_HEDGE);
    set_t(buf, 27, 5,  TILE_HEDGE);
}

static void build_bridge_b3(uint8_t *buf) {
    uint8_t x, y;

    /* 1. Wide sparkling Burrowen River across the center (y=6..25) */
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            if (y == 6) {
                set_t(buf, x, y, TILE_WATER_N);
            } else if (y > 6 && y <= 25) {
                set_t(buf, x, y, TILE_WATER);
            } else if (((x * 3 + y * 7) & 7) == 0) {
                set_t(buf, x, y, TILE_GRASS_TUFT);
            } else {
                set_t(buf, x, y, TILE_GRASS);
            }
        }
    }

    /* Lilypads in the river */
    set_t(buf, 5,  10, TILE_LILYPAD);
    set_t(buf, 8,  16, TILE_LILYPAD);
    set_t(buf, 4,  21, TILE_LILYPAD);
    set_t(buf, 23, 12, TILE_LILYPAD);
    set_t(buf, 26, 19, TILE_LILYPAD);
    set_t(buf, 22, 23, TILE_LILYPAD);

    /* 2. North & South Riverbank Trees (leaving x=14..17 open on both ends) */
    for (x = 0; x < MAP_W; x += 2) {
        if (x < 12 || x >= 20) {
            place_tree_b3(buf, x, 0);
            place_tree_b3(buf, x, 2);
            place_tree_b3(buf, x, 28);
            place_tree_b3(buf, x, 30);
        }
    }
    place_tree_b3(buf, 10, 4);
    place_tree_b3(buf, 20, 4);
    place_tree_b3(buf, 10, 26);
    place_tree_b3(buf, 20, 26);

    /* 3. North & South Approach Paths (x=13..18) */
    fill_r(buf, 13, 0,  1, 6, TILE_PATH_W);
    fill_r(buf, 14, 0,  4, 6, TILE_PATH);
    fill_r(buf, 18, 0,  1, 6, TILE_PATH_E);
    fill_r(buf, 13, 26, 1, 6, TILE_PATH_W);
    fill_r(buf, 14, 26, 4, 6, TILE_PATH);
    fill_r(buf, 18, 26, 1, 6, TILE_PATH_E);

    /* 4. Burrowen Wooden Bridge (x=12..19, y=6..25): 6-tile wide playable arena! */
    for (y = 6; y <= 25; y++) {
        set_t(buf, 12, y, TILE_BRIDGE_RAIL_L);
        fill_r(buf, 13, y, 6, 1, TILE_BRIDGE_PLANK);
        set_t(buf, 19, y, TILE_BRIDGE_RAIL_R);
    }

    /* 5. Bramblos North Gate Archway & Signs */
    set_t(buf, 13, 3, TILE_ARCH_L);
    set_t(buf, 18, 3, TILE_ARCH_R);
    set_t(buf, 12, 4, TILE_SIGN);   /* North sign: "NEXT STOP: BRAMBLOS!" */
    set_t(buf, 12, 27, TILE_SIGN);  /* South sign: "BURROWEN BRIDGE" */
    set_t(buf, 19, 27, TILE_FLOWERS);
    set_t(buf, 19, 4,  TILE_FLOWERS);
}

static void build_bramblos_camp_b3(uint8_t *buf) {
    uint8_t x, y;

    /* 1. Deep PNW pine-needle forest floor with lush ferns (distinct from Burrowen!) */
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            uint8_t h = (uint8_t)((x * 5 + y * 9) & 15);
            if (h == 2 || h == 11) {
                set_t(buf, x, y, TILE_FERN);
            } else {
                set_t(buf, x, y, TILE_PINE_FLOOR);
            }
        }
    }

    /* 2. Dense 3-tier evergreen pine forest perimeter (open south & north trails) */
    for (x = 0; x < MAP_W; x += 2) {
        if (x < 12 || x >= 20) {
            place_pine_b3(buf, x, 0);
            place_pine_b3(buf, x, 2);
            place_pine_b3(buf, x, 28);
            place_pine_b3(buf, x, 30);
        }
    }
    for (y = 4; y < 28; y += 2) {
        place_pine_b3(buf, 0,  y);
        place_pine_b3(buf, 2,  y);
        place_pine_b3(buf, 28, y);
        place_pine_b3(buf, 30, y);
    }
    /* Extra evergreen pines & bramble thickets framing camp */
    place_pine_b3(buf, 4,  4);
    place_pine_b3(buf, 6,  4);
    place_pine_b3(buf, 8,  4);
    place_pine_b3(buf, 24, 4);
    place_pine_b3(buf, 26, 4);
    place_pine_b3(buf, 4,  26);
    place_pine_b3(buf, 26, 26);
    set_t(buf, 5,  7,  TILE_BRAMBLE);
    set_t(buf, 26, 7,  TILE_BRAMBLE);
    set_t(buf, 25, 25, TILE_BRAMBLE);
    set_t(buf, 11, 6,  TILE_BRAMBLE);
    set_t(buf, 20, 7,  TILE_BRAMBLE);

    /* 3. Woodland pine-needle dirt trail & central campfire clearing */
    fill_r(buf, 13, 0,  1, 32, TILE_PATH_W);
    fill_r(buf, 14, 0,  4, 32, TILE_MOSS_DIRT);
    fill_r(buf, 18, 0,  1, 32, TILE_PATH_E);

    /* Central campfire clearing (x=10..21, y=10..19) */
    fill_r(buf, 10, 10, 12, 10, TILE_MOSS_DIRT);
    fill_r(buf, 13, 13, 6,  5,  TILE_CAMP_HEARTH);
    /* Dirt tent pads under both tents so tent corners blend seamlessly */
    fill_r(buf, 6,  8,  4,  4,  TILE_MOSS_DIRT);
    fill_r(buf, 22, 8,  4,  4,  TILE_MOSS_DIRT);
    /* Dirt patch beside hedgehogs for overturned PASTE(TM) buckets */
    fill_r(buf, 20, 17, 4,  4,  TILE_MOSS_DIRT);

    /* Woodland spur west to Pillowhead's Bramblos couch clearing (x=5..13, y=23..25) */
    fill_r(buf, 5, 23, 9, 3, TILE_MOSS_DIRT);

    /* 4. North Ravine Trail Exit (OPEN to Milestone 4 Scene 2: North Trail Ravine!) */
    set_t(buf, 13, 4, TILE_ARCH_L);
    set_t(buf, 18, 4, TILE_ARCH_R);
    set_t(buf, 12, 5, TILE_SIGN);   /* North Trail Ravine sign */

    /* 5. South Entrance Archway back to Burrowen Bridge */
    set_t(buf, 13, 29, TILE_ARCH_L);
    set_t(buf, 18, 29, TILE_ARCH_R);

    /* 6. Laminated Corporate Notice Sign along entrance path */
    set_t(buf, 19, 24, TILE_SIGN);

    /* 7. Pillowhead's Bramblos Couch Clearing (SW, right off bridge entrance!) */
    fill_r(buf, 5, 24, 6, 1, TILE_PORCH);
    set_t(buf, 5, 23, TILE_COFFEE);
    set_t(buf, 6, 22, TILE_COUCH_TL);
    set_t(buf, 7, 22, TILE_COUCH_TM);
    set_t(buf, 8, 22, TILE_COUCH_TR);
    set_t(buf, 6, 23, TILE_COUCH_BL);
    set_t(buf, 7, 23, TILE_COUCH_BM);
    set_t(buf, 8, 23, TILE_COUCH_BR);
    /* Empty wooden crate beside him where his TV used to sit */
    set_t(buf, 9, 22, TILE_EMPTY_CRATE);
    set_t(buf, 9, 23, TILE_EMPTY_CRATE);
    set_t(buf, 4, 22, TILE_FERN);
    set_t(buf, 10, 22, TILE_STUMP);

    /* 8. Two Campground Tents flanking the campfire clearing */
    place_tent_b3(buf, 7,  9);
    place_tent_b3(buf, 23, 9);

    /* 9. Crackling Campfire, Rustic Log Benches, Stumps, Hearth Rocks & PASTE(TM) Jars */
    set_t(buf, 15, 15, TILE_CAMPFIRE);
    set_t(buf, 16, 15, TILE_CAMPFIRE);
    set_t(buf, 15, 17, TILE_LOG_BENCH);
    set_t(buf, 16, 17, TILE_LOG_BENCH);
    set_t(buf, 15, 12, TILE_LOG_BENCH);
    set_t(buf, 16, 12, TILE_LOG_BENCH);
    /* Open PASTE(TM) jars right beside Alexander & Brad's campfire */
    set_t(buf, 14, 15, TILE_PASTE_JAR);
    set_t(buf, 17, 15, TILE_PASTE_JAR);
    /* Cut tree stumps & mountain boulders framing the clearing */
    set_t(buf, 10, 10, TILE_STUMP);
    set_t(buf, 21, 10, TILE_STUMP);
    set_t(buf, 10, 19, TILE_CAMP_ROCK);
    set_t(buf, 11, 21, TILE_STUMP);
    set_t(buf, 20, 25, TILE_CAMP_ROCK);

    /* 10. Overturned PASTE(TM) buckets/jars beside the Campfire Hedgehogs (SE of fire) */
    set_t(buf, 20, 17, TILE_PASTE_JAR);
    set_t(buf, 22, 20, TILE_PASTE_JAR);
    set_t(buf, 23, 18, TILE_PASTE_CRATE);

    /* 11. Corporate Encroachment: Pale/Dry 3-Tier Tapped Pines + Varied Snaking Hoses + 16x16 Bulk Drums */
    /* West station 1: sagging curved hose straight to drum */
    place_tapped_pine_b3(buf, 4, 13);
    set_t(buf, 6, 14, TILE_SAP_HOSE_WAVE);
    place_drum_b3(buf, 7, 13);

    /* West station 2: staggered east, hose bends down & right into lower drum */
    place_tapped_pine_b3(buf, 5, 17);
    set_t(buf, 7, 18, TILE_SAP_HOSE_RD);
    set_t(buf, 7, 19, TILE_SAP_HOSE_DR);
    place_drum_b3(buf, 8, 18);

    /* East station 1: longer S-curve hose dropping down into drum */
    place_tapped_pine_b3(buf, 23, 12);
    set_t(buf, 25, 13, TILE_SAP_HOSE_RD);
    set_t(buf, 25, 14, TILE_SAP_HOSE_V);
    set_t(buf, 25, 15, TILE_SAP_HOSE_DR);
    place_drum_b3(buf, 26, 14);

    /* East station 2: longer sagging 2-tile run to drum */
    place_tapped_pine_b3(buf, 22, 21);
    set_t(buf, 24, 22, TILE_SAP_HOSE_WAVE);
    set_t(buf, 25, 22, TILE_SAP_HOSE);
    place_drum_b3(buf, 26, 21);

    /* NE station: hose bends down & right into drum */
    place_tapped_pine_b3(buf, 21, 5);
    set_t(buf, 23, 6, TILE_SAP_HOSE_RD);
    set_t(buf, 23, 7, TILE_SAP_HOSE_DR);
    place_drum_b3(buf, 24, 6);
}

static void build_bramblos_ravine_b3(uint8_t *buf, uint8_t bridge_dropped) {
    uint8_t x, y;

    /* 1. Deep PNW pine-needle forest floor with lush ferns */
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            uint8_t h = (uint8_t)((x * 7 + y * 5) & 15);
            if (h == 3 || h == 12) {
                set_t(buf, x, y, TILE_FERN);
            } else {
                set_t(buf, x, y, TILE_PINE_FLOOR);
            }
        }
    }

    /* 2. Dense 3-tier evergreen pine forest perimeter */
    for (x = 0; x < MAP_W; x += 2) {
        place_pine_b3(buf, x, 0);
        place_pine_b3(buf, x, 2);
        if (x < 12 || x >= 20) {
            place_pine_b3(buf, x, 28);
            place_pine_b3(buf, x, 30);
        }
    }
    for (y = 4; y < 28; y += 2) {
        place_pine_b3(buf, 0,  y);
        place_pine_b3(buf, 2,  y);
        if (y < 6 || y >= 11) {
            place_pine_b3(buf, 28, y);
            place_pine_b3(buf, 30, y);
        }
    }
    /* Framing pines & boulders */
    place_pine_b3(buf, 4,  4);
    place_pine_b3(buf, 6,  4);
    place_pine_b3(buf, 24, 4);
    place_pine_b3(buf, 26, 4);
    place_pine_b3(buf, 4,  24);
    place_pine_b3(buf, 26, 24);
    set_t(buf, 5,  10, TILE_CAMP_ROCK);
    set_t(buf, 5,  22, TILE_STUMP);
    set_t(buf, 25, 19, TILE_STUMP);

    /* 3. South Entrance Trail + Near Bank & Far Ledge clearings + East Exit Trail */
    fill_r(buf, 13, 12, 1, 20, TILE_PATH_W);
    fill_r(buf, 14, 12, 4, 20, TILE_MOSS_DIRT);
    fill_r(buf, 18, 12, 1, 20, TILE_PATH_E);

    /* Wide near-bank clearing south of ravine (x=8..23, y=16..22) */
    fill_r(buf, 8, 16, 16, 7, TILE_MOSS_DIRT);
    /* Wide far-ledge clearing north of ravine (x=8..23, y=6..11) */
    fill_r(buf, 8, 6,  16, 6, TILE_MOSS_DIRT);
    /* East Exit Trail off the far ledge -> MAP_BRAMBLOS_YARD (x=24..31, y=7..10) */
    fill_r(buf, 24, 7, 8, 4, TILE_MOSS_DIRT);

    /* 4. Deep 2-Logical-Tile (4x8 = 32px) Forest Ravine spanning edge-to-edge (x=0..31, y=12..15) */
    fill_r(buf, 0, 12, MAP_W, 1, TILE_RAVINE_TOP);
    fill_r(buf, 0, 13, MAP_W, 2, TILE_RAVINE_VOID);
    fill_r(buf, 0, 15, MAP_W, 1, TILE_RAVINE_BOT);

    /* Dismantled bridge posts on both near & far banks */
    set_t(buf, 13, 11, TILE_RAVINE_POST);
    set_t(buf, 18, 11, TILE_RAVINE_POST);
    set_t(buf, 13, 16, TILE_RAVINE_POST);
    set_t(buf, 18, 16, TILE_RAVINE_POST);

    /* 5. Chunky 16x16 (2x2) Bridge-Release Floor Switch on the Far Ledge (x=19..20, y=8..9) */
    if (bridge_dropped) {
        set_t(buf, RAVINE_SWITCH_TX,     RAVINE_SWITCH_TY - 1, TILE_SWITCH_DN);
        set_t(buf, RAVINE_SWITCH_TX + 1, RAVINE_SWITCH_TY - 1, TILE_SWITCH_DN_TR);
        set_t(buf, RAVINE_SWITCH_TX,     RAVINE_SWITCH_TY,     TILE_SWITCH_DN_BL);
        set_t(buf, RAVINE_SWITCH_TX + 1, RAVINE_SWITCH_TY,     TILE_SWITCH_DN_BR);
        fill_r(buf, 14, RAVINE_BRIDGE_Y_TOP, 4, 4, TILE_LOG_BRIDGE);
    } else {
        set_t(buf, RAVINE_SWITCH_TX,     RAVINE_SWITCH_TY - 1, TILE_SWITCH_UP);
        set_t(buf, RAVINE_SWITCH_TX + 1, RAVINE_SWITCH_TY - 1, TILE_SWITCH_UP_TR);
        set_t(buf, RAVINE_SWITCH_TX,     RAVINE_SWITCH_TY,     TILE_SWITCH_UP_BL);
        set_t(buf, RAVINE_SWITCH_TX + 1, RAVINE_SWITCH_TY,     TILE_SWITCH_UP_BR);
    }

    /* 6. Near-bank contractor sign + PASTE(TM) encroachment props (on green pine floor!) */
    set_t(buf, 11, 17, TILE_SIGN);
    place_tapped_pine_b3(buf, 4, 18);
    set_t(buf, 6, 19, TILE_SAP_HOSE_RD);
    place_drum_b3(buf, 6, 20);

    /* Far-ledge PASTE(TM) tapped pine & 16x16 drum on green pine floor + jar on clearing edge */
    place_tapped_pine_b3(buf, 4, 6);
    set_t(buf, 6, 7, TILE_SAP_HOSE_RD);
    place_drum_b3(buf, 6, 8);
    set_t(buf, 9, 7, TILE_PASTE_JAR);

    /* 7. East Bulk Depot Trail Exit -> MAP_BRAMBLOS_YARD (Milestone 5) */
    set_t(buf, 27, 6,  TILE_ARCH_L);
    set_t(buf, 27, 11, TILE_ARCH_R);
    set_t(buf, 24, 6,  TILE_SIGN);

    /* 8. South Archway back to Bramblos Base Camp */
    set_t(buf, 13, 29, TILE_ARCH_L);
    set_t(buf, 18, 29, TILE_ARCH_R);
}

void map_build_banked(uint8_t map_id, uint8_t rift_state, uint8_t bridge_dropped, uint8_t *buf) BANKED {
    if (map_id == MAP_BUNGALOW) {
        build_bungalow_b3(buf);
    } else if (map_id == MAP_MARKET) {
        build_market_b3(buf, rift_state);
    } else if (map_id == MAP_BRIDGE) {
        build_bridge_b3(buf);
    } else if (map_id == MAP_BRAMBLOS_CAMP) {
        build_bramblos_camp_b3(buf);
    } else if (map_id == MAP_BRAMBLOS_RAVINE) {
        build_bramblos_ravine_b3(buf, bridge_dropped);
    } else {
        build_burrowen_b3(buf);
    }
}

void map_fill_attrs_banked(const uint8_t *buf, uint8_t *attr_row, uint8_t y) BANKED {
    uint8_t x;
    uint16_t row_off = (uint16_t)y * MAP_W;
    for (x = 0; x < MAP_W; x++) {
        attr_row[x] = tile_palette_b3(buf[row_off + x]);
    }
}

uint8_t map_is_solid_px_banked(const uint8_t *buf, uint8_t map_id,
                               uint8_t megaphone_heard, uint8_t fluffy_cleared,
                               uint8_t rift_state,
                               int16_t ravine_hh_x, int16_t ravine_hh_y,
                               int16_t px, int16_t py) BANKED {
    uint8_t tx, ty, t;
    if (px < 0 || py < 0 || px >= MAP_W * 8 || py >= MAP_H * 8) return 1;

    if (map_id == MAP_BRIDGE) {
        /* Dead upside-down Fluffy on east side of bridge (unreachable before boss triggers) */
        if (px >= 134 && px < 154 && py >= 96 && py < 114) {
            return 1;
        }
    }

    if (map_id == MAP_BURROWEN) {
        if (px >= HEDGEHOG_X + 2 && px < HEDGEHOG_X + 14 &&
            py >= HEDGEHOG_Y + 7 && py < HEDGEHOG_Y + 14) {
            return 1;
        }
        if (megaphone_heard) {
            if (!fluffy_cleared) {
                if (px >= 112 && px < 144 && py < 32) return 1;
            } else {
                if (px >= FLUFFY_ASIDE_X + 2 && px < FLUFFY_ASIDE_X + 22 &&
                    py >= FLUFFY_ASIDE_Y + 8 && py < FLUFFY_ASIDE_Y + 24) {
                    return 1;
                }
            }
        }
    } else if (map_id == MAP_MARKET) {
        if (rift_state == RIFT_NONE) {
            if (px >= TOWNIE1_X + 2 && px < TOWNIE1_X + 14 &&
                py >= TOWNIE1_Y + 6 && py < TOWNIE1_Y + 15) return 1;
            if (px >= TOWNIE2_X + 2 && px < TOWNIE2_X + 14 &&
                py >= TOWNIE2_Y + 6 && py < TOWNIE2_Y + 15) return 1;
            if (px >= TOWNIE3_X + 2 && px < TOWNIE3_X + 14 &&
                py >= TOWNIE3_Y + 6 && py < TOWNIE3_Y + 15) return 1;
        }
    } else if (map_id == MAP_BRAMBLOS_CAMP) {
        /* Alexander & Brad around the campfire */
        if (px >= CAMP_ALEXANDER_X + 2 && px < CAMP_ALEXANDER_X + 14 &&
            py >= CAMP_ALEXANDER_Y + 8 && py < CAMP_ALEXANDER_Y + 23) return 1;
        if (px >= CAMP_BRAD_X + 2 && px < CAMP_BRAD_X + 14 &&
            py >= CAMP_BRAD_Y + 8 && py < CAMP_BRAD_Y + 23) return 1;
        /* Campfire Hedgehogs */
        if (px >= CAMP_HH1_X + 2 && px < CAMP_HH1_X + 14 &&
            py >= CAMP_HH1_Y + 6 && py < CAMP_HH1_Y + 15) return 1;
        if (px >= CAMP_HH2_X + 2 && px < CAMP_HH2_X + 14 &&
            py >= CAMP_HH2_Y + 6 && py < CAMP_HH2_Y + 15) return 1;
    } else if (map_id == MAP_BRAMBLOS_RAVINE) {
        /* Launchable napping hedgehog on the ravine bank */
        if (px >= ravine_hh_x + 2 && px < ravine_hh_x + 14 &&
            py >= ravine_hh_y + 7 && py < ravine_hh_y + 15) {
            return 1;
        }
    }

    tx = (uint8_t)(px >> 3);
    ty = (uint8_t)(py >> 3);
    t = buf[(uint16_t)ty * MAP_W + tx];
    if ((t >= TILE_GRASS && t <= TILE_COBBLE) ||
        t == TILE_PORCH || t == TILE_INT_FLOOR ||
        t == TILE_RUG || t == TILE_DOORMAT ||
        t == TILE_BRIDGE_PLANK || t == TILE_RIFT_PATCH ||
        t == TILE_PINE_FLOOR || t == TILE_FERN ||
        t == TILE_MOSS_DIRT || t == TILE_CAMP_HEARTH ||
        t == TILE_SWITCH_UP || t == TILE_SWITCH_DN ||
        (t >= TILE_SWITCH_UP_TR && t <= TILE_SWITCH_DN_BR) ||
        t == TILE_LOG_BRIDGE) {
        return 0;
    }
    return 1;
}

uint8_t map_check_interact_banked(const uint8_t *buf, uint8_t map_id,
                                  uint8_t megaphone_heard, uint8_t fluffy_met,
                                  uint8_t fluffy_cleared, uint8_t active_disguise,
                                  uint8_t rift_state,
                                  int16_t ravine_hh_x, int16_t ravine_hh_y,
                                  int16_t px, int16_t py) BANKED {
    uint8_t tx, ty, t;
    if (px < 0 || py < 0 || px >= MAP_W * 8 || py >= MAP_H * 8) {
        return INTERACT_NONE;
    }

    tx = (uint8_t)(px >> 3);
    ty = (uint8_t)(py >> 3);
    t = buf[(uint16_t)ty * MAP_W + tx];

    if (map_id == MAP_BUNGALOW) {
        if ((tx == 6 || tx == 7) && (ty == 3 || ty == 4)) return INTERACT_POSTER;
        if (t == TILE_POSTER_L || t == TILE_POSTER_R) return INTERACT_POSTER;
        if (t == TILE_NIGHTSTAND || t == TILE_CORN_PHOTO ||
            (tx == 5 && (ty == 4 || ty == 5))) {
            return INTERACT_PHOTO;
        }
        if (t == TILE_MICROWAVE || t == TILE_SCORCH_WALL ||
            (tx == 14 && (ty == 4 || ty == 5))) {
            return INTERACT_MICROWAVE;
        }
        if (t == TILE_TABLE_L || t == TILE_TABLE_R ||
            (px >= HEDGEHOG_INT_X - 4 && px <= HEDGEHOG_INT_X + 20 &&
             py >= HEDGEHOG_INT_Y - 2 && py <= HEDGEHOG_INT_Y + 20)) {
            return INTERACT_TABLE_HEDGEHOG;
        }
        if (t >= TILE_BED_TL && t <= TILE_BED_BR) return INTERACT_BED;
        return INTERACT_NONE;
    }

    if (map_id == MAP_BRAMBLOS_CAMP) {
        /* Pillowhead on his Bramblos couch (plus coffee mug) */
        if ((t >= TILE_COUCH_TL && t <= TILE_COUCH_BR) || t == TILE_COFFEE ||
            (px >= CAMP_PILLOWHEAD_X - 6 && px <= CAMP_PILLOWHEAD_X + 22 &&
             py >= CAMP_PILLOWHEAD_Y - 4 && py <= CAMP_PILLOWHEAD_Y + 20)) {
            return INTERACT_PILLOWHEAD;
        }
        /* Empty wooden crate beside Pillowhead where his TV used to sit */
        if (t == TILE_EMPTY_CRATE) return INTERACT_EMPTY_CRATE;
        /* Alexander & Brad around the campfire */
        if (px >= CAMP_ALEXANDER_X - 6 && px <= CAMP_ALEXANDER_X + 22 &&
            py >= CAMP_ALEXANDER_Y && py <= CAMP_ALEXANDER_Y + 28) {
            return INTERACT_ALEXANDER;
        }
        if (px >= CAMP_BRAD_X - 6 && px <= CAMP_BRAD_X + 22 &&
            py >= CAMP_BRAD_Y && py <= CAMP_BRAD_Y + 28) {
            return INTERACT_BRAD;
        }
        /* Campfire Hedgehogs + overturned PASTE(TM) buckets beside them */
        if ((px >= CAMP_HH1_X - 6 && px <= CAMP_HH1_X + 22 &&
             py >= CAMP_HH1_Y - 4 && py <= CAMP_HH1_Y + 20) ||
            (px >= CAMP_HH2_X - 6 && px <= CAMP_HH2_X + 22 &&
             py >= CAMP_HH2_Y - 4 && py <= CAMP_HH2_Y + 20) ||
            (t == TILE_PASTE_CRATE)) {
            return INTERACT_CAMP_HEDGEHOG;
        }
        /* Laminated Corporate Notice Sign vs North Ravine Trail Sign */
        if (t == TILE_SIGN) {
            if (ty < 12) return INTERACT_RAVINE_BLOCK;
            return INTERACT_CAMP_NOTICE;
        }
        if (t == TILE_BRAMBLE) return INTERACT_RAVINE_BLOCK;
        if (t == TILE_PASTE_DRUM || t == TILE_SAP_HOSE ||
            (t >= TILE_PASTE_DRUM_TR && t <= TILE_PASTE_DRUM_BR)) return INTERACT_PASTE_DRUM;
        if (t >= TILE_TAPPED_TL && t <= TILE_TAPPED_BR) return INTERACT_TAPPED_TREE;
        if (t >= TILE_TENT_TL && t <= TILE_TENT_BR) return INTERACT_TENT;
        if (t == TILE_CAMPFIRE || t == TILE_PASTE_JAR) return INTERACT_CAMPFIRE;
        return INTERACT_NONE;
    }

    if (map_id == MAP_BRAMBLOS_RAVINE) {
        if (px >= ravine_hh_x - 6 && px <= ravine_hh_x + 22 &&
            py >= ravine_hh_y - 4 && py <= ravine_hh_y + 20) {
            return INTERACT_RAVINE_HH;
        }
        if (t == TILE_SWITCH_UP || t == TILE_SWITCH_DN ||
            (t >= TILE_SWITCH_UP_TR && t <= TILE_SWITCH_DN_BR)) return INTERACT_RAVINE_SWITCH;
        if (t == TILE_SIGN) {
            if (ty < 10) return INTERACT_DEPOT_GATE;
            return INTERACT_RAVINE_SIGN;
        }
        if (t == TILE_BRAMBLE) return INTERACT_DEPOT_GATE;
        if (t == TILE_PASTE_DRUM || t == TILE_SAP_HOSE || t == TILE_SAP_HOSE_WAVE ||
            (t >= TILE_PASTE_DRUM_TR && t <= TILE_PASTE_DRUM_BR)) return INTERACT_PASTE_DRUM;
        if (t >= TILE_TAPPED_TL && t <= TILE_TAPPED_BR) return INTERACT_TAPPED_TREE;
        return INTERACT_NONE;
    }

    if (map_id == MAP_MARKET) {
        if (rift_state == RIFT_NONE) {
            if ((t >= TILE_PASTE_TOP_L && t <= TILE_PASTE_CTR_R) ||
                (px >= PASTERICK_X - 8 && px <= PASTERICK_X + 24 &&
                 py >= PASTERICK_Y && py <= PASTERICK_Y + 32)) {
                return INTERACT_PASTERICK;
            }
            if (px >= TOWNIE1_X - 4 && px <= TOWNIE1_X + 20 &&
                py >= TOWNIE1_Y - 2 && py <= TOWNIE1_Y + 18) return INTERACT_TOWNIE1;
            if (px >= TOWNIE2_X - 4 && px <= TOWNIE2_X + 20 &&
                py >= TOWNIE2_Y - 2 && py <= TOWNIE2_Y + 18) return INTERACT_TOWNIE2;
            if (px >= TOWNIE3_X - 4 && px <= TOWNIE3_X + 20 &&
                py >= TOWNIE3_Y - 2 && py <= TOWNIE3_Y + 18) return INTERACT_TOWNIE3;
        }
        if (t >= TILE_WRECK_TL && t <= TILE_WRECK_BR) return INTERACT_WRECK_BOOTH;
        if (t == TILE_EMPTY_CRATE) return INTERACT_EMPTY_CRATE;
        if (t == TILE_RIFT_PATCH) return INTERACT_RIFT_PATCH;
        if (t == TILE_PASTE_MAILBOX) return INTERACT_MAILBOX;
        if (t >= TILE_STALL_AWN_L && t <= TILE_STALL_CTR_R) {
            if (ty <= 10) return INTERACT_STALL_CORN;
            if (ty >= 20) return INTERACT_STALL_JAM;
            return (tx < 16) ? INTERACT_STALL_BREW : INTERACT_STALL_KNITS;
        }
        if ((t >= TILE_COUCH_TL && t <= TILE_COUCH_BR) || t == TILE_COFFEE) {
            return INTERACT_PILLOWHEAD;
        }
        if (t >= TILE_TV_TL && t <= TILE_TV_BR) return INTERACT_TV;
        if (t == TILE_SIGN) {
            return (ty < 15) ? INTERACT_PASTE_SIGN : INTERACT_MARKET_SIGN;
        }
        return INTERACT_NONE;
    }

    if (map_id == MAP_BRIDGE) {
        if (t == TILE_SIGN) {
            return (ty < 15) ? INTERACT_BRAMBLOS_SIGN : INTERACT_BRIDGE_SIGN;
        }
        if (px >= 124 && px <= 162 && py >= 86 && py <= 120) {
            return INTERACT_FLUFFY;
        }
        return INTERACT_NONE;
    }

    /* MAP_BURROWEN */
    if (megaphone_heard) {
        int16_t fx = fluffy_cleared ? FLUFFY_ASIDE_X : FLUFFY_GUARD_X;
        int16_t fy = fluffy_cleared ? FLUFFY_ASIDE_Y : FLUFFY_GUARD_Y;
        if (px >= fx - 6 && px <= fx + 30 && py >= fy - 4 && py <= fy + 28) {
            return INTERACT_FLUFFY;
        }
        if (!fluffy_cleared && ty <= 3 && tx >= 14 && tx <= 17) {
            return INTERACT_FLUFFY;
        }
    }

    if (fluffy_met) {
        if (active_disguise != DISGUISE_TAXI &&
            px >= PROP_TAXI_X - 4 && px <= PROP_TAXI_X + 12 &&
            py >= PROP_TAXI_Y - 4 && py <= PROP_TAXI_Y + 12) return INTERACT_DISG_TAXI;
        if (active_disguise != DISGUISE_DUCK &&
            px >= PROP_DUCK_X - 4 && px <= PROP_DUCK_X + 12 &&
            py >= PROP_DUCK_Y - 4 && py <= PROP_DUCK_Y + 12) return INTERACT_DISG_DUCK;
        if (active_disguise != DISGUISE_PENCIL &&
            px >= PROP_PENCIL_X - 4 && px <= PROP_PENCIL_X + 12 &&
            py >= PROP_PENCIL_Y - 4 && py <= PROP_PENCIL_Y + 12) return INTERACT_DISG_PENCIL;
        if (active_disguise != DISGUISE_BANANA &&
            px >= PROP_BANANA_X - 4 && px <= PROP_BANANA_X + 12 &&
            py >= PROP_BANANA_Y - 4 && py <= PROP_BANANA_Y + 12) return INTERACT_DISG_BANANA;
    }

    if (px >= HEDGEHOG_X - 4 && px <= HEDGEHOG_X + 20 &&
        py >= HEDGEHOG_Y - 2 && py <= HEDGEHOG_Y + 18) {
        return INTERACT_HEDGEHOG;
    }

    if (t >= TILE_COUCH_TL && t <= TILE_COUCH_BR) return INTERACT_PILLOWHEAD;
    if (t == TILE_COFFEE) return INTERACT_PILLOWHEAD;
    if (t >= TILE_TV_TL && t <= TILE_TV_BR) return INTERACT_TV;
    if (t == TILE_SIGN) return INTERACT_SIGNPOST;
    if (t == TILE_DOOR_TOP || t == TILE_DOOR_BOT || t == TILE_MAILBOX) {
        return INTERACT_HOUSE;
    }
    if (t == TILE_ARCH_L || t == TILE_ARCH_R || (ty <= 1 && tx >= 14 && tx <= 17)) {
        return INTERACT_NORTH_EXIT;
    }
    return INTERACT_NONE;
}
