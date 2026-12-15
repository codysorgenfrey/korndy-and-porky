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

void sfx_pop(void) {
    /* Loud violent microwave POP! bang on Noise Channel 4 + punch on Channel 1 */
    NR41_REG = 0x00;
    NR42_REG = 0xF4; /* Max volume, punchy decay */
    NR43_REG = 0x45; /* Crisp explosive popcorn crack */
    NR44_REG = 0x80;

    NR10_REG = 0x3D; /* Fast downward punch sweep */
    NR11_REG = 0x80;
    NR12_REG = 0xF2;
    NR13_REG = 0x40;
    NR14_REG = 0x85;
}

void sfx_rage(void) {
    /* Heavy-metal toe-stub rage buzz (low distorted square + crunchy noise) */
    NR10_REG = 0x19;
    NR11_REG = 0x00; /* 12.5% buzzy duty */
    NR12_REG = 0xF3;
    NR13_REG = 0x20;
    NR14_REG = 0x82;

    NR41_REG = 0x08;
    NR42_REG = 0xD2;
    NR43_REG = 0x67; /* Low gritty metallic rumble */
    NR44_REG = 0x80;
}

void sfx_heal(void) {
    /* Warm cozy couch-snuggle rest/save chime (3-note rising arpeggio) */
    uint8_t i;
    static const uint8_t lo[3] = { 0x83, 0xC1, 0x06 };
    static const uint8_t hi[3] = { 0x85, 0x86, 0x87 };
    for (i = 0; i < 3; i++) {
        NR21_REG = 0x81;
        NR22_REG = 0xE2;
        NR23_REG = lo[i];
        NR24_REG = hi[i];
        vsync(); vsync(); vsync(); vsync(); vsync(); vsync();
    }
}

void sfx_megaphone(void) {
    /* Blaring brassy megaphone announcement horn */
    NR10_REG = 0x00;
    NR11_REG = 0x40; /* 25% brassy duty */
    NR12_REG = 0xF4;
    NR13_REG = 0xD0;
    NR14_REG = 0x85;

    NR21_REG = 0x40;
    NR22_REG = 0xC4;
    NR23_REG = 0xA0;
    NR24_REG = 0x85;
}

void sfx_door(void) {
    /* Crisp two-step doorway transition */
    NR21_REG = 0x81;
    NR22_REG = 0xA1;
    NR23_REG = 0x40;
    NR24_REG = 0x85;
}
