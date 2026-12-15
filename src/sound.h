#ifndef SOUND_H
#define SOUND_H

#include <stdint.h>

void sound_init(void);
void sfx_start(void);
void sfx_swap(uint8_t to_porky);
void sfx_talk(void);
void sfx_bump(void);

#endif
