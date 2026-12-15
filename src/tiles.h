#ifndef TILES_H
#define TILES_H

#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

/* Font & UI Tile Indices (0..59) */
#define TILE_SPACE       0
#define TILE_ARROW      47
#define TILE_HEART      48
#define TILE_BOX_TL     51
#define TILE_BOX_T      52
#define TILE_BOX_TR     53
#define TILE_BOX_L      54
#define TILE_BOX_R      55
#define TILE_BOX_BL     56
#define TILE_BOX_B      57
#define TILE_BOX_BR     58
#define TILE_ACCENT     59

/* Burrowen World Tile Indices (60..97) */
#define TILE_GRASS      60
#define TILE_FLOWERS    61
#define TILE_PATH       62
#define TILE_COBBLE     63
#define TILE_TREE_TL    64
#define TILE_TREE_TR    65
#define TILE_TREE_BL    66
#define TILE_TREE_BR    67
#define TILE_HEDGE      68
#define TILE_FENCE_H    69
#define TILE_FENCE_POST 70
#define TILE_ROOF_L     71
#define TILE_ROOF_M     72
#define TILE_ROOF_R     73
#define TILE_WALL       74
#define TILE_WINDOW     75
#define TILE_DOOR_TOP   76
#define TILE_DOOR_BOT   77
#define TILE_PORCH      78
#define TILE_WALL_R     79
#define TILE_COUCH_TL   80
#define TILE_COUCH_TM   81
#define TILE_COUCH_TR   82
#define TILE_COUCH_BL   83
#define TILE_COUCH_BM   84
#define TILE_COUCH_BR   85
#define TILE_TV_TL      86
#define TILE_TV_TR      87
#define TILE_TV_BL      88
#define TILE_TV_BR      89
#define TILE_COFFEE     90
#define TILE_SIGN       91
#define TILE_WATER      92
#define TILE_LILYPAD    93
#define TILE_ARCH_L     94
#define TILE_ARCH_R     95
#define TILE_MAILBOX    96
#define TILE_STAR       97

#define BG_TILE_COUNT   98
#define SPR_TILE_COUNT  32

/* Sprite Tile Offsets (each 16x16 frame = 4 tiles: TL, TR, BL, BR) */
#define SPR_KORNDY_F0      0
#define SPR_KORNDY_F1      4
#define SPR_PORKY_F0       8
#define SPR_PORKY_F1      12
#define SPR_PILLOWHEAD_F0 16
#define SPR_PILLOWHEAD_F1 20
#define SPR_HEDGEHOG_F0   24
#define SPR_HEDGEHOG_F1   28

/* Background CGB Palette Indices */
#define PAL_UI          0
#define PAL_GRASS       1
#define PAL_WOOD        2
#define PAL_HOUSE       3
#define PAL_COUCH       4
#define PAL_TV          5
#define PAL_WATER       6
#define PAL_TITLE       7

/* Sprite (OBJ) CGB Palette Indices */
#define OPAL_KORNDY     0
#define OPAL_PORKY      1
#define OPAL_PILLOWHEAD 2
#define OPAL_HEDGEHOG   3

extern const uint8_t bg_tiles[BG_TILE_COUNT * 16];
extern const uint8_t spr_tiles[SPR_TILE_COUNT * 16];
extern const palette_color_t bg_palettes[8 * 4];
extern const palette_color_t spr_palettes[4 * 4];

uint8_t char_to_tile(char c);

#endif
