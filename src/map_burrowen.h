#ifndef MAP_BURROWEN_H
#define MAP_BURROWEN_H

#include <stdint.h>

#define MAP_W 32
#define MAP_H 32

/* Interactive target IDs */
#define INTERACT_NONE        0
#define INTERACT_PILLOWHEAD  1
#define INTERACT_TV          2
#define INTERACT_HEDGEHOG    3
#define INTERACT_SIGNPOST    4
#define INTERACT_HOUSE       5
#define INTERACT_NORTH_EXIT  6

/* Fixed NPC world coordinates (top-left of 16x16 sprite) */
#define PILLOWHEAD_X 172
#define PILLOWHEAD_Y 70
#define HEDGEHOG_X   152
#define HEDGEHOG_Y   128

void map_burrowen_init(void);
void map_burrowen_upload_vram(void);
uint8_t map_is_solid_tile(uint8_t tx, uint8_t ty);
uint8_t map_is_solid_px(int16_t px, int16_t py);
uint8_t map_check_interact(int16_t px, int16_t py);

#endif
