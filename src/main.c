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

#define TRAIL_LEN  20

#define ACTOR_KORNDY     0
#define ACTOR_PORKY      1
#define ACTOR_PILLOWHEAD 2
#define ACTOR_HEDGEHOG   3

typedef struct {
    int16_t x;
    int16_t y;
    uint8_t dir;
    uint8_t frame;
} TrailNode;

typedef struct {
    uint8_t kind;
    int16_t sx;
    int16_t sy;
    int16_t foot_y;
    uint8_t dir;
    uint8_t frame;
} ActorDraw;

static TrailNode trail[TRAIL_LEN];
static uint8_t trail_head = 0;

static uint8_t dir_to_frame_index(uint8_t dir, uint8_t step) {
    if (dir == DIR_DOWN) return step ? 1 : 0;
    if (dir == DIR_UP)   return step ? 3 : 2;
    return step ? 5 : 4;
}

static uint8_t draw_16x16_npc(uint8_t oam, uint8_t base_tile, uint8_t pal,
                              int16_t sx, int16_t sy) {
    if (sx < -16 || sx >= 168 || sy < -16 || sy >= 152) {
        return oam;
    }
    set_sprite_tile(oam + 0, base_tile + 0);
    set_sprite_tile(oam + 1, base_tile + 1);
    set_sprite_tile(oam + 2, base_tile + 2);
    set_sprite_tile(oam + 3, base_tile + 3);
    set_sprite_prop(oam + 0, pal);
    set_sprite_prop(oam + 1, pal);
    set_sprite_prop(oam + 2, pal);
    set_sprite_prop(oam + 3, pal);
    move_sprite(oam + 0, (uint8_t)(sx + 8),  (uint8_t)(sy + 16));
    move_sprite(oam + 1, (uint8_t)(sx + 16), (uint8_t)(sy + 16));
    move_sprite(oam + 2, (uint8_t)(sx + 8),  (uint8_t)(sy + 24));
    move_sprite(oam + 3, (uint8_t)(sx + 16), (uint8_t)(sy + 24));
    return (uint8_t)(oam + 4);
}

/*
 * Dual-palette 16x16 Korndy (+ 8x8 white sneaker overlay = 5 OAMs):
 * - Sneaker OAM emitted FIRST so CGB OAM priority draws white shoes on top
 * - Top row uses OPAL_KORNDY_HEAD (peach human face + blonde hair/corn tip)
 * - Bottom row uses OPAL_KORNDY_BODY (golden corn suit + green husk collar)
 */
static uint8_t draw_korndy(uint8_t oam, int16_t sx, int16_t sy, uint8_t dir, uint8_t step) {
    uint8_t flip_x = (dir == DIR_LEFT) ? 1 : 0;
    uint8_t fidx = dir_to_frame_index(dir, step);
    uint8_t base = (uint8_t)(SPR_KORNDY_BASE + fidx * 4);
    uint8_t shoe_tile;
    uint8_t p_head, p_body, p_shoe;

    if (sx < -16 || sx >= 168 || sy < -16 || sy >= 152) {
        return oam;
    }

    if (dir == DIR_LEFT || dir == DIR_RIGHT) {
        shoe_tile = (uint8_t)(SPR_KORNDY_SHOES + (step ? 1 : 2));
    } else {
        shoe_tile = (uint8_t)(SPR_KORNDY_SHOES + (step ? 1 : 0));
    }

    p_head = flip_x ? (uint8_t)(S_FLIPX | OPAL_KORNDY_HEAD)  : OPAL_KORNDY_HEAD;
    p_body = flip_x ? (uint8_t)(S_FLIPX | OPAL_KORNDY_BODY)  : OPAL_KORNDY_BODY;
    p_shoe = flip_x ? (uint8_t)(S_FLIPX | OPAL_KORNDY_SHOES) : OPAL_KORNDY_SHOES;

    /* 1. White sneakers overlay (centered at sx+4, sy+8) */
    set_sprite_tile(oam, shoe_tile);
    set_sprite_prop(oam, p_shoe);
    move_sprite(oam, (uint8_t)(sx + 12), (uint8_t)(sy + 24));
    oam++;

    /* 2. 16x16 Head (top) + Corn Suit Body (bottom) */
    if (!flip_x) {
        set_sprite_tile(oam + 0, base + 0);
        set_sprite_tile(oam + 1, base + 1);
        set_sprite_tile(oam + 2, base + 2);
        set_sprite_tile(oam + 3, base + 3);
    } else {
        set_sprite_tile(oam + 0, base + 1);
        set_sprite_tile(oam + 1, base + 0);
        set_sprite_tile(oam + 2, base + 3);
        set_sprite_tile(oam + 3, base + 2);
    }
    set_sprite_prop(oam + 0, p_head);
    set_sprite_prop(oam + 1, p_head);
    set_sprite_prop(oam + 2, p_body);
    set_sprite_prop(oam + 3, p_body);

    move_sprite(oam + 0, (uint8_t)(sx + 8),  (uint8_t)(sy + 16));
    move_sprite(oam + 1, (uint8_t)(sx + 16), (uint8_t)(sy + 16));
    move_sprite(oam + 2, (uint8_t)(sx + 8),  (uint8_t)(sy + 24));
    move_sprite(oam + 3, (uint8_t)(sx + 16), (uint8_t)(sy + 24));
    return (uint8_t)(oam + 4);
}

/*
 * Dual-palette 24x24 Mr. Porky (3x3 tiles = 9 OAMs):
 * - Aligned to logical 16x16 foot box via (sx - 4, sy - 8)
 * - Rows 0 & 1: OPAL_PORKY_SKIN (2-tone muscular pink)
 * - Row 2:      OPAL_PORKY_PANTS (dark olive cargo joggers & hooves)
 */
static uint8_t draw_porky(uint8_t oam, int16_t sx, int16_t sy, uint8_t dir, uint8_t step) {
    uint8_t flip_x = (dir == DIR_LEFT) ? 1 : 0;
    uint8_t fidx = dir_to_frame_index(dir, step);
    uint8_t base = (uint8_t)(SPR_PORKY_BASE + fidx * 9);
    uint8_t r, c;
    int16_t px = sx - 4;
    int16_t py = sy - 8;

    if (px < -24 || px >= 168 || py < -24 || py >= 152) {
        return oam;
    }

    for (r = 0; r < 3; r++) {
        uint8_t pal = (r < 2) ? OPAL_PORKY_SKIN : OPAL_PORKY_PANTS;
        uint8_t prop = flip_x ? (uint8_t)(S_FLIPX | pal) : pal;
        for (c = 0; c < 3; c++) {
            uint8_t src_c = flip_x ? (uint8_t)(2 - c) : c;
            set_sprite_tile(oam, (uint8_t)(base + r * 3 + src_c));
            set_sprite_prop(oam, prop);
            move_sprite(oam, (uint8_t)(px + 8 + c * 8), (uint8_t)(py + 16 + r * 8));
            oam++;
        }
    }
    return oam;
}

static void hide_sprites_from(uint8_t start_oam) {
    uint8_t i;
    for (i = start_oam; i < 40; i++) {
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
    hide_sprites_from(0);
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
    bkg_print(1, 3, "KORNDY & MR. PORKY", PAL_TITLE);
    bkg_print(3, 5, "STICK TOGETHER",     PAL_TITLE);
    bkg_print(4, 7, "- BURROWEN -",       PAL_TITLE);

    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;

    prev_keys = joypad();
    while (1) {
        uint8_t f, oam;
        vsync();
        tick++;

        /* Animated duo showcase: 16x16 Korndy & towering 24x24 Mr. Porky */
        f = (tick >> 4) & 1;
        oam = 0;
        oam = draw_korndy(oam, 58, 78, DIR_DOWN, f);
        oam = draw_porky(oam,  88, 78, DIR_DOWN, (uint8_t)(1 - f));
        hide_sprites_from(oam);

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
    /* 10x8 foot hitbox inside logical 16x16 character base */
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
        trail[i].dir = DIR_UP;
        trail[i].frame = 0;
    }
    trail_head = TRAIL_LEN - 1;
}

static void push_trail(int16_t x, int16_t y, uint8_t dir, uint8_t frame) {
    trail_head++;
    if (trail_head >= TRAIL_LEN) trail_head = 0;
    trail[trail_head].x = x;
    trail[trail_head].y = y;
    trail[trail_head].dir = dir;
    trail[trail_head].frame = frame;
}

static void sort_actors_by_foot_y_desc(ActorDraw *a, uint8_t n) {
    uint8_t i, j;
    for (i = 1; i < n; i++) {
        ActorDraw key = a[i];
        j = i;
        while (j > 0 && a[j - 1].foot_y < key.foot_y) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = key;
    }
}

static void run_overworld(void) {
    int16_t lead_x = 120;
    int16_t lead_y = 128;
    uint8_t lead_dir = DIR_UP;
    uint8_t lead_char = CHAR_KORNDY;
    uint8_t walk_ticks = 0;
    uint8_t npc_ticks = 0;
    uint8_t keys, prev_keys = 0;

    DISPLAY_OFF;
    HIDE_WIN;
    hide_sprites_from(0);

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
        uint8_t lead_frame, fol_idx, i, oam;
        ActorDraw actors[4];

        keys = joypad();

        /* 1. Duo Swap on SELECT */
        if ((keys & J_SELECT) && !(prev_keys & J_SELECT)) {
            lead_char = (lead_char == CHAR_KORNDY) ? CHAR_PORKY : CHAR_KORNDY;
            sfx_swap(lead_char == CHAR_PORKY);
        }

        /* 2. 4-Way Movement & Directional Facing */
        if (keys & J_LEFT)       { dx = -1; lead_dir = DIR_LEFT; }
        else if (keys & J_RIGHT) { dx =  1; lead_dir = DIR_RIGHT; }

        if (keys & J_UP)         { dy = -1; if (dx == 0) lead_dir = DIR_UP; }
        else if (keys & J_DOWN)  { dy =  1; if (dx == 0) lead_dir = DIR_DOWN; }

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
            push_trail(lead_x, lead_y, lead_dir, lead_frame);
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

        /* 6. Assemble all 4 actors and Y-sort by foot_y descending (CGB OAM 0 = front) */
        fol_idx = (uint8_t)(trail_head + 1);
        if (fol_idx >= TRAIL_LEN) fol_idx = 0;
        npc_ticks++;

        actors[0].kind   = (lead_char == CHAR_KORNDY) ? ACTOR_KORNDY : ACTOR_PORKY;
        actors[0].sx     = lead_x - cam_x;
        actors[0].sy     = lead_y - cam_y;
        actors[0].foot_y = lead_y + 15;
        actors[0].dir    = lead_dir;
        actors[0].frame  = lead_frame;

        actors[1].kind   = (lead_char == CHAR_KORNDY) ? ACTOR_PORKY : ACTOR_KORNDY;
        actors[1].sx     = trail[fol_idx].x - cam_x;
        actors[1].sy     = trail[fol_idx].y - cam_y;
        actors[1].foot_y = trail[fol_idx].y + 15;
        actors[1].dir    = trail[fol_idx].dir;
        actors[1].frame  = moved ? trail[fol_idx].frame : 0;

        actors[2].kind   = ACTOR_PILLOWHEAD;
        actors[2].sx     = PILLOWHEAD_X - cam_x;
        actors[2].sy     = PILLOWHEAD_Y - cam_y;
        actors[2].foot_y = PILLOWHEAD_Y + 15;
        actors[2].dir    = DIR_DOWN;
        actors[2].frame  = (npc_ticks & 0x40) ? 1 : 0;

        actors[3].kind   = ACTOR_HEDGEHOG;
        actors[3].sx     = HEDGEHOG_X - cam_x;
        actors[3].sy     = HEDGEHOG_Y - cam_y;
        actors[3].foot_y = HEDGEHOG_Y + 14;
        actors[3].dir    = DIR_DOWN;
        actors[3].frame  = (npc_ticks & 0x20) ? 1 : 0;

        sort_actors_by_foot_y_desc(actors, 4);

        /* 7. VSync & Hardware Update */
        vsync();
        move_bkg((uint8_t)cam_x, (uint8_t)cam_y);

        oam = 0;
        for (i = 0; i < 4; i++) {
            switch (actors[i].kind) {
                case ACTOR_KORNDY:
                    oam = draw_korndy(oam, actors[i].sx, actors[i].sy,
                                      actors[i].dir, actors[i].frame);
                    break;
                case ACTOR_PORKY:
                    oam = draw_porky(oam, actors[i].sx, actors[i].sy,
                                     actors[i].dir, actors[i].frame);
                    break;
                case ACTOR_PILLOWHEAD:
                    oam = draw_16x16_npc(oam,
                        (uint8_t)(SPR_PILLOWHEAD_BASE + actors[i].frame * 4),
                        OPAL_PILLOWHEAD, actors[i].sx, actors[i].sy);
                    break;
                case ACTOR_HEDGEHOG:
                    oam = draw_16x16_npc(oam,
                        (uint8_t)(SPR_HEDGEHOG_BASE + actors[i].frame * 4),
                        OPAL_HEDGEHOG, actors[i].sx, actors[i].sy);
                    break;
            }
        }
        hide_sprites_from(oam);
    }
}

void main(void) {
    DISPLAY_OFF;
    sound_init();
    tiles_load_all_vram();
    SPRITES_8x8;

    run_title_screen();
    run_overworld();
}
