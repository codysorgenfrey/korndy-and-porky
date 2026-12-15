#include "map_burrowen.h"
#include "tiles.h"
#include <gb/gb.h>
#include <gb/cgb.h>

static uint8_t burrowen_map[MAP_W * MAP_H];
static uint8_t active_map = MAP_BUNGALOW;

static void set_tile(uint8_t x, uint8_t y, uint8_t t) {
    if (x < MAP_W && y < MAP_H) {
        burrowen_map[(uint16_t)y * MAP_W + x] = t;
    }
}

static void map_fill_rect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t t) {
    uint8_t ix, iy;
    for (iy = y; iy < y + h; iy++) {
        for (ix = x; ix < x + w; ix++) {
            set_tile(ix, iy, t);
        }
    }
}

static void place_tree(uint8_t x, uint8_t y) {
    set_tile(x,     y,     TILE_TREE_TL);
    set_tile(x + 1, y,     TILE_TREE_TR);
    set_tile(x,     y + 1, TILE_TREE_BL);
    set_tile(x + 1, y + 1, TILE_TREE_BR);
}

static uint8_t tile_palette(uint8_t t) {
    if (t >= TILE_GRASS && t <= TILE_FLOWERS) return PAL_GRASS;
    if (t >= TILE_TREE_TL && t <= TILE_HEDGE) return PAL_GRASS;
    if ((t >= TILE_PATH && t <= TILE_COBBLE) ||
        t == TILE_FENCE_H || t == TILE_FENCE_POST ||
        t == TILE_DOOR_TOP || t == TILE_DOOR_BOT ||
        t == TILE_PORCH || t == TILE_COFFEE ||
        t == TILE_SIGN || t == TILE_ARCH_L || t == TILE_ARCH_R ||
        t == TILE_INT_FLOOR || t == TILE_NIGHTSTAND ||
        t == TILE_TABLE_L || t == TILE_TABLE_R) {
        return PAL_WOOD;
    }
    if ((t >= TILE_ROOF_L && t <= TILE_WALL_R) ||
        t == TILE_MAILBOX || t == TILE_CHIMNEY ||
        t == TILE_INT_WALL || t == TILE_COUNTER || t == TILE_DOORMAT) {
        return PAL_HOUSE;
    }
    if (t == TILE_WINDOW || (t >= TILE_WATER && t <= TILE_LILYPAD)) {
        return PAL_WATER;
    }
    if ((t >= TILE_COUCH_TL && t <= TILE_COUCH_BR) ||
        (t >= TILE_BED_TL && t <= TILE_BED_BR)) {
        return PAL_COUCH;
    }
    if (t == TILE_CORN_PHOTO) return PAL_GRASS;
    if ((t >= TILE_TV_TL && t <= TILE_TV_BR) ||
        t == TILE_MICROWAVE || t == TILE_SCORCH_WALL) {
        return PAL_TV;
    }
    if (t == TILE_RUG || t == TILE_POSTER_L || t == TILE_POSTER_R || t == TILE_BLACK) {
        return PAL_TITLE;
    }
    return PAL_UI;
}

static void map_bungalow_init(void) {
    /* 1. Outer black void (entire 32x32 map) */
    map_fill_rect(0, 0, MAP_W, MAP_H, TILE_BLACK);

    /* 2. Cozy 16x14 room walls & warm wood plank floor (x=2..17, y=2..15) */
    map_fill_rect(2, 2, 16, 14, TILE_INT_WALL_TOP);
    map_fill_rect(3, 3, 14, 2,  TILE_INT_WALL);
    map_fill_rect(3, 5, 14, 10, TILE_INT_FLOOR);

    /* 3. Back wall decor: Framed Cornfield Photo + Heavy Metal Poster + Window + Scorch Stain */
    set_tile(5,  4, TILE_CORN_PHOTO);
    set_tile(6,  4, TILE_POSTER_L);
    set_tile(7,  4, TILE_POSTER_R);
    set_tile(9,  3, TILE_WINDOW);
    set_tile(10, 3, TILE_WINDOW);
    set_tile(14, 4, TILE_SCORCH_WALL);

    /* 4. Korndy's Bed (x=3..4, y=5..6) & Nightstand beneath Cornfield Photo (x=5, y=5) */
    set_tile(3, 5, TILE_BED_TL);
    set_tile(4, 5, TILE_BED_TR);
    set_tile(3, 6, TILE_BED_BL);
    set_tile(4, 6, TILE_BED_BR);
    set_tile(5, 5, TILE_NIGHTSTAND);

    /* 5. Kitchen Counter (x=12..16, y=5) with Scorched Microwave (x=14, y=5) */
    map_fill_rect(12, 5, 5, 1, TILE_COUNTER);
    set_tile(14, 5, TILE_MICROWAVE);

    /* 6. Loud Bright Yellow Rug (x=7..12, y=8..11) */
    map_fill_rect(7, 8, 6, 4, TILE_RUG);

    /* 7. Kitchen Table (x=13..14, y=10) - Tiny Hedgehog sprite sits on top! */
    set_tile(13, 10, TILE_TABLE_L);
    set_tile(14, 10, TILE_TABLE_R);

    /* 8. Front Door Exit Mat (x=9..10, y=14..15) */
    set_tile(9,  14, TILE_DOORMAT);
    set_tile(10, 14, TILE_DOORMAT);
    set_tile(9,  15, TILE_DOORMAT);
    set_tile(10, 15, TILE_DOORMAT);
}

static void map_burrowen_init(void) {
    uint8_t x, y;

    /* 1. Base sunny grass with subtle natural clover/tuft variation */
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            if (((x * 7 + y * 13) & 7) == 0) {
                set_tile(x, y, TILE_GRASS_TUFT);
            } else {
                set_tile(x, y, TILE_GRASS);
            }
        }
    }

    /* 2. Perimeter trees (2x2), leaving North Exit open at x=14..17 */
    for (x = 0; x < MAP_W; x += 2) {
        if (x < 14 || x >= 18) {
            place_tree(x, 0);
        }
        place_tree(x, MAP_H - 2);
    }
    for (y = 2; y < MAP_H - 2; y += 2) {
        place_tree(0, y);
        place_tree(MAP_W - 2, y);
    }

    /* 3. Bordered Walking Paths (Pokemon Crystal style) */
    /* North-South Main Path toward Farmers Market (x=14..17) */
    map_fill_rect(14, 0, 1, 24, TILE_PATH_W);
    map_fill_rect(15, 0, 2, 24, TILE_PATH);
    map_fill_rect(17, 0, 1, 24, TILE_PATH_E);

    /* East-West Path connecting Korndy's Bungalow to Pillowhead's Hangout */
    map_fill_rect(6, 13, 20, 1, TILE_PATH_N);
    map_fill_rect(6, 14, 20, 1, TILE_PATH);
    map_fill_rect(6, 15, 20, 1, TILE_PATH_S);
    set_tile(6, 14, TILE_PATH_W);
    set_tile(25, 14, TILE_PATH_E);

    /* Central Plaza cobblestone highlight */
    map_fill_rect(13, 13, 6, 4, TILE_COBBLE);

    /* Path from Korndy's front porch down to E-W path */
    map_fill_rect(7, 10, 1, 3, TILE_PATH_W);
    map_fill_rect(8, 10, 1, 3, TILE_PATH_E);
    set_tile(7, 13, TILE_PATH);
    set_tile(8, 13, TILE_PATH);

    /* Path up to Pillowhead's hangout */
    set_tile(21, 12, TILE_PATH_W);
    set_tile(22, 12, TILE_PATH);
    set_tile(23, 12, TILE_PATH);
    set_tile(24, 12, TILE_PATH_E);
    map_fill_rect(21, 13, 4, 1, TILE_PATH);

    /* South park stroll path */
    map_fill_rect(14, 23, 12, 1, TILE_PATH_N);
    map_fill_rect(14, 24, 12, 1, TILE_PATH_S);
    map_fill_rect(24, 15, 1, 9, TILE_PATH_W);
    map_fill_rect(25, 15, 1, 9, TILE_PATH_E);
    set_tile(24, 23, TILE_PATH);
    set_tile(15, 23, TILE_PATH);
    set_tile(16, 23, TILE_PATH);

    /* 4. North Exit Archway (Farmers Market Trail) */
    set_tile(13, 2, TILE_ARCH_L);
    set_tile(18, 2, TILE_ARCH_R);
    set_tile(12, 2, TILE_HEDGE);
    set_tile(19, 2, TILE_HEDGE);

    /* 5. Korndy's Cozy Bungalow (x=4..10, y=3..9) */
    set_tile(9, 3, TILE_CHIMNEY);
    set_tile(4, 4, TILE_ROOF_L);
    map_fill_rect(5, 4, 5, 1, TILE_ROOF_M);
    set_tile(10, 4, TILE_ROOF_R);
    set_tile(4, 5, TILE_ROOF_L);
    map_fill_rect(5, 5, 5, 1, TILE_ROOF_M);
    set_tile(10, 5, TILE_ROOF_R);

    map_fill_rect(4, 6, 1, 3, TILE_WALL);
    map_fill_rect(5, 6, 5, 3, TILE_WALL_M);
    map_fill_rect(10, 6, 1, 3, TILE_WALL_R);
    set_tile(5, 7, TILE_WINDOW);
    set_tile(9, 7, TILE_WINDOW);
    set_tile(7, 7, TILE_DOOR_TOP);
    set_tile(7, 8, TILE_DOOR_BOT);

    /* Front porch (walkable) + Mailbox */
    map_fill_rect(5, 9, 5, 1, TILE_PORCH);
    set_tile(10, 9, TILE_MAILBOX);
    set_tile(3, 8, TILE_HEDGE);
    set_tile(3, 9, TILE_HEDGE);

    /* 6. Pillowhead's Outdoor Couch Hangout (x=20..26, y=7..11) */
    map_fill_rect(20, 7, 7, 1, TILE_HEDGE);
    /* Cozy wooden porch deck right in front of couch & TV */
    map_fill_rect(20, 11, 6, 1, TILE_PORCH);
    /* Steaming Coffee Mug on Side Table */
    set_tile(20, 10, TILE_COFFEE);
    /* Plush 3x2 Outdoor Couch (Pillowhead sprite sits on top!) */
    set_tile(21, 9, TILE_COUCH_TL);
    set_tile(22, 9, TILE_COUCH_TM);
    set_tile(23, 9, TILE_COUCH_TR);
    set_tile(21, 10, TILE_COUCH_BL);
    set_tile(22, 10, TILE_COUCH_BM);
    set_tile(23, 10, TILE_COUCH_BR);
    /* CRT TV displaying Pink Pillow Girlfriend */
    set_tile(24, 9, TILE_TV_TL);
    set_tile(25, 9, TILE_TV_TR);
    set_tile(24, 10, TILE_TV_BL);
    set_tile(25, 10, TILE_TV_BR);

    /* 7. Wooden Signpost at Central Crossroads */
    set_tile(13, 12, TILE_SIGN);

    /* 8. Sparkling Burrowen Pond (SW: x=5..10, y=20..25) */
    map_fill_rect(5, 20, 6, 1, TILE_WATER_N);
    map_fill_rect(5, 21, 6, 5, TILE_WATER);
    set_tile(6, 22, TILE_LILYPAD);
    set_tile(9, 23, TILE_LILYPAD);
    set_tile(7, 24, TILE_LILYPAD);
    /* Cute wooden fence along north edge of pond */
    set_tile(4, 19, TILE_FENCE_POST);
    map_fill_rect(5, 19, 6, 1, TILE_FENCE_H);
    set_tile(11, 19, TILE_FENCE_POST);

    /* 9. Decorative Trees, Hedges & Sunny Flower Patches */
    place_tree(26, 3);
    place_tree(27, 18);
    place_tree(4, 27);
    place_tree(19, 26);

    set_tile(11, 5, TILE_FLOWERS);
    set_tile(12, 6, TILE_FLOWERS);
    set_tile(5, 11, TILE_FLOWERS);
    set_tile(6, 11, TILE_FLOWERS);
    set_tile(18, 17, TILE_FLOWERS);
    set_tile(20, 17, TILE_FLOWERS);
    set_tile(21, 16, TILE_FLOWERS);
    set_tile(19, 19, TILE_FLOWERS);
    set_tile(20, 19, TILE_FLOWERS);
    set_tile(12, 21, TILE_FLOWERS);
    set_tile(12, 22, TILE_FLOWERS);
    set_tile(8, 27, TILE_FLOWERS);
    set_tile(9, 27, TILE_FLOWERS);
    set_tile(22, 20, TILE_HEDGE);
    set_tile(22, 21, TILE_HEDGE);
    set_tile(17, 20, TILE_HEDGE);
}

static void map_upload_vram(void) {
    uint8_t attr_row[MAP_W];
    uint8_t x, y;

    VBK_REG = VBK_TILES;
    set_bkg_tiles(0, 0, MAP_W, MAP_H, burrowen_map);

    VBK_REG = VBK_ATTRIBUTES;
    for (y = 0; y < MAP_H; y++) {
        for (x = 0; x < MAP_W; x++) {
            attr_row[x] = tile_palette(burrowen_map[(uint16_t)y * MAP_W + x]);
        }
        set_bkg_tiles(0, y, MAP_W, 1, attr_row);
    }
    VBK_REG = VBK_TILES;
}

void map_load(uint8_t map_id) {
    active_map = map_id;
    if (map_id == MAP_BUNGALOW) {
        map_bungalow_init();
    } else {
        map_burrowen_init();
    }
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
        t == TILE_RUG || t == TILE_DOORMAT) {
        return 0;
    }
    return 1;
}

uint8_t map_is_solid_px(int16_t px, int16_t py) {
    uint8_t tx, ty;
    if (px < 0 || py < 0 || px >= MAP_W * 8 || py >= MAP_H * 8) return 1;

    /* Outdoor Hedgehog NPC foot hitbox (allows walking behind its upper quills) */
    if (active_map == MAP_BURROWEN &&
        px >= HEDGEHOG_X + 2 && px < HEDGEHOG_X + 14 &&
        py >= HEDGEHOG_Y + 7 && py < HEDGEHOG_Y + 14) {
        return 1;
    }

    tx = (uint8_t)(px >> 3);
    ty = (uint8_t)(py >> 3);
    return map_is_solid_tile(tx, ty);
}

uint8_t map_check_interact(int16_t px, int16_t py) {
    uint8_t tx, ty, t;
    if (px < 0 || py < 0 || px >= MAP_W * 8 || py >= MAP_H * 8) {
        return INTERACT_NONE;
    }

    tx = (uint8_t)(px >> 3);
    ty = (uint8_t)(py >> 3);
    t = burrowen_map[(uint16_t)ty * MAP_W + tx];

    if (active_map == MAP_BUNGALOW) {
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

    /* Burrowen Overworld: check outdoor Hedgehog sprite proximity */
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
