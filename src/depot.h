#ifndef DEPOT_H
#define DEPOT_H

#include <gb/gb.h>
#include <stdint.h>
#include "popping.h"

/* Scene 3: Two-Wing Ravine Puzzle Yard Coordinates */
#define YARD_CRATE_START_X    56
#define YARD_CRATE_START_Y   136
#define YARD_HH_START_X       56
#define YARD_HH_START_Y      160
#define YARD_WSWITCH_X        56
#define YARD_WSWITCH_Y        64
#define YARD_DRUM_START_X    188
#define YARD_DRUM_START_Y     50
#define YARD_ESWITCH_TX       23
#define YARD_ESWITCH_TY        7
#define YARD_WSWITCH_TX        7
#define YARD_WSWITCH_TY        8

/* Scene 4: Bramblos Bulk Depot Coordinates */
#define DEPOT_TV_X           112
#define DEPOT_TV_Y            36
#define DEPOT_ALEX_X         132
#define DEPOT_ALEX_Y         128
#define DEPOT_BRAD_X          72
#define DEPOT_BRAD_Y          64

/* Crate / Drum States */
#define PROP_GROUND   0
#define PROP_CARRIED  1
#define PROP_TOSSED   2
#define PROP_NUKED    3

typedef struct {
    /* Scene 3: Ravine Puzzle Yard */
    int16_t crate_x;
    int16_t crate_y;
    int8_t  crate_z;
    uint8_t crate_state;     /* 0=ground, 1=carried, 3=nuked in ravine */

    int16_t hh_x;
    int16_t hh_y;
    int8_t  hh_z;
    uint8_t hh_on_switch;

    int16_t drum_x;
    int16_t drum_y;
    int8_t  drum_z;
    uint8_t drum_state;      /* 0=on east switch, 1=carried, 2=tossed aside, 3=in ravine */

    uint8_t west_switch_dn;
    uint8_t east_switch_dn;
    uint8_t main_bridge_dropped;
    uint8_t east_return_dropped;

    /* Atomic Mushroom Cloud Gag FX */
    uint8_t nuke_active;
    int16_t nuke_x;
    int16_t nuke_y;

    /* Scene 4: Bramblos Bulk Depot */
    uint8_t depot_cutscene_done;
    uint8_t tv_on_cart;
    uint8_t boss_duo_out;
    int16_t chute_drum_x;    /* Animated sap drum sliding into Baseline Rift (136..196) */
    uint8_t chute_tick;

    /* Pasterick + PASTE(TM) Scooter Cutscene Actor */
    uint8_t pasterick_vis;
    uint8_t scooter_vis;
    uint8_t tv_on_scooter;
    int16_t pasterick_x;
    int16_t pasterick_y;
    int16_t scooter_x;
    int16_t scooter_y;
    int16_t fol_z;
} DepotState;

extern DepotState depot_state;

void depot_init_b9(void) BANKED;
void depot_build_map_b9(uint8_t map_id, uint8_t *buf) BANKED;
uint8_t depot_is_solid_px_b9(uint8_t map_id, int16_t px, int16_t py) BANKED;
uint8_t depot_check_interact_b9(const uint8_t *buf, uint8_t map_id,
                                int16_t px, int16_t py) BANKED;

/* Returns 1 if A was handled by Deadlift lift/toss, 0 to fall through to normal interact */
uint8_t depot_handle_a_b9(uint8_t map_id,
                          uint8_t *lead_char,
                          int16_t *lead_x, int16_t *lead_y, uint8_t lead_dir,
                          int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                          uint8_t active_disguise,
                          uint8_t *anim_tick, uint8_t *walk_frame,
                          PopState *ps) BANKED;

/* Handles B (On-Demand Popping) inside MAP_BRAMBLOS_YARD and MAP_BRAMBLOS_DEPOT.
 * Returns 1 if a Milestone 5 special puzzle/dock pop was handled, 0 to delegate
 * to the standard pop_trigger_b_b8() launch on open ground. */
uint8_t depot_handle_b_pop_b9(uint8_t map_id,
                              SceneRenderState *rs,
                              uint8_t *lead_char,
                              int16_t *lead_x, int16_t *lead_y, uint8_t lead_dir,
                              int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                              uint8_t active_disguise,
                              uint8_t *anim_tick, uint8_t *walk_frame,
                              PopState *ps) BANKED;

/* Per-frame update for switches, animated sap-drum chute, and Scene 4 cutscene trigger */
void depot_tick_b9(uint8_t map_id,
                   uint8_t *lead_char,
                   int16_t *lead_x, int16_t *lead_y, uint8_t *lead_dir,
                   int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                   uint8_t active_disguise,
                   uint8_t *anim_tick, uint8_t *walk_frame,
                   PopState *ps) BANKED;

/* Trigger Scene 4 Pasterick Cameo Cutscene directly (e.g. inspecting TV) */
void depot_run_scene4_cutscene_b9(uint8_t *lead_char,
                                  int16_t *lead_x, int16_t *lead_y, uint8_t *lead_dir,
                                  int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                                  uint8_t active_disguise,
                                  uint8_t *anim_tick, uint8_t *walk_frame,
                                  PopState *ps) BANKED;

/* Handle INTERACT_YARD_* and INTERACT_DEPOT_* in Bank 9 (keeps Bank 0 lean) */
void depot_handle_interact_b9(uint8_t target,
                              uint8_t *lead_char,
                              int16_t *lead_x, int16_t *lead_y, uint8_t *lead_dir,
                              int16_t *fol_x, int16_t *fol_y, uint8_t *fol_dir,
                              uint8_t active_disguise,
                              uint8_t *anim_tick, uint8_t *walk_frame,
                              PopState *ps) BANKED;

#endif
