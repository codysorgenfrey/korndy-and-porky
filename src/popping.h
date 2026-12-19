#ifndef POPPING_H
#define POPPING_H

#include <gb/gb.h>
#include <stdint.h>
#include "scene_render.h"

#define POP_COOLDOWN_FRAMES  300  /* ~5.0 seconds at 60fps */
#define POP_TRIGGER_COUNT      5  /* 5 rotating deadpan Mr. Porky micro-animations */

typedef struct {
    uint8_t  unlocked;
    uint8_t  cutscene_done;
    uint8_t  trigger_idx;
    uint16_t cooldown;
    uint8_t  pfft_timer;
    uint8_t ready_sparkle;
    uint8_t solo_porky;
    int16_t korndy_wait_x;
    int16_t korndy_wait_y;
    uint8_t korndy_wait_dir;
    int16_t hh_x;
    int16_t hh_y;
    int8_t  hh_z;
    uint8_t hh_rattle_timer;
} PopState;

void pop_init_b8(PopState *ps) BANKED;
void pop_tick_b8(PopState *ps) BANKED;

void pop_play_trigger_b8(PopState *ps, SceneRenderState *rs,
                         int16_t lead_x, int16_t lead_y,
                         uint8_t lead_dir, uint8_t lead_char,
                         int16_t fol_x, int16_t fol_y) BANKED;

void pop_run_ravine_cutscene_b8(PopState *ps, SceneRenderState *rs,
                                int16_t *lead_x, int16_t *lead_y,
                                uint8_t *lead_dir, uint8_t *lead_char,
                                int16_t *fol_x, int16_t *fol_y,
                                uint8_t *fol_dir) BANKED;

uint8_t pop_trigger_b_b8(PopState *ps, SceneRenderState *rs,
                         int16_t *lead_x, int16_t *lead_y,
                         uint8_t *lead_dir, uint8_t *lead_char,
                         int16_t *fol_x, int16_t *fol_y,
                         uint8_t *fol_dir) BANKED;

void pop_run_bridge_drop_and_rejoin_b8(PopState *ps, SceneRenderState *rs,
                                       int16_t *lead_x, int16_t *lead_y,
                                       uint8_t *lead_dir, uint8_t *lead_char,
                                       int16_t *fol_x, int16_t *fol_y,
                                       uint8_t *fol_dir) BANKED;

#endif
