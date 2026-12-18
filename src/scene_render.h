#ifndef SCENE_RENDER_H
#define SCENE_RENDER_H

#include <gb/gb.h>
#include <stdint.h>

typedef struct {
    uint8_t map_id;
    uint8_t disguises_unlocked;
    int16_t lead_x;
    int16_t lead_y;
    uint8_t lead_dir;
    uint8_t lead_char;
    uint8_t lead_frame;
    uint8_t moved;
    int16_t fol_x;
    int16_t fol_y;
    uint8_t fol_dir;
    uint8_t fol_frame;
    uint8_t npc_ticks;
    uint8_t porky_joined;
    uint8_t megaphone_heard;
    uint8_t fluffy_cleared;
    uint8_t active_disguise;
    uint8_t cur_rift_state;
    uint8_t cur_boss_done;
    uint8_t bungalow_cam_y;
    uint8_t couch_snuggle;
    uint8_t carrying_booth;
    int16_t booth_x;
    int16_t booth_y;
    int16_t ravine_hh_x;
    int16_t ravine_hh_y;
    int8_t  ravine_hh_z;
    int8_t  lead_z;
    int8_t  shake_x;
    int8_t  shake_y;
    uint16_t pop_cooldown;
    uint8_t  pop_pfft_timer;
    uint8_t pop_ready_sparkle;
    uint8_t korndy_hot_red;
    uint8_t pop_fx_tile;
    uint8_t pop_fx_pal;
    int16_t pop_fx_x;
    int16_t pop_fx_y;
    uint8_t pop_fx2_tile;
    uint8_t pop_fx2_pal;
    int16_t pop_fx2_x;
    int16_t pop_fx2_y;
    int16_t out_cam_x;
    int16_t out_cam_y;
} SceneRenderState;

void render_scene_banked(SceneRenderState *s) BANKED;

#endif
