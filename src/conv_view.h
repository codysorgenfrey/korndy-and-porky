#ifndef CONV_VIEW_H
#define CONV_VIEW_H

#include <stdint.h>
#include <gb/cgb.h>
#include "dialogue.h"

#define CONV_NPC_PILLOWHEAD 0
#define CONV_NPC_TV         1
#define CONV_NPC_HEDGEHOG   2

/* Smooth LCD-ON RGB555 fade-to-black / fade-from-black transitions (no white flash) */
void screen_fade_out_black(const palette_color_t *bg_src, uint8_t bg_count,
                           const palette_color_t *spr_src, uint8_t spr_count);
void screen_fade_in_black(const palette_color_t *bg_src, uint8_t bg_count,
                          const palette_color_t *spr_src, uint8_t spr_count);

/*
 * Run a full-screen 160x144 Pokemon Crystal-style zoomed-in perspective
 * conversation view (player back view bottom-left, NPC front view top-right,
 * full-width dialogue box on rows 11..17).
 * Cleanly transitions in/out and restores overworld VRAM, palettes & scroll.
 */
void conv_view_run(uint8_t lead_char, uint8_t npc_id,
                   const DialoguePage *pages, uint8_t count,
                   int16_t saved_cam_x, int16_t saved_cam_y);

#endif
