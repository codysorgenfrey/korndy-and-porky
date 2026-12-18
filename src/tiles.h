#ifndef TILES_H
#define TILES_H

#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

/* Font & UI Tile Indices (VRAM Bank 0: 0..61) */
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
#define TILE_BOX_DIV    60
#define TILE_STAR       61

/* Burrowen World Tile Indices (VRAM Bank 0: 62..106) */
#define TILE_GRASS      62
#define TILE_GRASS_TUFT 63
#define TILE_FLOWERS    64
#define TILE_PATH       65
#define TILE_PATH_N     66
#define TILE_PATH_S     67
#define TILE_PATH_W     68
#define TILE_PATH_E     69
#define TILE_COBBLE     70
#define TILE_TREE_TL    71
#define TILE_TREE_TR    72
#define TILE_TREE_BL    73
#define TILE_TREE_BR    74
#define TILE_HEDGE      75
#define TILE_FENCE_H    76
#define TILE_FENCE_POST 77
#define TILE_ROOF_L     78
#define TILE_ROOF_M     79
#define TILE_ROOF_R     80
#define TILE_WALL       81
#define TILE_WALL_M     82
#define TILE_WALL_R     83
#define TILE_WINDOW     84
#define TILE_DOOR_TOP   85
#define TILE_DOOR_BOT   86
#define TILE_PORCH      87
#define TILE_COUCH_TL   88
#define TILE_COUCH_TM   89
#define TILE_COUCH_TR   90
#define TILE_COUCH_BL   91
#define TILE_COUCH_BM   92
#define TILE_COUCH_BR   93
#define TILE_TV_TL      94
#define TILE_TV_TR      95
#define TILE_TV_BL      96
#define TILE_TV_BR      97
#define TILE_COFFEE     98
#define TILE_SIGN       99
#define TILE_WATER     100
#define TILE_WATER_N   101
#define TILE_LILYPAD   102
#define TILE_ARCH_L    103
#define TILE_ARCH_R    104
#define TILE_MAILBOX   105
#define TILE_CHIMNEY   106

/* Korndy's Bungalow Interior Tile Indices (VRAM Bank 0: 107..123) */
#define TILE_INT_FLOOR    107
#define TILE_INT_WALL     108
#define TILE_INT_WALL_TOP 109
#define TILE_RUG          110
#define TILE_BED_TL       111
#define TILE_BED_TR       112
#define TILE_BED_BL       113
#define TILE_BED_BR       114
#define TILE_POSTER_L     115
#define TILE_POSTER_R     116
#define TILE_NIGHTSTAND   117
#define TILE_COUNTER      118
#define TILE_MICROWAVE    119
#define TILE_TABLE_L      120
#define TILE_TABLE_R      121
#define TILE_DOORMAT      122
#define TILE_BLACK        123
#define TILE_CORN_PHOTO     124
#define TILE_SCORCH_WALL    125

/* Burrowen Farmers Market Tile Indices (VRAM Bank 0: 126..139) */
#define TILE_STALL_AWN_L    126
#define TILE_STALL_AWN_M    127
#define TILE_STALL_AWN_R    128
#define TILE_STALL_CTR_L    129
#define TILE_STALL_CTR_M    130
#define TILE_STALL_CTR_R    131
#define TILE_PASTE_TOP_L    132
#define TILE_PASTE_TOP_M    133
#define TILE_PASTE_TOP_R    134
#define TILE_PASTE_CTR_L    135
#define TILE_PASTE_CTR_M    136
#define TILE_PASTE_CTR_R    137
#define TILE_PASTE_CRATE    138
#define TILE_PASTE_MAILBOX  139

/* Milestone 3: Baseline Rift, Overturned Booth & Burrowen Bridge (VRAM Bank 0: 140..153) */
#define TILE_RIFT_L         140
#define TILE_RIFT_M         141
#define TILE_RIFT_R         142
#define TILE_RIFT_PATCH     143
#define TILE_WRECK_TL       144
#define TILE_WRECK_TM       145
#define TILE_WRECK_TR       146
#define TILE_WRECK_BL       147
#define TILE_WRECK_BM       148
#define TILE_WRECK_BR       149
#define TILE_EMPTY_CRATE    150
#define TILE_BRIDGE_PLANK   151
#define TILE_BRIDGE_RAIL_L  152
#define TILE_BRIDGE_RAIL_R  153
#define TILE_PINE_TL        154
#define TILE_PINE_TR        155
#define TILE_PINE_BL        156
#define TILE_PINE_BR        157
#define TILE_TAPPED_TL      158
#define TILE_TAPPED_TR      159
#define TILE_TAPPED_BL      160
#define TILE_TAPPED_BR      161
#define TILE_SAP_HOSE       162
#define TILE_PASTE_DRUM     163
#define TILE_TENT_TL        164
#define TILE_TENT_TR        165
#define TILE_TENT_BL        166
#define TILE_TENT_BR        167
#define TILE_CAMPFIRE       168
#define TILE_LOG_BENCH      169
#define TILE_PASTE_JAR      170
#define TILE_BRAMBLE        171
#define TILE_PINE_FLOOR     172
#define TILE_FERN           173
#define TILE_STUMP          174
#define TILE_MOSS_DIRT      175
#define TILE_CAMP_ROCK      176
#define TILE_CAMP_HEARTH    177
#define TILE_SAP_HOSE_WAVE  178
#define TILE_SAP_HOSE_RD    179
#define TILE_SAP_HOSE_V     180
#define TILE_SAP_HOSE_DR    181
#define TILE_RAVINE_TOP     182
#define TILE_RAVINE_VOID    183
#define TILE_RAVINE_BOT     184
#define TILE_SWITCH_UP      185
#define TILE_SWITCH_DN      186
#define TILE_LOG_BRIDGE     187
#define TILE_RAVINE_POST    188
#define TILE_PASTE_DRUM_TR  189
#define TILE_PASTE_DRUM_BL  190
#define TILE_PASTE_DRUM_BR  191
#define TILE_SWITCH_UP_TR   192
#define TILE_SWITCH_UP_BL   193
#define TILE_SWITCH_UP_BR   194
#define TILE_SWITCH_DN_TR   195
#define TILE_SWITCH_DN_BL   196
#define TILE_SWITCH_DN_BR   197
#define TILE_PASTE_PUDDLE   198
#define TILE_SWITCH_PASTE_TL 199
#define TILE_SWITCH_PASTE_TR 200
#define TILE_SWITCH_PASTE_BL 201
#define TILE_SWITCH_PASTE_BR 202
#define TILE_DEPOT_FLOOR    203
#define TILE_DEPOT_STRIPE   204
#define TILE_DOCK_TOP       205
#define TILE_DOCK_EDGE      206
#define TILE_CHUTE_L        207
#define TILE_CHUTE_M        208
#define TILE_CHUTE_R        209
#define TILE_CLIPBOARD      210
#define TILE_CART_L         211
#define TILE_CART_R         212
#define TILE_DEPOT_WALL     213
#define BG_TILE_COUNT       214

/* Sprite VRAM Bank 0 Layout (0..115 = 116 tiles) */
#define SPR_KORNDY_BASE      0   /* 40 tiles: 6 frames x 6 tiles (16x24) + 4 shoe tiles */
#define SPR_KORNDY_SHOES    36   /* 36=stand, 37=step, 38=side */
#define SPR_PORKY_BASE      40   /* 54 tiles: 6 frames x 9 tiles (24x24) */
#define SPR_PILLOWHEAD_BASE 94   /*  8 tiles: 2 frames x 4 tiles (16x16) */
#define SPR_HEDGEHOG_BASE  102   /*  8 tiles: 2 frames x 4 tiles (16x16) */
#define SPR_KORNDY_POPPED  110   /*  6 tiles: 1 frame x 6 tiles (16x24 Popped Korndy) */

/* Sprite VRAM Bank 1 Layout (0..58 = 59 tiles, selected via OAMF_BANK1 / 0x08) */
#define SPR1_FLUFFY_BASE     0   /* 18 tiles: 2 frames x 9 tiles (24x24) */
#define SPR1_PASTERICK_BASE 18   /* 18 tiles: 2 frames x 9 tiles (24x24) */
#define SPR1_DEPOT_CRATE    36   /*  4 tiles: 16x16 Heavy PASTE(TM) Crate */
#define SPR1_DEPOT_DRUM     40   /*  4 tiles: 16x16 Heavy PASTE(TM) Bulk Drum */
#define SPR1_DEPOT_SCOOTER  44   /*  4 tiles: 16x16 Sleek Beige PASTE(TM) Scooter */
#define SPR1_DEPOT_MUSHROOM 48   /*  6 tiles: 16x24 Atomic Mushroom Cloud */
#define SPR1_DISG_TAXI      54   /*  1 tile: 8x8 Checkered TAXI roof sign */
#define SPR1_DISG_DUCK_F    55   /*  1 tile: 8x8 Orange Duck Beak (front) */
#define SPR1_DISG_DUCK_S    56   /*  1 tile: 8x8 Orange Duck Beak (side) */
#define SPR1_DISG_PENCIL    57   /*  1 tile: 8x8 Giant Pink Pencil Eraser */
#define SPR1_DISG_BANANA    58   /*  1 tile: 8x8 Banana Peel + Sticker */
#define SPR1_PORKER         59   /*  1 tile: 8x8 Glistening Bacon Sandwich ("Porker") */
#define SPR1_BOOTH_L        60   /*  1 tile: 8x8 Carried PASTE Booth Left */
#define SPR1_BOOTH_M        61   /*  1 tile: 8x8 Carried PASTE Booth Mid */
#define SPR1_BOOTH_R        62   /*  1 tile: 8x8 Carried PASTE Booth Right */
#define SPR1_TV_BASE        63   /*  4 tiles: 16x16 Opaque Carried Pink Pillow TV Sprite */
#define SPR1_SNUGGLE_ARM    67   /*  1 tile: 8x8 Pillowhead's cozy 1-arm snuggle */
#define SPR1_ALEXANDER_BASE 68   /* 12 tiles: 2 frames x 6 tiles (16x24) */
#define SPR1_BRAD_BASE      80   /* 12 tiles: 2 frames x 6 tiles (16x24) */
#define SPR1_POP_BASE       92   /* 25 tiles: 5 x 16x16 gag props + 5 x 8x8 FX */
#define SPR1_POP_ZIPPO      92   /* 16x16 Chrome Zippo lighter + roaring flame (4 tiles) */
#define SPR1_POP_FIST       96   /* 16x16 Stone-faced Mr. Porky haymaker fist (4 tiles) */
#define SPR1_POP_DEFIB     100   /* 16x16 Twin defibrillator paddles + arc (4 tiles) */
#define SPR1_POP_SAUCE     104   /* 16x16 Nuclear hot sauce bottle + skull label (4 tiles) */
#define SPR1_POP_PHONES    108   /* 16x16 Spiked heavy-metal headphones (4 tiles) */
#define SPR1_POP_SMOKE_L   112   /* 8x8 Puffy popcorn smoke cloud */
#define SPR1_POP_SMOKE_S   113   /* 8x8 Small "pfft" smoke puff */
#define SPR1_POP_SPARK     114   /* 8x8 Fresh-cob ready sparkle */
#define SPR1_POP_BLAST     115   /* 8x8 Comic starburst blast */
#define SPR1_POP_ZAP       116   /* 8x8 Electric zap / metal bolt */

/* Portrait VRAM Layout (VRAM Bank 1: 0..79 = 5 x 16 tiles) */
#define PORTRAIT_TILE_COUNT 80
#define PORTRAIT_NONE       0xFF
#define PORTRAIT_KORNDY     0
#define PORTRAIT_PORKY      1
#define PORTRAIT_PILLOWHEAD 2
#define PORTRAIT_TV         3
#define PORTRAIT_HEDGEHOG   4

/* Background CGB Palette Indices (0..7) */
#define PAL_UI          0
#define PAL_GRASS       1
#define PAL_WOOD        2
#define PAL_HOUSE       3
#define PAL_COUCH       4
#define PAL_TV          5
#define PAL_WATER       6
#define PAL_TITLE       7

/* CGB OAM attribute bit 3 selects VRAM Bank 1 */
#define OAM_BANK1          0x08U

/* Sprite (OBJ) CGB Palette Indices (0..7) */
#define OPAL_KORNDY_HEAD   0
#define OPAL_KORNDY_BODY   1
#define OPAL_KORNDY_SHOES  2
#define OPAL_PORKY_SKIN    3
#define OPAL_PORKY_PANTS   4
#define OPAL_PILLOWHEAD    5
#define OPAL_HEDGEHOG      6
#define OPAL_EXTRA         7  /* Tiger Orange + Crisp White + Black (Fluffy & Duck Beak) */

/* Terrible Yellow Disguise IDs (Milestone 2) */
#define DISGUISE_NONE    0
#define DISGUISE_TAXI    1  /* Checkered TAXI Roof Sign (Valid) */
#define DISGUISE_DUCK    2  /* Orange Rubber Duck Beak (Valid) */
#define DISGUISE_PENCIL  3  /* Giant Pink Pencil Eraser (Valid) */
#define DISGUISE_BANANA  4  /* Banana Sticker / Peel (Decoy Gag) */
#define DISGUISE_POPPED  0xFFU /* Popped Korndy transformation state */

extern const palette_color_t bg_palettes[8 * 4];
extern const palette_color_t bg_palettes_bramblos[8 * 4];
extern const palette_color_t spr_palettes[8 * 4];

const palette_color_t *tiles_bg_palettes_for_map(uint8_t map_id);
void tiles_load_vram_data(void);
void tiles_load_all_vram(void);
uint8_t char_to_tile(char c);

#endif
