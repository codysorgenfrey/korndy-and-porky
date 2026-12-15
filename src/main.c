#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include "tiles.h"
#include "map_burrowen.h"
#include "dialogue.h"
#include "conv_view.h"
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
 * Dual-palette 16x24 Korndy (2x3 tiles + 8x8 white sneaker overlay = 7 OAMs):
 * - Aligned to logical 16x16 foot box via (sx, sy - 8)
 * - Sneaker OAM emitted FIRST so CGB OAM priority draws white shoes on top
 * - Row 0 (y=0..7):  OPAL_KORNDY_BODY (golden corn-cob tip + silk + top hair)
 * - Row 1 (y=8..15): OPAL_KORNDY_HEAD (messy blonde hair + peach human face)
 * - Row 2 (y=16..23):OPAL_KORNDY_BODY (textured yellow corn-kernel suit)
 */
static uint8_t draw_korndy(uint8_t oam, int16_t sx, int16_t sy, uint8_t dir, uint8_t step) {
    uint8_t flip_x = (dir == DIR_LEFT) ? 1 : 0;
    uint8_t fidx = dir_to_frame_index(dir, step);
    uint8_t base = (uint8_t)(SPR_KORNDY_BASE + fidx * 6);
    uint8_t shoe_tile, r, c;
    uint8_t p_shoe;
    int16_t ky = sy - 8;

    if (sx < -16 || sx >= 168 || ky < -24 || ky >= 152) {
        return oam;
    }

    if (dir == DIR_LEFT || dir == DIR_RIGHT) {
        shoe_tile = (uint8_t)(SPR_KORNDY_SHOES + (step ? 1 : 2));
    } else {
        shoe_tile = (uint8_t)(SPR_KORNDY_SHOES + (step ? 1 : 0));
    }

    p_shoe = flip_x ? (uint8_t)(S_FLIPX | OPAL_KORNDY_SHOES) : OPAL_KORNDY_SHOES;

    /* 1. White sneakers overlay (centered on Row 2 at sx+4, ky+16) */
    set_sprite_tile(oam, shoe_tile);
    set_sprite_prop(oam, p_shoe);
    move_sprite(oam, (uint8_t)(sx + 12), (uint8_t)(ky + 32));
    oam++;

    /* 2. 16x24 Korndy: Row 0 corn tip, Row 1 peach face & hair, Row 2 corn suit */
    for (r = 0; r < 3; r++) {
        uint8_t pal = (r == 1) ? OPAL_KORNDY_HEAD : OPAL_KORNDY_BODY;
        uint8_t prop = flip_x ? (uint8_t)(S_FLIPX | pal) : pal;
        for (c = 0; c < 2; c++) {
            uint8_t src_c = flip_x ? (uint8_t)(1 - c) : c;
            set_sprite_tile(oam, (uint8_t)(base + r * 2 + src_c));
            set_sprite_prop(oam, prop);
            move_sprite(oam, (uint8_t)(sx + 8 + c * 8), (uint8_t)(ky + 16 + r * 8));
            oam++;
        }
    }
    return oam;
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

/* --- Opening Scene 1 & Scene 2 Scripted Sequences --- */
static const DialoguePage dlg_wakeup[] = {
    { "KORNDY", PORTRAIT_KORNDY, "MORNIN', QUILVANE! TIME TO..." },
    { "KORNDY", PORTRAIT_KORNDY, "RADIATE HIGH-FRUCTOSE CHARISMA!" },
};

static const DialoguePage dlg_microwave_pre[] = {
    { "MICROWAVE", PORTRAIT_NONE, "A SCORCHED MICROWAVE." },
    { "MICROWAVE", PORTRAIT_NONE, "THE 'POPCORN' BUTTON IS TAPED OVER: NEVER AGAIN." },
};

static const DialoguePage dlg_microwave_post[] = {
    { "KORNDY", PORTRAIT_KORNDY, "WHEW! STILL SMELLS LIKE '04 IN HERE!" },
};

static const DialoguePage dlg_toestub[] = {
    { "KORNDY", PORTRAIT_KORNDY, "BONK! OW!! STUBBED MY TOE ON THE DOORFRAME!!" },
    { "KORNDY", PORTRAIT_KORNDY, "HAHA! TOTALLY FINE! LOVE THAT DOORFRAME!" },
};

static const DialoguePage dlg_pillowhead_first[] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "WHOA, HEARD THAT DOORFRAME!" },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "PULL UP A CUSHION, MAN." },
};

static const DialoguePage dlg_pillowhead_repeat[] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "PULL UP A CUSHION ANYTIME, MAN." },
};

static const DialoguePage dlg_couch_save_first[] = {
    { "REST & SAVE", PORTRAIT_NONE, "TOES UN-STUBBED! HP RESTORED & GAME SAVED." },
};

static const DialoguePage dlg_couch_save_repeat[] = {
    { "REST & SAVE", PORTRAIT_NONE, "HP RESTORED & GAME SAVED." },
};

static const DialoguePage dlg_megaphone[] = {
    { "MEGAPHONE",  PORTRAIT_NONE,       "FREE SAMPLES! COME GET YOUR FREE SAMPLES..." },
    { "MEGAPHONE",  PORTRAIT_NONE,       "AT THE BURROWEN FARMERS MARKET!" },
    { "KORNDY",     PORTRAIT_KORNDY,     "FREE SAMPLES! SAY LESS, BESTIE!" },
    { "KORNDY",     PORTRAIT_KORNDY,     "HEADING NORTH!" },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "HAVE FUN, MAN! DON'T GET BOILED." },
};

/* Temporary 4-color flash palettes for comedic half-second cuts */
static const palette_color_t pal_sepia_pop[4] = {
    RGB(31, 24, 14), RGB(29, 14, 6), RGB(18, 5, 3), RGB(5, 1, 1),
};

static const palette_color_t pal_metal_rage[4] = {
    RGB(28, 3, 3), RGB(18, 1, 1), RGB(8, 0, 0), RGB(0, 0, 0),
};

static void fx_flash_shake(const palette_color_t *pal4, uint8_t frames,
                           int16_t cam_x, int16_t cam_y) {
    uint8_t i, p;
    static const int8_t shake_x[4] = { -3, 3, -2, 2 };
    static const int8_t shake_y[4] = {  2, -2, -3, 3 };

    vsync();
    for (p = 0; p < 8; p++) {
        set_bkg_palette(p, 1, pal4);
    }
    for (p = 0; p < 7; p++) {
        set_sprite_palette(p, 1, pal4);
    }

    for (i = 0; i < frames; i++) {
        vsync();
        move_bkg((uint8_t)(cam_x + shake_x[i & 3]),
                 (uint8_t)(cam_y + shake_y[i & 3]));
    }

    vsync();
    set_bkg_palette(0, 8, bg_palettes);
    set_sprite_palette(0, 7, spr_palettes);
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
}

static void fx_tremor(uint8_t frames, int16_t cam_x, int16_t cam_y) {
    uint8_t i;
    static const int8_t shake[4] = { -2, 2, -1, 1 };
    for (i = 0; i < frames; i++) {
        vsync();
        move_bkg((uint8_t)(cam_x + shake[i & 3]), (uint8_t)cam_y);
    }
    vsync();
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);
}

static void render_scene(int16_t lead_x, int16_t lead_y, uint8_t lead_dir,
                         uint8_t lead_char, uint8_t lead_frame,
                         uint8_t moved, uint8_t npc_ticks, uint8_t porky_joined,
                         int16_t *out_cam_x, int16_t *out_cam_y) {
    int16_t cam_x, cam_y;
    uint8_t count = 0, i, oam;
    ActorDraw actors[4];

    if (map_current() == MAP_BUNGALOW) {
        cam_x = 0;
        cam_y = 0;
    } else {
        cam_x = lead_x - 72;
        cam_y = lead_y - 64;
        if (cam_x < 0) cam_x = 0;
        if (cam_x > 96) cam_x = 96;
        if (cam_y < 0) cam_y = 0;
        if (cam_y > 112) cam_y = 112;
    }

    actors[count].kind   = (lead_char == CHAR_KORNDY) ? ACTOR_KORNDY : ACTOR_PORKY;
    actors[count].sx     = lead_x - cam_x;
    actors[count].sy     = lead_y - cam_y;
    actors[count].foot_y = lead_y + 15;
    actors[count].dir    = lead_dir;
    actors[count].frame  = lead_frame;
    count++;

    if (porky_joined) {
        uint8_t fol_idx = (uint8_t)(trail_head + 1);
        if (fol_idx >= TRAIL_LEN) fol_idx = 0;
        actors[count].kind   = (lead_char == CHAR_KORNDY) ? ACTOR_PORKY : ACTOR_KORNDY;
        actors[count].sx     = trail[fol_idx].x - cam_x;
        actors[count].sy     = trail[fol_idx].y - cam_y;
        actors[count].foot_y = trail[fol_idx].y + 15;
        actors[count].dir    = trail[fol_idx].dir;
        actors[count].frame  = moved ? trail[fol_idx].frame : 0;
        count++;
    }

    if (map_current() == MAP_BUNGALOW) {
        /* Tiny calm hedgehog sitting on the kitchen table */
        actors[count].kind   = ACTOR_HEDGEHOG;
        actors[count].sx     = HEDGEHOG_INT_X - cam_x;
        actors[count].sy     = HEDGEHOG_INT_Y - cam_y;
        actors[count].foot_y = HEDGEHOG_INT_Y + 14;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (npc_ticks & 0x20) ? 1 : 0;
        count++;
    } else {
        actors[count].kind   = ACTOR_PILLOWHEAD;
        actors[count].sx     = PILLOWHEAD_X - cam_x;
        actors[count].sy     = PILLOWHEAD_Y - cam_y;
        actors[count].foot_y = PILLOWHEAD_Y + 15;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (npc_ticks & 0x40) ? 1 : 0;
        count++;

        actors[count].kind   = ACTOR_HEDGEHOG;
        actors[count].sx     = HEDGEHOG_X - cam_x;
        actors[count].sy     = HEDGEHOG_Y - cam_y;
        actors[count].foot_y = HEDGEHOG_Y + 14;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (npc_ticks & 0x20) ? 1 : 0;
        count++;
    }

    sort_actors_by_foot_y_desc(actors, count);

    vsync();
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);

    oam = 0;
    for (i = 0; i < count; i++) {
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

    *out_cam_x = cam_x;
    *out_cam_y = cam_y;
}

static void switch_map(uint8_t next_map, int16_t spawn_x, int16_t spawn_y,
                       uint8_t spawn_dir, uint8_t lead_char, uint8_t npc_ticks,
                       uint8_t porky_joined, int16_t *lead_x, int16_t *lead_y,
                       uint8_t *lead_dir, int16_t *cam_x, int16_t *cam_y) {
    sfx_door();
    screen_fade_out_black(bg_palettes, 8, spr_palettes, 7);

    /* Load next map & reposition camera/sprites while LCD stays ON and palettes are black */
    HIDE_WIN;
    hide_sprites_from(0);
    map_load(next_map);
    *lead_x = spawn_x;
    *lead_y = spawn_y;
    *lead_dir = spawn_dir;
    init_trail(spawn_x, spawn_y);
    render_scene(*lead_x, *lead_y, *lead_dir, lead_char, 0, 0,
                 npc_ticks, porky_joined, cam_x, cam_y);
    SHOW_BKG;
    SHOW_SPRITES;

    screen_fade_in_black(bg_palettes, 8, spr_palettes, 7);
}

static void run_overworld(void) {
    /* Scene 1: Start solo as Korndy inside his loudly decorated bungalow */
    int16_t lead_x = 48;
    int16_t lead_y = 64;
    int16_t cam_x = 0, cam_y = 0;
    uint8_t lead_dir = DIR_DOWN;
    uint8_t lead_char = CHAR_KORNDY;
    uint8_t porky_joined = 0;
    uint8_t stubbed_toe = 0;
    uint8_t had_coffee = 0;
    uint8_t megaphone_heard = 0;
    uint8_t walk_ticks = 0;
    uint8_t npc_ticks = 0;
    uint8_t keys, prev_keys = 0;
    uint8_t i;

    DISPLAY_OFF;
    HIDE_WIN;
    hide_sprites_from(0);

    map_load(MAP_BUNGALOW);
    init_trail(lead_x, lead_y);

    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;

    /* Opening Wake-Up Beat */
    for (i = 0; i < 12; i++) {
        npc_ticks++;
        render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                     npc_ticks, porky_joined, &cam_x, &cam_y);
    }
    dialogue_show_pages(dlg_wakeup, 2);
    prev_keys = joypad();

    while (1) {
        int16_t dx = 0, dy = 0;
        uint8_t moved = 0;
        uint8_t lead_frame;

        keys = joypad();

        /* 1. Duo Swap on SELECT (gated behind porky_joined) */
        if ((keys & J_SELECT) && !(prev_keys & J_SELECT)) {
            if (porky_joined) {
                lead_char = (lead_char == CHAR_KORNDY) ? CHAR_PORKY : CHAR_KORNDY;
                sfx_swap(lead_char == CHAR_PORKY);
            } else {
                sfx_bump();
            }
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

        /* 3. Door Transitions & Map Triggers */
        if (map_current() == MAP_BUNGALOW) {
            /* Stepping onto front exit doormat -> Toe-stub gag inside doorway, then exit */
            if (lead_y >= 106 && lead_x >= 66 && lead_x <= 82) {
                if (!stubbed_toe) {
                    /* BONK! Nudge Korndy back 3px from the doorframe */
                    lead_y -= 3;
                    render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                 npc_ticks, porky_joined, &cam_x, &cam_y);
                    /* 0.5s black-and-red heavy-metal rage flash + screen shake */
                    sfx_rage();
                    fx_flash_shake(pal_metal_rage, 28, cam_x, cam_y);
                    dialogue_show_pages(dlg_toestub, 2);
                    stubbed_toe = 1;
                }
                switch_map(MAP_BURROWEN, 52, 72, DIR_DOWN, lead_char, npc_ticks,
                           porky_joined, &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
        } else {
            /* Re-enter Korndy's Bungalow by walking up into the front door */
            if ((keys & J_UP) && lead_y <= 68 && lead_x >= 46 && lead_x <= 60) {
                switch_map(MAP_BUNGALOW, 72, 92, DIR_UP, lead_char, npc_ticks,
                           porky_joined, &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }

            /* North Farmers Market Exit */
            if (lead_y < 14 && lead_x >= 104 && lead_x <= 144) {
                sfx_bump();
                dialogue_show_interaction(INTERACT_NORTH_EXIT, lead_char,
                                          megaphone_heard, cam_x, cam_y);
                lead_y = 18;
                keys = joypad();
            }
        }

        /* 4. Interact with A button */
        if ((keys & J_A) && !(prev_keys & J_A)) {
            int16_t near_x = lead_x + 8;
            int16_t near_y = lead_y + 10;
            int16_t far_x  = lead_x + 8;
            int16_t far_y  = lead_y + 10;
            uint8_t target;

            if (lead_dir == DIR_UP)         { near_y -= 6;  far_y -= 12; }
            else if (lead_dir == DIR_DOWN)  { near_y += 6;  far_y += 12; }
            else if (lead_dir == DIR_LEFT)  { near_x -= 6;  far_x -= 12; }
            else                            { near_x += 6;  far_x += 12; }

            target = map_check_interact(near_x, near_y);
            if (target == INTERACT_NONE) {
                target = map_check_interact(far_x, far_y);
            }
            if (target == INTERACT_MICROWAVE) {
                /* Scorched Microwave Flashback POP! Gag */
                dialogue_show_pages(dlg_microwave_pre, 2);
                sfx_pop();
                fx_flash_shake(pal_sepia_pop, 30, cam_x, cam_y);
                dialogue_show_pages(dlg_microwave_post, 1);
                keys = joypad();
            } else if (target == INTERACT_PILLOWHEAD && lead_char == CHAR_KORNDY) {
                /* Scene 2, Errand #1: Zoomed-in Coffee Chat with Pillowhead */
                if (!had_coffee) {
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD,
                                  dlg_pillowhead_first, 2, cam_x, cam_y);
                } else {
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD,
                                  dlg_pillowhead_repeat, 1, cam_x, cam_y);
                }

                /* Hop onto couch cushion beside Pillowhead for cozy snuggle */
                lead_x = 180;
                lead_y = 70;
                lead_dir = DIR_DOWN;
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, &cam_x, &cam_y);
                sfx_heal();
                for (i = 0; i < 32; i++) {
                    npc_ticks++;
                    render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                 npc_ticks, porky_joined, &cam_x, &cam_y);
                }

                if (!had_coffee) {
                    dialogue_show_pages(dlg_couch_save_first, 1);
                } else {
                    dialogue_show_pages(dlg_couch_save_repeat, 1);
                }

                /* Hop back onto porch deck */
                lead_x = 176;
                lead_y = 84;
                lead_dir = DIR_UP;
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, &cam_x, &cam_y);

                if (!had_coffee) {
                    had_coffee = 1;
                    megaphone_heard = 1;
                    /* Megaphone Hook from the Burrowen Farmers Market! */
                    sfx_megaphone();
                    fx_tremor(14, cam_x, cam_y);
                    dialogue_show_pages(dlg_megaphone, 5);
                }
                keys = joypad();
            } else if (target != INTERACT_NONE) {
                dialogue_show_interaction(target, lead_char, megaphone_heard,
                                          cam_x, cam_y);
                keys = joypad();
            }
        }

        prev_keys = keys;
        npc_ticks++;

        /* 5. Y-Sorted Render & Hardware Update */
        render_scene(lead_x, lead_y, lead_dir, lead_char, lead_frame, moved,
                     npc_ticks, porky_joined, &cam_x, &cam_y);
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
