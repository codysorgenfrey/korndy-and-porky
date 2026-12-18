#ifndef MAP_BURROWEN_H
#define MAP_BURROWEN_H

#include <gb/gb.h>
#include <stdint.h>

#define MAP_W 32
#define MAP_H 32

/* Active map IDs */
#define MAP_BUNGALOW        0
#define MAP_BURROWEN        1
#define MAP_MARKET          2
#define MAP_BRIDGE          3
#define MAP_BRAMBLOS_CAMP   4
#define MAP_BRAMBLOS_RAVINE 5
#define MAP_BRAMBLOS_YARD   6
#define MAP_BRAMBLOS_DEPOT  7

/* Milestone 3 Rift / Bridge progression states */
#define RIFT_NONE    0  /* Pre-Scene 4: normal PASTE demo booth */
#define RIFT_OPEN    1  /* Scene 4 active: Baseline Rift torn open in Market */
#define RIFT_BLOCKED 2  /* Scene 5: Rift patched, TV confiscated, overturned booth blocks North Bridge */
#define RIFT_CLEARED 3  /* Post-Deadlift: Bridge path open to MAP_BRIDGE! */

/* Interactive target IDs */
#define INTERACT_NONE           0
#define INTERACT_PILLOWHEAD     1
#define INTERACT_TV             2
#define INTERACT_HEDGEHOG       3
#define INTERACT_SIGNPOST       4
#define INTERACT_HOUSE          5
#define INTERACT_NORTH_EXIT     6
#define INTERACT_POSTER         7
#define INTERACT_PHOTO          8
#define INTERACT_MICROWAVE      9
#define INTERACT_TABLE_HEDGEHOG 10
#define INTERACT_BED            11
#define INTERACT_FLUFFY         12
#define INTERACT_DISG_TAXI      13
#define INTERACT_DISG_DUCK      14
#define INTERACT_DISG_PENCIL    15
#define INTERACT_DISG_BANANA    16
#define INTERACT_PASTERICK      17
#define INTERACT_TOWNIE1        18
#define INTERACT_TOWNIE2        19
#define INTERACT_TOWNIE3        20
#define INTERACT_MARKET_SIGN    21
#define INTERACT_PASTE_SIGN     22
#define INTERACT_MAILBOX        23
#define INTERACT_STALL_BREW  24
#define INTERACT_STALL_KNITS 25
#define INTERACT_STALL_JAM   26
#define INTERACT_STALL_CORN  27
#define INTERACT_WRECK_BOOTH 28
#define INTERACT_EMPTY_CRATE 29
#define INTERACT_RIFT_PATCH  30
#define INTERACT_BRIDGE_SIGN 31
#define INTERACT_BRAMBLOS_SIGN 32
#define INTERACT_CAMP_NOTICE   33
#define INTERACT_ALEXANDER     34
#define INTERACT_BRAD          35
#define INTERACT_CAMP_HEDGEHOG 36
#define INTERACT_PASTE_DRUM    37
#define INTERACT_TAPPED_TREE   38
#define INTERACT_TENT          39
#define INTERACT_CAMPFIRE      40
#define INTERACT_RAVINE_BLOCK  41
#define INTERACT_RAVINE_SIGN   42
#define INTERACT_RAVINE_SWITCH 43
#define INTERACT_RAVINE_HH     44
#define INTERACT_DEPOT_GATE    45
#define INTERACT_YARD_SIGN     46
#define INTERACT_YARD_CRATE    47
#define INTERACT_YARD_DRUM     48
#define INTERACT_YARD_HH       49
#define INTERACT_YARD_WSWITCH  50
#define INTERACT_YARD_ESWITCH  51
#define INTERACT_DEPOT_CLIP    52
#define INTERACT_DEPOT_RIFT    53
#define INTERACT_DEPOT_TV      54
#define INTERACT_DEPOT_ALEX    55
#define INTERACT_DEPOT_BRAD    56
#define INTERACT_DEPOT_CHUTE   57

/* Fixed NPC world coordinates (top-left of sprite) */
#define PILLOWHEAD_X         172
#define PILLOWHEAD_Y          70
#define HEDGEHOG_X           152
#define HEDGEHOG_Y           128
#define HEDGEHOG_INT_X       104
#define HEDGEHOG_INT_Y        70

/* Fluffy (24x24) at Burrowen North Gate */
#define FLUFFY_GUARD_X       116
#define FLUFFY_GUARD_Y         8
#define FLUFFY_ASIDE_X       148
#define FLUFFY_ASIDE_Y        24

/* 4 Disguise Props on Burrowen ground (8x8 OAM world px) */
/* Decoy Banana Peel is obvious right on Fluffy's road; 3 real disguises are tucked in far corners */
#define PROP_TAXI_X          224
#define PROP_TAXI_Y           24
#define PROP_DUCK_X           24
#define PROP_DUCK_Y          224
#define PROP_PENCIL_X        224
#define PROP_PENCIL_Y        224
#define PROP_BANANA_X        128
#define PROP_BANANA_Y         48

/* Burrowen Farmers Market (MAP_MARKET) NPCs */
#define MARKET_PILLOWHEAD_X   52
#define MARKET_PILLOWHEAD_Y  158
#define PASTERICK_X          116
#define PASTERICK_Y           24
#define TOWNIE1_X             76
#define TOWNIE1_Y            112
#define TOWNIE2_X            160
#define TOWNIE2_Y            184
#define TOWNIE3_X            192
#define TOWNIE3_Y            112

/* Bramblos Base Camp (MAP_BRAMBLOS_CAMP) NPCs */
#define CAMP_PILLOWHEAD_X     52
#define CAMP_PILLOWHEAD_Y    174
#define CAMP_ALEXANDER_X      96
#define CAMP_ALEXANDER_Y     104
#define CAMP_BRAD_X          144
#define CAMP_BRAD_Y          104
#define CAMP_HH1_X           164
#define CAMP_HH1_Y           140
#define CAMP_HH2_X           184
#define CAMP_HH2_Y           150

/* North Trail Ravine (MAP_BRAMBLOS_RAVINE) Coordinates */
#define RAVINE_HH_START_X    152
#define RAVINE_HH_START_Y    136
#define RAVINE_SWITCH_TX      19
#define RAVINE_SWITCH_TY       9
#define RAVINE_BRIDGE_Y_TOP   12
#define RAVINE_BRIDGE_Y_BOT   15

/* Dynamic state setters for collision & interactables */
void map_set_gate_state(uint8_t megaphone_heard, uint8_t fluffy_met,
                        uint8_t fluffy_cleared, uint8_t active_disguise);
void map_set_m3_state(uint8_t rift_state, uint8_t fluffy_boss_done);
void map_set_ravine_state(uint8_t bridge_dropped, int16_t hh_x, int16_t hh_y);
void map_drop_ravine_bridge(void);
uint8_t map_is_ravine_bridge_dropped(void);
uint8_t map_disguises_unlocked(void);

/* Bank 3 builders & queries */
void map_build_banked(uint8_t map_id, uint8_t rift_state, uint8_t bridge_dropped, uint8_t *buf) BANKED;
void map_fill_attrs_banked(const uint8_t *buf, uint8_t *attr_row, uint8_t y) BANKED;
uint8_t map_is_solid_px_banked(const uint8_t *buf, uint8_t map_id,
                               uint8_t megaphone_heard, uint8_t fluffy_cleared,
                               uint8_t rift_state,
                               int16_t ravine_hh_x, int16_t ravine_hh_y,
                               int16_t px, int16_t py) BANKED;
uint8_t map_check_interact_banked(const uint8_t *buf, uint8_t map_id,
                                  uint8_t megaphone_heard, uint8_t fluffy_met,
                                  uint8_t fluffy_cleared, uint8_t active_disguise,
                                  uint8_t rift_state,
                                  int16_t ravine_hh_x, int16_t ravine_hh_y,
                                  int16_t px, int16_t py) BANKED;

void map_load(uint8_t map_id);
uint8_t map_current(void);
void map_set_tile_live(uint8_t tx, uint8_t ty, uint8_t tile, uint8_t attr);
uint8_t map_is_solid_tile(uint8_t tx, uint8_t ty);
uint8_t map_is_solid_px(int16_t px, int16_t py);
uint8_t map_check_interact(int16_t px, int16_t py);

#endif
