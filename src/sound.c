#include "sound.h"
#include <gb/gb.h>

void sound_init(void) {
    NR52_REG = 0x80; /* Power on APU */
    NR50_REG = 0x77; /* Max volume L/R */
    NR51_REG = 0xFF; /* Route all channels to L/R */
}

void sfx_start(void) {
    /* Bright rising square-wave chime on Channel 1 */
    NR10_REG = 0x25; /* Sweep up */
    NR11_REG = 0x81; /* 50% duty */
    NR12_REG = 0xF3; /* Loud envelope, medium decay */
    NR13_REG = 0x00;
    NR14_REG = 0x86; /* Trigger high note */
}

void sfx_swap(uint8_t to_porky) {
    if (to_porky) {
        /* Heavy stoic low thud/sweep for Mr. Porky */
        NR10_REG = 0x2D; /* Sweep down */
        NR11_REG = 0xC1; /* 75% duty */
        NR12_REG = 0xF2;
        NR13_REG = 0x60;
        NR14_REG = 0x84;
    } else {
        /* Bright flamboyant chirp for Korndy */
        NR10_REG = 0x15; /* Sweep up */
        NR11_REG = 0x81; /* 50% duty */
        NR12_REG = 0xF2;
        NR13_REG = 0x80;
        NR14_REG = 0x86;
    }
}

void sfx_talk(void) {
    /* Crisp RPG dialogue blip on Channel 2 */
    NR21_REG = 0x81;
    NR22_REG = 0xC1;
    NR23_REG = 0xB0;
    NR24_REG = 0x86;
}

void sfx_bump(void) {
    /* Soft low tap on Noise Channel 4 */
    NR41_REG = 0x10;
    NR42_REG = 0x91;
    NR43_REG = 0x52;
    NR44_REG = 0xC0;
}
