#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <stdint.h>

#define CHAR_KORNDY 0
#define CHAR_PORKY  1

typedef struct {
    const char *speaker;
    uint8_t portrait_id;
    const char *text;
} DialoguePage;

void dialogue_show_interaction(uint8_t interact_id, uint8_t lead_char);

#endif
