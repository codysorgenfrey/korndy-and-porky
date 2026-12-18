#ifndef SOUND_H
#define SOUND_H

#include <stdint.h>
#include <gb/gb.h>

void sound_init(void) BANKED;
void sfx_start(void) BANKED;
void sfx_swap(uint8_t to_porky) BANKED;
void sfx_talk(void) BANKED;
void sfx_bump(void) BANKED;
void sfx_pop(void) BANKED;
void sfx_rage(void) BANKED;
void sfx_heal(void) BANKED;
void sfx_megaphone(void) BANKED;
void sfx_door(void) BANKED;
void sfx_equip(void) BANKED;
void sfx_rumble(void) BANKED;
void sfx_rift(void) BANKED;
void sfx_deadlift(void) BANKED;
void sfx_toss(void) BANKED;
void sfx_chomp(void) BANKED;
void sfx_flatline(void) BANKED;
void sfx_victory(void) BANKED;
void sfx_strum(void) BANKED;
void sfx_pfft(void) BANKED;
void sfx_sparkle(void) BANKED;
void sfx_switch(void) BANKED;
void sfx_zippo(void) BANKED;

#endif
