#ifndef CONV_VIEW_H
#define CONV_VIEW_H

#include <stdint.h>
#include <gb/cgb.h>
#include "dialogue.h"

#define CONV_NPC_PILLOWHEAD 0
#define CONV_NPC_TV         1
#define CONV_NPC_HEDGEHOG   2
#define CONV_NPC_FLUFFY     3
#define CONV_NPC_PASTERICK  4
#define CONV_NPC_PORKY       5
#define CONV_NPC_ALEXANDER   6
#define CONV_NPC_BRAD        7

/* Pass CONV_NO_RUMBLE when no page triggers a seismic rumble */
#define CONV_NO_RUMBLE 0xFF

/* Smooth LCD-ON RGB555 fade-to-black / fade-from-black transitions (no white flash, Bank 5) */
void screen_fade_out_black(const palette_color_t *bg_src, uint8_t bg_count,
                           const palette_color_t *spr_src, uint8_t spr_count) BANKED;
void screen_fade_in_black(const palette_color_t *bg_src, uint8_t bg_count,
                          const palette_color_t *spr_src, uint8_t spr_count) BANKED;

/* Bank 5 perspective stage & palette helpers */
void conv_draw_stage_banked(uint8_t lead_char, uint8_t npc_id,
                            uint8_t active_disguise) BANKED;
void conv_fill_palettes_banked(uint8_t lead_char, uint8_t npc_id,
                               uint8_t active_disguise,
                               palette_color_t *conv_pals) BANKED;
void conv_page_fx_banked(uint8_t npc_id, uint8_t idx, uint8_t just_swapped_brad,
                         const palette_color_t *conv_pals) BANKED;

/*
 * Run a full-screen 160x144 Pokemon Crystal-style zoomed-in perspective
 * conversation view (player back view bottom-left, NPC front view top-right,
 * full-width dialogue box on rows 11..17).
 * Supports active_disguise overlay on Korndy's over-the-shoulder art and
 * optional dramatic rumble/screen-shake on rumble_page (or CONV_NO_RUMBLE).
 */
void conv_view_run(uint8_t lead_char, uint8_t npc_id,
                   uint8_t active_disguise, uint8_t rumble_page,
                   const DialoguePage *pages, uint8_t count,
                   int16_t saved_cam_x, int16_t saved_cam_y);

#endif
