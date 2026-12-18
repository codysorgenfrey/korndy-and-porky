#ifndef BOSS_FLUFFY_H
#define BOSS_FLUFFY_H

#include <gb/gb.h>
#include <stdint.h>

#define DIR_DOWN   0
#define DIR_UP     1
#define DIR_LEFT   2
#define DIR_RIGHT  3

/* Scene start presets (returned by title_screen_run_banked; 0 = normal start) */
#define SCENE_PRESET_S1_BUNGALOW 0
#define SCENE_PRESET_S2_BURROWEN 1
#define SCENE_PRESET_S3_MARKET   2
#define SCENE_PRESET_S5_DEADLIFT 3
#define SCENE_PRESET_S6_BRIDGE   4
#define SCENE_PRESET_M4_BRAMBLOS 5
#define SCENE_PRESET_M4_RAVINE   6
#define SCENE_PRESET_M5_DEPOT    7
#define SCENE_PRESET_COUNT       8

/* Bank 6: Pure-OAM overworld sprite helpers */
uint8_t draw_16x16_npc(uint8_t oam, uint8_t base_tile, uint8_t prop,
                       int16_t sx, int16_t sy) BANKED;
uint8_t draw_fluffy(uint8_t oam, int16_t sx, int16_t sy, uint8_t frame) BANKED;
uint8_t draw_pasterick(uint8_t oam, int16_t sx, int16_t sy, uint8_t frame) BANKED;
uint8_t draw_ground_prop(uint8_t oam, uint8_t tile, uint8_t pal,
                         int16_t sx, int16_t sy, uint8_t bob) BANKED;
uint8_t draw_carried_booth(uint8_t oam, int16_t sx, int16_t sy) BANKED;
uint8_t draw_korndy(uint8_t oam, int16_t sx, int16_t sy, uint8_t dir,
                    uint8_t step, uint8_t active_disguise) BANKED;
uint8_t draw_porky(uint8_t oam, int16_t sx, int16_t sy, uint8_t dir, uint8_t step) BANKED;
void hide_sprites_from(uint8_t start_oam) BANKED;

/* Bank 6: Title Screen, FX, Fluffy's Bridge Charge Mini-Boss & Act 1 Complete Screen */
uint8_t title_screen_run_banked(void) BANKED;
void fx_flash_shake_banked(uint8_t is_metal, uint8_t frames,
                           int16_t cam_x, int16_t cam_y) BANKED;
void fx_microwave_flashback_banked(int16_t cam_x, int16_t cam_y,
                                   int16_t kx, int16_t ky) BANKED;
void fx_tremor_banked(uint8_t frames, int16_t cam_x, int16_t cam_y) BANKED;
void scene4_rift_fx_banked(int16_t cam_x, int16_t cam_y) BANKED;
void scene4_porky_emerge_banked(int16_t cam_x, int16_t cam_y,
                                int16_t korndy_x, int16_t korndy_y) BANKED;
void scene4_hedgehog_rescue_banked(int16_t cam_x, int16_t cam_y,
                                   int16_t korndy_x, int16_t korndy_y) BANKED;
void scene5_pan_to_tv_banked(int16_t start_cx, int16_t start_cy,
                             int16_t korndy_x, int16_t korndy_y) BANKED;
void scene5_haul_tv_and_block_exit_banked(int16_t korndy_x, int16_t korndy_y) BANKED;
void scene5_pan_back_banked(int16_t end_cx, int16_t end_cy,
                            int16_t korndy_x, int16_t korndy_y) BANKED;
void deadlift_hoist_banked(int16_t cam_x, int16_t cam_y, uint8_t porky_sx, uint8_t porky_sy) BANKED;
void deadlift_toss_banked(int16_t cam_x, int16_t cam_y,
                          int16_t start_x, int16_t start_y,
                          int16_t end_x, int16_t end_y) BANKED;
uint8_t boss_fluffy_run(void) BANKED;
void act1_complete_screen_run(void) BANKED;

#endif
