#include "tiles.h"
#include "map_burrowen.h"
#include "bg_tileset.h"
#include "korndy.h"
#include "porky.h"
#include "npcs.h"
#include "portraits.h"
#include "fluffy_spr.h"
#include "market_npcs.h"
#include "disguises.h"
#include "camp_npcs.h"
#include "pop_fx.h"
#include "depot_spr.h"

const palette_color_t bg_palettes[8 * 4] = {
    /* 0: UI / Dialogue Box & Crisp High-Contrast Font */
    RGB(31, 31, 29), RGB(24, 21, 15), RGB(7, 13, 24), RGB(2, 2, 5),
    /* 1: Lush Grass, Tufts, Trees & Hedges (Pokemon Crystal vibe) */
    RGB(15, 28, 10), RGB(8, 21, 6), RGB(3, 12, 4), RGB(31, 30, 12),
    /* 2: Bordered Paths, Wood, Porch, Signpost, Korndy/Hedgehog Portraits */
    RGB(31, 26, 20), RGB(27, 20, 9), RGB(15, 8, 4), RGB(4, 2, 2),
    /* 3: Cozy House (Cream Siding & Terracotta Shingles) + Pillowhead Portrait */
    RGB(31, 29, 24), RGB(29, 14, 6), RGB(17, 6, 4), RGB(4, 3, 5),
    /* 4: Pillowhead's Outdoor Couch (Plush Shaded Blue Sofa) */
    RGB(19, 25, 31), RGB(9, 17, 29), RGB(4, 9, 20), RGB(2, 3, 7),
    /* 5: CRT TV with Pink Pillow Girlfriend + Mr. Porky Portrait */
    RGB(31, 22, 23), RGB(28, 12, 16), RGB(11, 12, 15), RGB(4, 3, 4),
    /* 6: Sparkling Burrowen Pond & Framed Windows */
    RGB(27, 31, 31), RGB(8, 20, 30), RGB(3, 10, 22), RGB(7, 22, 6),
    /* 7: Title Screen Midnight Sky & Gold/Pink Accents */
    RGB(3, 5, 15), RGB(31, 26, 4), RGB(31, 13, 20), RGB(31, 31, 31),
};

/* Dedicated Pacific Northwest Evergreen Biome Palettes for Bramblos Base Camp */
const palette_color_t bg_palettes_bramblos[8 * 4] = {
    /* 0: UI / Dialogue Box & Crisp High-Contrast Font (unchanged) */
    RGB(31, 31, 29), RGB(24, 21, 15), RGB(7, 13, 24), RGB(2, 2, 5),
    /* 1: Deep PNW Evergreen Pine Canopies, Mossy Floor, Ferns & Brambles */
    RGB(6, 17, 10), RGB(3, 12, 7), RGB(1, 6, 4), RGB(24, 23, 12),
    /* 2: Rich Woodland Pine-Needle Dirt, Cedar Stumps, Log Benches & Signs */
    RGB(17, 13, 8), RGB(24, 19, 12), RGB(11, 7, 4), RGB(3, 2, 2),
    /* 3: Warm Canvas Tents & Crackling Amber Campfire (Color 0 matches dirt) */
    RGB(17, 13, 8), RGB(31, 25, 10), RGB(26, 11, 4), RGB(4, 2, 2),
    /* 4: Pillowhead's Outdoor Couch (Plush Shaded Blue Sofa) */
    RGB(19, 25, 31), RGB(9, 17, 29), RGB(4, 9, 20), RGB(2, 3, 7),
    /* 5: Corporate PASTE(TM) Tapped Pines, Hoses & Bulk Drums (Color 0 = forest floor!) */
    RGB(6, 17, 10), RGB(28, 26, 21), RGB(19, 17, 13), RGB(4, 3, 4),
    /* 6: Cool Mountain Slate Boulders & Campfire Hearth Stones (Color 0 = dirt) */
    RGB(17, 13, 8), RGB(20, 23, 24), RGB(10, 13, 15), RGB(3, 5, 6),
    /* 7: Title Screen Midnight Sky & Gold/Pink Accents */
    RGB(3, 5, 15), RGB(31, 26, 4), RGB(31, 13, 20), RGB(31, 31, 31),
};

const palette_color_t *tiles_bg_palettes_for_map(uint8_t map_id) {
    if (map_id >= MAP_BRAMBLOS_CAMP) {
        return bg_palettes_bramblos;
    }
    return bg_palettes;
}

const palette_color_t spr_palettes[8 * 4] = {
    /* 0: Korndy Head (Peach Human Face + Golden Blonde Hair + Dark Outline) */
    RGB(0, 0, 0), RGB(31, 24, 18), RGB(31, 25, 8), RGB(5, 3, 2),
    /* 1: Korndy Corn Suit & Cob Tip (Bright Corn Yellow + Warm Gold/Tan Kernel Shade + Dark Outline) */
    RGB(0, 0, 0), RGB(31, 27, 4), RGB(23, 15, 4), RGB(5, 3, 2),
    /* 2: Korndy White Sneakers / Fluffy Vest / Pasterick Suit (Pure White + Gray + Dark Outline) */
    RGB(0, 0, 0), RGB(31, 31, 31), RGB(14, 15, 18), RGB(4, 3, 4),
    /* 3: Mr. Porky Upper Body / Pink Pencil Eraser (2-Tone Pink + Dark Outline) */
    RGB(0, 0, 0), RGB(31, 21, 21), RGB(25, 13, 14), RGB(4, 3, 4),
    /* 4: Mr. Porky Cargo Joggers (2-Tone Dark Olive + Hooves/Outline) */
    RGB(0, 0, 0), RGB(14, 15, 10), RGB(8, 9, 6), RGB(3, 3, 4),
    /* 5: Pillowhead (Orange Triangular Pillow Head + Blue Sweater + Outline) */
    RGB(0, 0, 0), RGB(31, 17, 5), RGB(7, 14, 28), RGB(4, 3, 4),
    /* 6: Calm Hedgehog / Pasterick Hedgehog Mullet (Warm Cream + Rich Brown Quills + Outline) */
    RGB(0, 0, 0), RGB(30, 25, 18), RGB(16, 10, 5), RGB(4, 3, 2),
    /* 7: Fluffy Bengal Tiger & Orange Duck Beak (Crisp White + Vibrant Tiger Orange + Black) */
    RGB(0, 0, 0), RGB(31, 31, 31), RGB(31, 15, 2), RGB(3, 2, 2),
};

void tiles_load_vram_data(void) {
    uint8_t prev_bank = _current_bank;
    SWITCH_ROM(1);

    /* VRAM Bank 0: BG/Font/UI tiles + Core Character & NPC Sprites (ROM Bank 1) */
    VBK_REG = VBK_BANK_0;
    set_bkg_data(0, BG_TILE_COUNT, bg_tileset_tiles);
    set_sprite_data(SPR_KORNDY_BASE,     40, korndy_tiles);
    set_sprite_data(SPR_KORNDY_POPPED,    6, korndy_tiles + (40U * 16U));
    set_sprite_data(SPR_PORKY_BASE,      54, porky_tiles);
    set_sprite_data(SPR_PILLOWHEAD_BASE, 16, npcs_tiles);

    /* VRAM Bank 1: Overworld Sprites (0x8000) + Portraits (0x9000) */
    VBK_REG = VBK_BANK_1;
    set_sprite_data(SPR1_FLUFFY_BASE,    18, fluffy_spr_tiles);
    set_sprite_data(SPR1_PASTERICK_BASE, 18, market_npcs_tiles);
    set_sprite_data(SPR1_DEPOT_CRATE,    18, depot_spr_tiles);
    set_sprite_data(SPR1_DISG_TAXI,      14, disguises_tiles);
    set_sprite_data(SPR1_ALEXANDER_BASE, 24, camp_npcs_tiles);
    set_sprite_data(SPR1_POP_BASE,       25, pop_fx_tiles);
    set_bkg_data(0, PORTRAIT_TILE_COUNT, portraits_tiles);
    VBK_REG = VBK_BANK_0;
    SWITCH_ROM(prev_bank);
}

void tiles_load_all_vram(void) {
    set_bkg_palette(0, 8, bg_palettes);
    set_sprite_palette(0, 8, spr_palettes);
    tiles_load_vram_data();
}

uint8_t char_to_tile(char c) {
    if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
    if (c >= 'A' && c <= 'Z') return (uint8_t)(1 + (c - 'A'));
    if (c >= '0' && c <= '9') return (uint8_t)(27 + (c - '0'));
    switch (c) {
        case '.':  return 37;
        case ',':  return 38;
        case '!':  return 39;
        case '?':  return 40;
        case '\'': return 41;
        case ':':  return 42;
        case '-':  return 43;
        case '&':  return 44;
        case '"':  return 45;
        case '/':  return 46;
        case '>':  return TILE_ARROW;
        case '*':  return TILE_HEART;
        case '(':  return 49;
        case ')':  return 50;
        default:   return TILE_SPACE;
    }
}
