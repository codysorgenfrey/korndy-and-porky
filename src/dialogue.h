#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <stdint.h>
#include <gb/gb.h>

#define CHAR_KORNDY 0
#define CHAR_PORKY  1

typedef struct {
    const char *speaker;
    uint8_t portrait_id;
    const char *text;
} DialoguePage;

void dialogue_show_pages(const DialoguePage *pages, uint8_t count);
void dialogue_show_interaction(uint8_t interact_id, uint8_t lead_char,
                               uint8_t megaphone_heard, uint8_t active_disguise,
                               int16_t cam_x, int16_t cam_y) BANKED;

#endif
