#pragma bank 5
#include "sound.h"
#include "conv_view.h"
#include <gb/gb.h>
#include <gb/cgb.h>

void sound_init(void) BANKED {
    NR52_REG = 0x80; /* Power on APU */
    NR50_REG = 0x77; /* Max volume L/R */
    NR51_REG = 0xFF; /* Route all channels to L/R */
}

void sfx_start(void) BANKED {
    /* Bright rising square-wave chime on Channel 1 */
    NR10_REG = 0x25; /* Sweep up */
    NR11_REG = 0x81; /* 50% duty */
    NR12_REG = 0xF3; /* Loud envelope, medium decay */
    NR13_REG = 0x00;
    NR14_REG = 0x86; /* Trigger high note */
}

void sfx_swap(uint8_t to_porky) BANKED {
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

void sfx_talk(void) BANKED {
    /* Crisp RPG dialogue blip on Channel 2 */
    NR21_REG = 0x81;
    NR22_REG = 0xC1;
    NR23_REG = 0xB0;
    NR24_REG = 0x86;
}

void sfx_bump(void) BANKED {
    /* Soft low tap on Noise Channel 4 */
    NR41_REG = 0x10;
    NR42_REG = 0x91;
    NR43_REG = 0x52;
    NR44_REG = 0xC0;
}

void sfx_pop(void) BANKED {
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

void sfx_rage(void) BANKED {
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

void sfx_heal(void) BANKED {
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

void sfx_megaphone(void) BANKED {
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

void sfx_door(void) BANKED {
    /* Crisp two-step doorway transition */
    NR21_REG = 0x81;
    NR22_REG = 0xA1;
    NR23_REG = 0x40;
    NR24_REG = 0x85;
}

void sfx_equip(void) BANKED {
    /* Snappy playful 2-note disguise equip chime */
    NR10_REG = 0x16; /* Crisp upward sweep */
    NR11_REG = 0x81;
    NR12_REG = 0xE2;
    NR13_REG = 0x60;
    NR14_REG = 0x86;
}

void sfx_rumble(void) BANKED {
    /* Dramatic low seismic rift rumble teasing Scene 4 */
    NR41_REG = 0x00;
    NR42_REG = 0xF5; /* Loud sustained rumble */
    NR43_REG = 0x76; /* Deep earthy tremor */
    NR44_REG = 0x80;

    NR10_REG = 0x3F; /* Low descending bass drone */
    NR11_REG = 0xC0;
    NR12_REG = 0xE4;
    NR13_REG = 0x10;
    NR14_REG = 0x82;
}

void sfx_rift(void) BANKED {
    /* Dimensional Baseline Rift tear: descending metallic rip + heavy noise burst */
    NR10_REG = 0x3D;
    NR11_REG = 0x80;
    NR12_REG = 0xF4;
    NR13_REG = 0x20;
    NR14_REG = 0x86;

    NR41_REG = 0x04;
    NR42_REG = 0xF5;
    NR43_REG = 0x63;
    NR44_REG = 0x80;
}

void sfx_deadlift(void) BANKED {
    /* Muscular upward Deadlift heave + heavy booth thud */
    NR10_REG = 0x26;
    NR11_REG = 0xC0;
    NR12_REG = 0xE2;
    NR13_REG = 0x40;
    NR14_REG = 0x83;

    NR41_REG = 0x20;
    NR42_REG = 0xB2;
    NR43_REG = 0x54;
    NR44_REG = 0x80;
}

void sfx_toss(void) BANKED {
    /* Crisp upward Porker sandwich toss whoosh */
    NR10_REG = 0x14;
    NR11_REG = 0x80;
    NR12_REG = 0xA1;
    NR13_REG = 0x90;
    NR14_REG = 0x85;
}

void sfx_chomp(void) BANKED {
    /* Punchy crunch/bonk when Fluffy chomps a Porker! */
    NR41_REG = 0x28;
    NR42_REG = 0xF1;
    NR43_REG = 0x32;
    NR44_REG = 0x80;
}

void sfx_flatline(void) BANKED {
    /* Dramatic EKG hospital flatline tone! */
    NR21_REG = 0x80;
    NR22_REG = 0xC4;
    NR23_REG = 0xA0;
    NR24_REG = 0x86;

    NR21_REG = 0x80;
    NR22_REG = 0xC1;
    NR23_REG = 0x80;
    NR24_REG = 0x86;
}

void sfx_victory(void) BANKED {
    /* Bright 4-note Act 1 Complete fanfare arpeggio */
    uint8_t i;
    static const uint8_t lo[4] = { 0x06, 0x42, 0x83, 0xC1 };
    static const uint8_t hi[4] = { 0x86, 0x86, 0x86, 0x87 };
    for (i = 0; i < 4; i++) {
        NR21_REG = 0x81;
        NR22_REG = 0xF2;
        NR23_REG = lo[i];
        NR24_REG = hi[i];
        vsync(); vsync(); vsync(); vsync(); vsync(); vsync();
    }
}

void sfx_strum(void) BANKED {
    /* Bland C-major acoustic guitar chord strum (C-E-G) for Brad */
    uint8_t i;
    static const uint8_t lo[3] = { 0x06, 0x42, 0x83 };
    static const uint8_t hi[3] = { 0x86, 0x86, 0x86 };
    for (i = 0; i < 3; i++) {
        NR21_REG = 0x40;
        NR22_REG = 0xB2;
        NR23_REG = lo[i];
        NR24_REG = hi[i];
        vsync(); vsync(); vsync();
    }
}

void sfx_pfft(void) BANKED {
    /* Tiny soft smoke "pfft" when pressing B during Korndy's cooldown */
    NR41_REG = 0x10;
    NR42_REG = 0x61;
    NR43_REG = 0x22;
    NR44_REG = 0xC0;
}

void sfx_sparkle(void) BANKED {
    /* Quick bright chirp when Korndy's fresh yellow cob regrows */
    NR10_REG = 0x16;
    NR11_REG = 0x80;
    NR12_REG = 0xC1;
    NR13_REG = 0x90;
    NR14_REG = 0x87;
}

void sfx_switch(void) BANKED {
    /* Chunky wooden switch click + heavy log bridge drop */
    NR21_REG = 0x80;
    NR22_REG = 0xE1;
    NR23_REG = 0x40;
    NR24_REG = 0x85;
    NR41_REG = 0x08;
    NR42_REG = 0xE3;
    NR43_REG = 0x65;
    NR44_REG = 0x80;
}

void sfx_zippo(void) BANKED {
    /* Crisp metallic Zippo lighter flick */
    NR10_REG = 0x00;
    NR11_REG = 0x40;
    NR12_REG = 0xD1;
    NR13_REG = 0xD0;
    NR14_REG = 0x87;
}

/* Smoothly fade a CGB RGB555 color toward pure black RGB(0,0,0) (steps 0..5) */
static palette_color_t blend_to_black(palette_color_t c, uint8_t step) {
    uint8_t r = (uint8_t)(c & 0x1F);
    uint8_t g = (uint8_t)((c >> 5) & 0x1F);
    uint8_t b = (uint8_t)((c >> 10) & 0x1F);
    if (step == 1) {
        r = (uint8_t)(r - (r >> 2));
        g = (uint8_t)(g - (g >> 2));
        b = (uint8_t)(b - (b >> 2));
    } else if (step == 2) {
        r >>= 1;
        g >>= 1;
        b >>= 1;
    } else if (step == 3) {
        r >>= 2;
        g >>= 2;
        b >>= 2;
    } else if (step == 4) {
        r >>= 3;
        g >>= 3;
        b >>= 3;
    } else if (step >= 5) {
        return RGB(0, 0, 0);
    }
    return RGB(r, g, b);
}

static void apply_faded_palettes(const palette_color_t *bg_src, uint8_t bg_count,
                                 const palette_color_t *spr_src, uint8_t spr_count,
                                 uint8_t step) {
    palette_color_t tmp[32];
    uint8_t i;

    for (i = 0; i < (uint8_t)(bg_count * 4); i++) {
        tmp[i] = blend_to_black(bg_src[i], step);
    }
    vsync();
    set_bkg_palette(0, bg_count, tmp);

    if (spr_src && spr_count > 0) {
        for (i = 0; i < (uint8_t)(spr_count * 4); i++) {
            tmp[i] = blend_to_black(spr_src[i], step);
        }
        set_sprite_palette(0, spr_count, tmp);
    }
}

void screen_fade_out_black(const palette_color_t *bg_src, uint8_t bg_count,
                           const palette_color_t *spr_src, uint8_t spr_count) BANKED {
    uint8_t s;
    for (s = 1; s <= 5; s++) {
        apply_faded_palettes(bg_src, bg_count, spr_src, spr_count, s);
        vsync();
    }
}

void screen_fade_in_black(const palette_color_t *bg_src, uint8_t bg_count,
                          const palette_color_t *spr_src, uint8_t spr_count) BANKED {
    int8_t s;
    for (s = 4; s >= 0; s--) {
        apply_faded_palettes(bg_src, bg_count, spr_src, spr_count, (uint8_t)s);
        vsync();
    }
}
