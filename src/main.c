#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include "tiles.h"
#include "map_burrowen.h"
#include "dialogue.h"
#include "sound.h"

#define DIR_DOWN   0
#define DIR_UP     1
#define DIR_LEFT   2
#define DIR_RIGHT  3

#define TRAIL_LEN  16

typedef struct {
    int16_t x;
    int16_t y;
    uint8_t flip_x;
    uint8_t frame;
} TrailNode;

static TrailNode trail[TRAIL_LEN];
static uint8_t trail_head = 0;

static void draw_16x16_sprite(uint8_t oam_base, uint8_t base_tile, uint8_t pal,
                              int16_t sx, int16_t sy, uint8_t flip_x) {
    uint8_t prop;
    if (sx < -16 || sx >= 168 || sy < -16 || sy >= 152) {
        move_sprite(oam_base + 0, 0, 0);
        move_sprite(oam_base + 1, 0, 0);
        move_sprite(oam_base + 2, 0, 0);
        move_sprite(oam_base + 3, 0, 0);
        return;
    }

    if (!flip_x) {
        prop = pal;
        set_sprite_tile(oam_base + 0, base_tile + 0);
        set_sprite_tile(oam_base + 1, base_tile + 1);
        set_sprite_tile(oam_base + 2, base_tile + 2);
        set_sprite_tile(oam_base + 3, base_tile + 3);
    } else {
        prop = (uint8_t)(S_FLIPX | pal);
        set_sprite_tile(oam_base + 0, base_tile + 1);
        set_sprite_tile(oam_base + 1, base_tile + 0);
        set_sprite_tile(oam_base + 2, base_tile + 3);
        set_sprite_tile(oam_base + 3, base_tile + 2);
    }

    set_sprite_prop(oam_base + 0, prop);
    set_sprite_prop(oam_base + 1, prop);
    set_sprite_prop(oam_base + 2, prop);
    set_sprite_prop(oam_base + 3, prop);

    move_sprite(oam_base + 0, (uint8_t)(sx + 8),  (uint8_t)(sy + 16));
    move_sprite(oam_base + 1, (uint8_t)(sx + 16), (uint8_t)(sy + 16));
    move_sprite(oam_base + 2, (uint8_t)(sx + 8),  (uint8_t)(sy + 24));
    move_sprite(oam_base + 3, (uint8_t)(sx + 16), (uint8_t)(sy + 24));
}

static void hide_all_sprites(void) {
    uint8_t i;
    for (i = 0; i < 40; i++) {
        move_sprite(i, 0, 0);
    }
}

static void bkg_print(uint8_t x, uint8_t y, const char *s, uint8_t pal) {
    while (*s && x < 20) {
        VBK_REG = VBK_TILES;
        set_bkg_tile_xy(x, y, char_to_tile(*s));
        VBK_REG = VBK_ATTRIBUTES;
        set_bkg_tile_xy(x, y, pal);
        x++;
        s++;
    }
    VBK_REG = VBK_TILES;
}

static void run_title_screen(void) {
    uint8_t x, y, tick = 0;
    uint8_t keys, prev_keys;

    DISPLAY_OFF;
    HIDE_WIN;
    hide_all_sprites();
    move_bkg(0, 0);

    /* Clear visible 20x18 screen with midnight title palette */
    for (y = 0; y < 18; y++) {
        for (x = 0; x < 20; x++) {
            VBK_REG = VBK_TILES;
            set_bkg_tile_xy(x, y, TILE_SPACE);
            VBK_REG = VBK_ATTRIBUTES;
            set_bkg_tile_xy(x, y, PAL_TITLE);
        }
    }

    /* Decorative top and bottom accent stripes */
    for (x = 0; x < 20; x++) {
        VBK_REG = VBK_TILES;
        set_bkg_tile_xy(x, 1, TILE_ACCENT);
        set_bkg_tile_xy(x, 16, TILE_ACCENT);
        VBK_REG = VBK_ATTRIBUTES;
        set_bkg_tile_xy(x, 1, PAL_TITLE);
        set_bkg_tile_xy(x, 16, PAL_TITLE);
    }

    /* Twinkling stars */
    VBK_REG = VBK_TILES;
    set_bkg_tile_xy(2, 3, TILE_STAR);
    set_bkg_tile_xy(17, 3, TILE_STAR);
    set_bkg_tile_xy(3, 10, TILE_STAR);
    set_bkg_tile_xy(16, 10, TILE_STAR);

    /* Title text */
    bkg_print(1, 3,  "KORNDY & MR. PORKY", PAL_TITLE);
    bkg_print(3, 5,  "STICK TOGETHER",     PAL_TITLE);
    bkg_print(4, 7,  "- BURROWEN -",       PAL_TITLE);

    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;

    prev_keys = joypad();
    while (1) {
        vsync();
        tick++;

        /* Animated duo showcase in the center */
        {
            uint8_t f = (tick >> 4) & 1;
            draw_16x16_sprite(0, f ? SPR_KORNDY_F1 : SPR_KORNDY_F0, OPAL_KORNDY, 60, 74, 0);
            draw_16x16_sprite(4, f ? SPR_PORKY_F0  : SPR_PORKY_F1,  OPAL_PORKY,  84, 74, 1);
        }

        /* Blinking PRESS START prompt */
        if ((tick & 0x1F) == 0) {
            if (tick & 0x20) {
                bkg_print(4, 13, "           ", PAL_TITLE);
            } else {
                bkg_print(4, 13, "PRESS START", PAL_TITLE);
            }
        }

        keys = joypad();
        if (((keys & (J_START | J_A)) != 0) && ((prev_keys & (J_START | J_A)) == 0)) {
            sfx_start();
            bkg_print(4, 13, "PRESS START", PAL_TITLE);
            for (y = 0; y < 20; y++) {
                vsync();
            }
            break;
        }
        prev_keys = keys;
    }

    while (joypad() & (J_START | J_A)) {
        vsync();
    }
}

static uint8_t can_move_to(int16_t nx, int16_t ny) {
    /* 10x8 foot hitbox inside 16x16 character sprite */
    if (map_is_solid_px(nx + 3,  ny + 7))  return 0;
    if (map_is_solid_px(nx + 12, ny + 7))  return 0;
    if (map_is_solid_px(nx + 3,  ny + 14)) return 0;
    if (map_is_solid_px(nx + 12, ny + 14)) return 0;
    return 1;
}

static void init_trail(int16_t start_x, int16_t start_y) {
    uint8_t i;
    for (i = 0; i < TRAIL_LEN; i++) {
        trail[i].x = start_x;
        trail[i].y = start_y + (int16_t)(TRAIL_LEN - i);
        trail[i].flip_x = 0;
        trail[i].frame = 0;
    }
    trail_head = TRAIL_LEN - 1;
}

static void push_trail(int16_t x, int16_t y, uint8_t flip_x, uint8_t frame) {
    trail_head = (uint8_t)((trail_head + 1) & (TRAIL_LEN - 1));
    trail[trail_head].x = x;
    trail[trail_head].y = y;
    trail[trail_head].flip_x = flip_x;
    trail[trail_head].frame = frame;
}

static void run_overworld(void) {
    int16_t lead_x = 120;
    int16_t lead_y = 128;
    uint8_t lead_dir = DIR_UP;
    uint8_t lead_flip = 0;
    uint8_t lead_char = CHAR_KORNDY;
    uint8_t walk_ticks = 0;
    uint8_t npc_ticks = 0;
    uint8_t keys, prev_keys = 0;

    DISPLAY_OFF;
    HIDE_WIN;
    hide_all_sprites();

    map_burrowen_init();
    map_burrowen_upload_vram();
    init_trail(lead_x, lead_y);

    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;

    while (1) {
        int16_t dx = 0, dy = 0;
        int16_t cam_x, cam_y;
        uint8_t moved = 0;
        uint8_t lead_frame, fol_idx;
        uint8_t lead_tile, lead_pal, fol_tile, fol_pal;
        uint8_t ph_frame, hh_frame;

        keys = joypad();

        /* 1. Duo Swap on SELECT */
        if ((keys & J_SELECT) && !(prev_keys & J_SELECT)) {
            lead_char = (lead_char == CHAR_KORNDY) ? CHAR_PORKY : CHAR_KORNDY;
            sfx_swap(lead_char == CHAR_PORKY);
        }

        /* 2. Movement */
        if (keys & J_LEFT)  { dx = -1; lead_dir = DIR_LEFT;  lead_flip = 1; }
        else if (keys & J_RIGHT) { dx = 1; lead_dir = DIR_RIGHT; lead_flip = 0; }

        if (keys & J_UP)    { dy = -1; lead_dir = DIR_UP; }
        else if (keys & J_DOWN)  { dy = 1; lead_dir = DIR_DOWN; }

        if (dx != 0 && can_move_to(lead_x + dx, lead_y)) {
            lead_x += dx;
            moved = 1;
        }
        if (dy != 0 && can_move_to(lead_x, lead_y + dy)) {
            lead_y += dy;
            moved = 1;
        }

        if (moved) {
            walk_ticks++;
            lead_frame = (walk_ticks >> 3) & 1;
            push_trail(lead_x, lead_y, lead_flip, lead_frame);
        } else {
            lead_frame = 0;
        }

        /* 3. North Farmers Market Exit Teaser */
        if (lead_y < 14 && lead_x >= 104 && lead_x <= 144) {
            sfx_bump();
            dialogue_show_interaction(INTERACT_NORTH_EXIT, lead_char);
            lead_y = 18;
            keys = joypad();
        }

        /* 4. Interact with A button */
        if ((keys & J_A) && !(prev_keys & J_A)) {
            int16_t probe_x = lead_x + 8;
            int16_t probe_y = lead_y + 10;
            uint8_t target;

            if (lead_dir == DIR_UP)         probe_y -= 12;
            else if (lead_dir == DIR_DOWN)  probe_y += 12;
            else if (lead_dir == DIR_LEFT)  probe_x -= 12;
            else                            probe_x += 12;

            target = map_check_interact(probe_x, probe_y);
            if (target != INTERACT_NONE) {
                dialogue_show_interaction(target, lead_char);
                keys = joypad();
            }
        }

        prev_keys = keys;

        /* 5. Camera centered on lead, clamped to 32x32 map bounds */
        cam_x = lead_x - 72;
        cam_y = lead_y - 64;
        if (cam_x < 0) cam_x = 0;
        if (cam_x > 96) cam_x = 96;
        if (cam_y < 0) cam_y = 0;
        if (cam_y > 112) cam_y = 112;

        /* 6. Compute sprite frames */
        fol_idx = (uint8_t)((trail_head + 1) & (TRAIL_LEN - 1));
        if (lead_char == CHAR_KORNDY) {
            lead_tile = lead_frame ? SPR_KORNDY_F1 : SPR_KORNDY_F0;
            lead_pal  = OPAL_KORNDY;
            fol_tile  = trail[fol_idx].frame ? SPR_PORKY_F1 : SPR_PORKY_F0;
            fol_pal   = OPAL_PORKY;
        } else {
            lead_tile = lead_frame ? SPR_PORKY_F1 : SPR_PORKY_F0;
            lead_pal  = OPAL_PORKY;
            fol_tile  = trail[fol_idx].frame ? SPR_KORNDY_F1 : SPR_KORNDY_F0;
            fol_pal   = OPAL_KORNDY;
        }

        npc_ticks++;
        ph_frame = (npc_ticks & 0x40) ? SPR_PILLOWHEAD_F1 : SPR_PILLOWHEAD_F0;
        hh_frame = (npc_ticks & 0x20) ? SPR_HEDGEHOG_F1   : SPR_HEDGEHOG_F0;

        /* 7. VSync & Hardware Update */
        vsync();
        move_bkg((uint8_t)cam_x, (uint8_t)cam_y);

        /* Draw Lead (OAM 0..3), Follower (OAM 4..7), Pillowhead (8..11), Hedgehog (12..15) */
        draw_16x16_sprite(0,  lead_tile, lead_pal,
                          lead_x - cam_x, lead_y - cam_y, lead_flip);
        draw_16x16_sprite(4,  fol_tile,  fol_pal,
                          trail[fol_idx].x - cam_x, trail[fol_idx].y - cam_y,
                          trail[fol_idx].flip_x);
        draw_16x16_sprite(8,  ph_frame,  OPAL_PILLOWHEAD,
                          PILLOWHEAD_X - cam_x, PILLOWHEAD_Y - cam_y, 0);
        draw_16x16_sprite(12, hh_frame,  OPAL_HEDGEHOG,
                          HEDGEHOG_X - cam_x, HEDGEHOG_Y - cam_y, 0);
    }
}

void main(void) {
    DISPLAY_OFF;
    sound_init();

    set_bkg_palette(0, 8, bg_palettes);
    set_sprite_palette(0, 4, spr_palettes);
    set_bkg_data(0, BG_TILE_COUNT, bg_tiles);
    set_sprite_data(0, SPR_TILE_COUNT, spr_tiles);
    SPRITES_8x8;

    run_title_screen();
    run_overworld();
}
