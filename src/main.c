#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>
#include "tiles.h"
#include "map_burrowen.h"
#include "dialogue.h"
#include "scripts.h"
#include "conv_view.h"
#include "sound.h"
#include "boss_fluffy.h"

#define TRAIL_LEN  20

#define ACTOR_KORNDY     0
#define ACTOR_PORKY      1
#define ACTOR_PILLOWHEAD 2
#define ACTOR_HEDGEHOG   3
#define ACTOR_FLUFFY     4
#define ACTOR_PASTERICK  5
#define ACTOR_TOWNIE1    6
#define ACTOR_TOWNIE2    7
#define ACTOR_TOWNIE3    8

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
static uint8_t cur_rift_state = RIFT_NONE;
static uint8_t cur_boss_done  = 0;
static uint8_t bungalow_cam_y = 0;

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

static void render_scene(int16_t lead_x, int16_t lead_y, uint8_t lead_dir,
                         uint8_t lead_char, uint8_t lead_frame,
                         uint8_t moved, uint8_t npc_ticks, uint8_t porky_joined,
                         uint8_t megaphone_heard, uint8_t fluffy_cleared,
                         uint8_t active_disguise,
                         int16_t *out_cam_x, int16_t *out_cam_y) {
    int16_t cam_x, cam_y;
    uint8_t count = 0, i, oam;
    ActorDraw actors[8];

    if (map_current() == MAP_BUNGALOW) {
        cam_x = 0;
        cam_y = (int16_t)bungalow_cam_y;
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
        actors[count].kind   = ACTOR_HEDGEHOG;
        actors[count].sx     = HEDGEHOG_INT_X - cam_x;
        actors[count].sy     = HEDGEHOG_INT_Y - cam_y;
        actors[count].foot_y = HEDGEHOG_INT_Y + 14;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (npc_ticks & 0x20) ? 1 : 0;
        count++;
    } else if (map_current() == MAP_MARKET) {
        /* Teleported Pillowhead on his couch right inside the market! */
        actors[count].kind   = ACTOR_PILLOWHEAD;
        actors[count].sx     = MARKET_PILLOWHEAD_X - cam_x;
        actors[count].sy     = MARKET_PILLOWHEAD_Y - cam_y;
        actors[count].foot_y = MARKET_PILLOWHEAD_Y + 15;
        actors[count].dir    = DIR_DOWN;
        actors[count].frame  = (npc_ticks & 0x40) ? 1 : 0;
        count++;

        if (cur_rift_state == RIFT_NONE) {
            /* Pasterick behind his PASTE(TM) Demo Booth */
            actors[count].kind   = ACTOR_PASTERICK;
            actors[count].sx     = PASTERICK_X - cam_x;
            actors[count].sy     = PASTERICK_Y - cam_y;
            actors[count].foot_y = PASTERICK_Y + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (npc_ticks & 0x20) ? 1 : 0;
            count++;

            /* 3 PASTE(TM) Show-Don't-Tell Townies */
            actors[count].kind   = ACTOR_TOWNIE1;
            actors[count].sx     = TOWNIE1_X - cam_x;
            actors[count].sy     = TOWNIE1_Y - cam_y;
            actors[count].foot_y = TOWNIE1_Y + 15;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (npc_ticks & 0x20) ? 1 : 0;
            count++;

            actors[count].kind   = ACTOR_TOWNIE2;
            actors[count].sx     = TOWNIE2_X - cam_x;
            actors[count].sy     = TOWNIE2_Y - cam_y;
            actors[count].foot_y = TOWNIE2_Y + 15;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (npc_ticks & 0x40) ? 1 : 0;
            count++;

            actors[count].kind   = ACTOR_TOWNIE3;
            actors[count].sx     = TOWNIE3_X - cam_x;
            actors[count].sy     = TOWNIE3_Y - cam_y;
            actors[count].foot_y = TOWNIE3_Y + 15;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (npc_ticks & 0x20) ? 1 : 0;
            count++;
        }
    } else if (map_current() == MAP_BRIDGE) {
        actors[count].kind   = ACTOR_FLUFFY;
        if (!cur_boss_done) {
            actors[count].sx     = 116 - cam_x;
            actors[count].sy     = 84 - cam_y;
            actors[count].foot_y = 84 + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (npc_ticks & 0x20) ? 1 : 0;
        } else {
            /* Dead upside-down Fluffy left sprawled on the side of the bridge */
            actors[count].sx     = 132 - cam_x;
            actors[count].sy     = 92 - cam_y;
            actors[count].foot_y = 92 + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = 2;
        }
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

        if (megaphone_heard) {
            int16_t fx = fluffy_cleared ? FLUFFY_ASIDE_X : FLUFFY_GUARD_X;
            int16_t fy = fluffy_cleared ? FLUFFY_ASIDE_Y : FLUFFY_GUARD_Y;
            actors[count].kind   = ACTOR_FLUFFY;
            actors[count].sx     = fx - cam_x;
            actors[count].sy     = fy - cam_y;
            actors[count].foot_y = fy + 23;
            actors[count].dir    = DIR_DOWN;
            actors[count].frame  = (npc_ticks & 0x40) ? 1 : 0;
            count++;
        }
    }

    sort_actors_by_foot_y_desc(actors, count);

    vsync();
    move_bkg((uint8_t)cam_x, (uint8_t)cam_y);

    oam = 0;
    for (i = 0; i < count; i++) {
        switch (actors[i].kind) {
            case ACTOR_KORNDY:
                oam = draw_korndy(oam, actors[i].sx, actors[i].sy,
                                  actors[i].dir, actors[i].frame, active_disguise);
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
            case ACTOR_TOWNIE1:
            case ACTOR_TOWNIE2:
            case ACTOR_TOWNIE3:
                oam = draw_16x16_npc(oam,
                    (uint8_t)(SPR_HEDGEHOG_BASE + actors[i].frame * 4),
                    OPAL_HEDGEHOG, actors[i].sx, actors[i].sy);
                break;
            case ACTOR_FLUFFY:
                oam = draw_fluffy(oam, actors[i].sx, actors[i].sy, actors[i].frame);
                break;
            case ACTOR_PASTERICK:
                oam = draw_pasterick(oam, actors[i].sx, actors[i].sy, actors[i].frame);
                break;
        }
    }

    /* Render unequipped Collectible Disguise Props on Burrowen ground (after meeting Fluffy) */
    if (map_current() == MAP_BURROWEN && map_disguises_unlocked()) {
        uint8_t bob = (npc_ticks & 0x20) ? 1 : 0;
        if (active_disguise != DISGUISE_TAXI) {
            oam = draw_ground_prop(oam, SPR1_DISG_TAXI, OPAL_KORNDY_BODY,
                                   PROP_TAXI_X - cam_x, PROP_TAXI_Y - cam_y, bob);
        }
        if (active_disguise != DISGUISE_DUCK) {
            oam = draw_ground_prop(oam, SPR1_DISG_DUCK_F, OPAL_EXTRA,
                                   PROP_DUCK_X - cam_x, PROP_DUCK_Y - cam_y, (uint8_t)(1 - bob));
        }
        if (active_disguise != DISGUISE_PENCIL) {
            oam = draw_ground_prop(oam, SPR1_DISG_PENCIL, OPAL_PORKY_SKIN,
                                   PROP_PENCIL_X - cam_x, PROP_PENCIL_Y - cam_y, bob);
        }
        if (active_disguise != DISGUISE_BANANA) {
            oam = draw_ground_prop(oam, SPR1_DISG_BANANA, OPAL_KORNDY_BODY,
                                   PROP_BANANA_X - cam_x, PROP_BANANA_Y - cam_y, (uint8_t)(1 - bob));
        }
    }

    hide_sprites_from(oam);

    *out_cam_x = cam_x;
    *out_cam_y = cam_y;
}

static void switch_map(uint8_t next_map, int16_t spawn_x, int16_t spawn_y,
                       uint8_t spawn_dir, uint8_t lead_char, uint8_t npc_ticks,
                       uint8_t porky_joined, uint8_t megaphone_heard,
                       uint8_t fluffy_cleared, uint8_t active_disguise,
                       int16_t *lead_x, int16_t *lead_y,
                       uint8_t *lead_dir, int16_t *cam_x, int16_t *cam_y) {
    sfx_door();
    screen_fade_out_black(bg_palettes, 8, spr_palettes, 8);

    /* Load next map & reposition camera/sprites while LCD stays ON and palettes are black */
    HIDE_WIN;
    hide_sprites_from(0);
    map_load(next_map);
    *lead_x = spawn_x;
    *lead_y = spawn_y;
    *lead_dir = spawn_dir;
    init_trail(spawn_x, spawn_y);
    render_scene(*lead_x, *lead_y, *lead_dir, lead_char, 0, 0,
                 npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                 active_disguise, cam_x, cam_y);
    SHOW_BKG;
    SHOW_SPRITES;

    screen_fade_in_black(bg_palettes, 8, spr_palettes, 8);
}

static void run_overworld(uint8_t scene_preset) {
    /* Default Scene 1: Start solo as Korndy inside his loudly decorated bungalow */
    uint8_t start_map = MAP_BUNGALOW;
    int16_t lead_x = 48;
    int16_t lead_y = 64;
    int16_t cam_x = 0, cam_y = 0;
    uint8_t lead_dir = DIR_DOWN;
    uint8_t lead_char = CHAR_KORNDY;
    uint8_t porky_joined = 0;
    uint8_t stubbed_toe = 0;
    uint8_t had_coffee = 0;
    uint8_t megaphone_heard = 0;
    uint8_t fluffy_met = 0;
    uint8_t fluffy_cleared = 0;
    uint8_t active_disguise = DISGUISE_NONE;
    uint8_t schedule_read = 0;
    uint8_t walk_ticks = 0;
    uint8_t npc_ticks = 0;
    uint8_t keys, prev_keys = 0;
    uint8_t i;

    cur_rift_state = RIFT_NONE;
    cur_boss_done  = 0;

#if DEV_BUILD
    if (scene_preset == SCENE_PRESET_S2_BURROWEN) {
        start_map = MAP_BURROWEN;
        lead_x = 176; lead_y = 84; lead_dir = DIR_UP;
        stubbed_toe = 1; had_coffee = 1; megaphone_heard = 1; fluffy_met = 1;
    } else if (scene_preset == SCENE_PRESET_S3_MARKET) {
        start_map = MAP_MARKET;
        lead_x = 120; lead_y = 68; lead_dir = DIR_UP;
        stubbed_toe = 1; had_coffee = 1; megaphone_heard = 1;
        fluffy_met = 1; fluffy_cleared = 1;
        active_disguise = DISGUISE_TAXI;
    } else if (scene_preset == SCENE_PRESET_S5_DEADLIFT) {
        start_map = MAP_MARKET;
        lead_x = 120; lead_y = 44; lead_dir = DIR_UP;
        porky_joined = 1; stubbed_toe = 1; had_coffee = 1; megaphone_heard = 1;
        fluffy_met = 1; fluffy_cleared = 1; schedule_read = 0;
        cur_rift_state = RIFT_BLOCKED;
    } else if (scene_preset == SCENE_PRESET_S6_BRIDGE) {
        start_map = MAP_BRIDGE;
        lead_x = 120; lead_y = 196; lead_dir = DIR_UP;
        porky_joined = 1; stubbed_toe = 1; had_coffee = 1; megaphone_heard = 1;
        fluffy_met = 1; fluffy_cleared = 1; schedule_read = 1;
        cur_rift_state = RIFT_CLEARED;
    }
#else
    (void)scene_preset;
#endif

    DISPLAY_OFF;
    HIDE_WIN;
    hide_sprites_from(0);

    map_set_gate_state(megaphone_heard, fluffy_met, fluffy_cleared, active_disguise);
    map_set_m3_state(cur_rift_state, cur_boss_done);
    map_load(start_map);
    init_trail(lead_x, lead_y);

    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;

    /* Opening Wake-Up Beat (Scene 1 fresh start only) */
    if (scene_preset == SCENE_PRESET_S1_BUNGALOW) {
        for (i = 0; i < 12; i++) {
            npc_ticks++;
            render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                         npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                         active_disguise, &cam_x, &cam_y);
        }
        dialogue_show_pages(dlg_wakeup, 2);
    } else {
        render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                     npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                     active_disguise, &cam_x, &cam_y);
    }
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
                    /* BONK! Nudge Korndy back from the doorframe & POP into popcorn! */
                    lead_y -= 4;
                    lead_dir = DIR_DOWN;
                    render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                 npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                                 DISGUISE_POPPED, &cam_x, &cam_y);
                    /* 0.5s black-and-red heavy-metal rage flash + screen shake */
                    sfx_rage();
                    fx_flash_shake_banked(1, 28, cam_x, cam_y);
                    /* Pan camera down 44px so Popped Korndy stays visible above WY=88 */
                    for (i = 0; i < 22; i++) {
                        bungalow_cam_y = (uint8_t)((i + 1) * 2);
                        npc_ticks++;
                        render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                     npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                                     DISGUISE_POPPED, &cam_x, &cam_y);
                    }
                    dialogue_show_pages(dlg_toestub, 2);
                    /* Hold popped briefly, snap back to normal Korndy, then pan back up */
                    for (i = 0; i < 12; i++) {
                        npc_ticks++;
                        render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                     npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                                     DISGUISE_POPPED, &cam_x, &cam_y);
                    }
                    for (i = 0; i < 12; i++) {
                        npc_ticks++;
                        render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                     npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                                     active_disguise, &cam_x, &cam_y);
                    }
                    bungalow_cam_y = 0;
                    stubbed_toe = 1;
                }
                switch_map(MAP_BURROWEN, 52, 72, DIR_DOWN, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
        } else if (map_current() == MAP_BURROWEN) {
            /* Re-enter Korndy's Bungalow by walking up into the front door */
            if ((keys & J_UP) && lead_y <= 68 && lead_x >= 46 && lead_x <= 60) {
                switch_map(MAP_BUNGALOW, 72, 92, DIR_UP, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }

            /* North Farmers Market Gate Transition */
            if (lead_y < 10 && lead_x >= 104 && lead_x <= 144) {
                if (!megaphone_heard) {
                    sfx_bump();
                    dialogue_show_interaction(INTERACT_NORTH_EXIT, lead_char,
                                              megaphone_heard, active_disguise, cam_x, cam_y);
                    lead_y = 18;
                    keys = joypad();
                } else if (fluffy_cleared) {
                    /* Smooth fade-to-black into Scene 3: Burrowen Farmers Market! */
                    switch_map(MAP_MARKET, 120, 212, DIR_UP, lead_char, npc_ticks,
                               porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                               &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                    prev_keys = joypad();
                    continue;
                }
            }
        } else if (map_current() == MAP_MARKET) {
            /* South Market Exit -> Return cleanly to Burrowen (locked until Pillowhead schedule/tip!) */
            if ((keys & J_DOWN) && lead_y >= 228 && lead_x >= 104 && lead_x <= 144) {
                if (cur_rift_state >= RIFT_BLOCKED && !schedule_read) {
                    sfx_bump();
                    dialogue_show_pages(dlg_check_pillowhead, 1);
                    lead_y = 220;
                    prev_keys = joypad();
                    continue;
                }
                switch_map(MAP_BURROWEN, 120, 18, DIR_DOWN, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
            /* North Market Exit -> Burrowen Bridge (locked until Deadlift cleared AND Pillowhead schedule/tip!) */
            if ((keys & J_UP) && lead_y < 10 && lead_x >= 104 && lead_x <= 144 &&
                cur_rift_state == RIFT_CLEARED) {
                if (!schedule_read) {
                    sfx_bump();
                    dialogue_show_pages(dlg_check_pillowhead, 1);
                    lead_y = 18;
                    prev_keys = joypad();
                    continue;
                }
                switch_map(MAP_BRIDGE, 120, 212, DIR_UP, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
        } else if (map_current() == MAP_BRIDGE) {
            /* South Bridge Exit -> Return cleanly to Market */
            if ((keys & J_DOWN) && lead_y >= 228 && lead_x >= 104 && lead_x <= 144) {
                switch_map(MAP_MARKET, 120, 18, DIR_DOWN, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
            /* Scene 6: Trigger Fluffy's Bridge Charge Mini-Boss! */
            if (!cur_boss_done && lead_y <= 164) {
                uint8_t won;
                conv_view_run(lead_char, CONV_NPC_FLUFFY, active_disguise, CONV_NO_RUMBLE,
                              dlg_fluffy_bridge_intro, 5, cam_x, cam_y);
                won = boss_fluffy_run();
                if (won) {
                    cur_boss_done = 1;
                    map_set_m3_state(cur_rift_state, cur_boss_done);
                    conv_view_run(lead_char, CONV_NPC_FLUFFY, active_disguise, CONV_NO_RUMBLE,
                                  dlg_fluffy_victory, 5, cam_x, cam_y);
                    /* Return directly to playable Burrowen Bridge facing upside-down KO'd Fluffy! */
                    map_load(MAP_BRIDGE);
                    lead_x = 116; lead_y = 116; lead_dir = DIR_UP;
                    init_trail(lead_x, lead_y);
                    render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                 npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                                 active_disguise, &cam_x, &cam_y);
                    SHOW_BKG; SHOW_SPRITES;
                    screen_fade_in_black(bg_palettes, 8, spr_palettes, 8);
                } else {
                    dialogue_show_pages(dlg_fluffy_boss_ko, 3);
                    switch_map(MAP_MARKET, 56, 172, DIR_DOWN, lead_char, npc_ticks,
                               porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                               &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                    sfx_heal();
                }
                prev_keys = joypad();
                continue;
            }
            /* North Bramblos Archway -> Replay Act 1 Complete screen anytime */
            if (cur_boss_done && (keys & J_UP) && lead_y <= 12) {
                act1_complete_screen_run();
                map_load(MAP_BRIDGE);
                lead_x = 120; lead_y = 32; lead_dir = DIR_DOWN;
                init_trail(lead_x, lead_y);
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
                SHOW_BKG; SHOW_SPRITES;
                screen_fade_in_black(bg_palettes, 8, spr_palettes, 8);
                prev_keys = joypad();
                continue;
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
                fx_flash_shake_banked(0, 30, cam_x, cam_y);
                dialogue_show_pages(dlg_microwave_post, 1);
                keys = joypad();
            } else if (target == INTERACT_FLUFFY && map_current() == MAP_BRIDGE) {
                dialogue_show_pages(dlg_fluffy_ko, 1);
                keys = joypad();
            } else if (target == INTERACT_FLUFFY) {
                /* Scene 2 Part 2: Fluffy's Gate Zoomed-In Perspective View */
                fluffy_met = 1;
                if (fluffy_cleared) {
                    conv_view_run(lead_char, CONV_NPC_FLUFFY, active_disguise, CONV_NO_RUMBLE,
                                  dlg_fluffy_cleared, 1, cam_x, cam_y);
                } else if (active_disguise == DISGUISE_NONE) {
                    conv_view_run(lead_char, CONV_NPC_FLUFFY, active_disguise, CONV_NO_RUMBLE,
                                  dlg_fluffy_no_disguise, 2, cam_x, cam_y);
                } else if (active_disguise == DISGUISE_BANANA) {
                    /* Decoy Gag: Banana is still produce! */
                    conv_view_run(lead_char, CONV_NPC_FLUFFY, active_disguise, CONV_NO_RUMBLE,
                                  dlg_fluffy_banana, 2, cam_x, cam_y);
                } else {
                    const DialoguePage *fp = dlg_fluffy_taxi;
                    if (active_disguise == DISGUISE_DUCK)        fp = dlg_fluffy_duck;
                    else if (active_disguise == DISGUISE_PENCIL) fp = dlg_fluffy_pencil;

                    conv_view_run(lead_char, CONV_NPC_FLUFFY, active_disguise, CONV_NO_RUMBLE,
                                  fp, 2, cam_x, cam_y);
                    /* Fluffy approves the terrible disguise and steps aside! */
                    fluffy_cleared = 1;
                    sfx_heal();
                }
                map_set_gate_state(megaphone_heard, fluffy_met, fluffy_cleared, active_disguise);
                keys = joypad();
            } else if (target >= INTERACT_DISG_TAXI && target <= INTERACT_DISG_BANANA) {
                /* Equip / Swap Terrible Yellow Disguise Prop */
                const DialoguePage *ep = dlg_equip_taxi;
                if (target == INTERACT_DISG_TAXI) {
                    active_disguise = DISGUISE_TAXI;
                    ep = dlg_equip_taxi;
                } else if (target == INTERACT_DISG_DUCK) {
                    active_disguise = DISGUISE_DUCK;
                    ep = dlg_equip_duck;
                } else if (target == INTERACT_DISG_PENCIL) {
                    active_disguise = DISGUISE_PENCIL;
                    ep = dlg_equip_pencil;
                } else {
                    active_disguise = DISGUISE_BANANA;
                    ep = dlg_equip_banana;
                }
                map_set_gate_state(megaphone_heard, fluffy_met, fluffy_cleared, active_disguise);
                sfx_equip();
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
                dialogue_show_pages(ep, 1);
                keys = joypad();
            } else if (target == INTERACT_PASTERICK) {
                /* Scene 3 -> Scene 4: Pasterick's PASTE(TM) Demo Booth -> Overworld Baseline(TM) Rift & Mr. Porky Emerges! */
                conv_view_run(lead_char, CONV_NPC_PASTERICK, active_disguise, 5,
                              dlg_pasterick_booth, 6, cam_x, cam_y);

                /* Tear open the Baseline(TM) Rift in the OVERWORLD Market Plaza! */
                cur_rift_state = RIFT_OPEN;
                active_disguise = DISGUISE_NONE;
                map_set_gate_state(megaphone_heard, fluffy_met, fluffy_cleared, active_disguise);
                map_set_m3_state(cur_rift_state, cur_boss_done);
                map_load(MAP_MARKET);
                lead_x = 120;
                lead_y = 86;
                lead_dir = DIR_UP;
                render_scene(lead_x, lead_y, DIR_UP, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
                scene4_rift_fx_banked(cam_x, cam_y);
                dialogue_show_pages(dlg_rift_tear, 2);

                /* Animate huge silent pig climbing out of the rift hole beside an unfazed hedgehog! */
                scene4_porky_emerge_banked(cam_x, cam_y, lead_x, lead_y);

                /* Korndy spots the hedgehogs on the crumbling edge (tiny involuntary POP! spark) */
                sfx_pop();
                fx_flash_shake_banked(0, 12, cam_x, cam_y);
                dialogue_show_pages(&dlg_hedgehog_rescue[0], 2);

                /* Now animate Mr. Porky scooping & carrying the hedgehog safely away from the rift! */
                scene4_hedgehog_rescue_banked(cam_x, cam_y, lead_x, lead_y);
                dialogue_show_pages(&dlg_hedgehog_rescue[2], 2);

                /* First Meeting & Korndy christens him "MR. PORKY" on the spot! */
                porky_joined = 1;
                init_trail(lead_x, lead_y);
                conv_view_run(CHAR_KORNDY, CONV_NPC_PORKY, DISGUISE_NONE, CONV_NO_RUMBLE,
                              dlg_porky_joins, 5, cam_x, cam_y);
                sfx_heal();
                dialogue_show_pages(dlg_porky_banner, 1);

                /* Scene 5: Visible camera pan -> Pink Pillow TV heist -> North Exit booth shove! */
                dialogue_show_pages(&dlg_cleanup_chaos[0], 1);
                scene5_pan_to_tv_banked(cam_x, cam_y, lead_x, lead_y);
                dialogue_show_pages(&dlg_cleanup_chaos[1], 2);
                scene5_haul_tv_and_block_exit_banked(lead_x, lead_y);
                dialogue_show_pages(&dlg_cleanup_chaos[3], 1);
                scene5_pan_back_banked(cam_x, cam_y, lead_x, lead_y);
                cur_rift_state = RIFT_BLOCKED;
                map_set_m3_state(cur_rift_state, cur_boss_done);
                map_load(MAP_MARKET);
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
                keys = joypad();
            } else if (target == INTERACT_WRECK_BOOTH) {
                /* Scene 5: Organic Deadlift Tutorial on Overturned PASTE(TM) Demo Booth */
                if (cur_rift_state == RIFT_BLOCKED) {
                    if (lead_char == CHAR_KORNDY) {
                        sfx_bump();
                        dialogue_show_pages(dlg_booth_too_heavy, 2);
                    } else {
                        dialogue_show_pages(dlg_booth_deadlift, 2);
                        deadlift_anim_banked(cam_x, cam_y,
                                             (uint8_t)(lead_x - cam_x),
                                             (uint8_t)(lead_y - cam_y));
                        cur_rift_state = RIFT_CLEARED;
                        map_set_m3_state(cur_rift_state, cur_boss_done);
                        map_load(MAP_MARKET);
                        render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                     npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                                     active_disguise, &cam_x, &cam_y);
                    }
                } else {
                    dialogue_show_pages(dlg_booth_cleared, 1);
                }
                keys = joypad();
            } else if (target == INTERACT_PILLOWHEAD && (lead_char == CHAR_KORNDY || (map_current() == MAP_MARKET && cur_rift_state >= RIFT_BLOCKED && !schedule_read))) {
                uint8_t in_market = (map_current() == MAP_MARKET);
                if (in_market && cur_rift_state >= RIFT_BLOCKED && !schedule_read) {
                    /* Scene 5: Cleanly paced one beat at a time (no couch-snuggle mixed in) */
                    /* Beat 1: TV Confiscation ONLY */
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD, active_disguise, CONV_NO_RUMBLE,
                                  dlg_pillowhead_tv_gone, 3, cam_x, cam_y);
                    /* Beat 2: PASTE(TM) Regional Rollout & Supply Schedule ONLY */
                    sfx_equip();
                    dialogue_show_pages(dlg_rollout_schedule, 4);
                    /* Beat 3: Pillowhead teaches SELECT to swap leads ONLY */
                    dialogue_show_pages(dlg_pillowhead_select_tip, 2);
                    schedule_read = 1;
                    prev_keys = joypad();
                    continue;
                } else if (in_market && cur_rift_state == RIFT_BLOCKED) {
                    /* Repeat SELECT swap reminder while booth is still blocking */
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD, active_disguise, CONV_NO_RUMBLE,
                                  dlg_pillowhead_select_tip, 2, cam_x, cam_y);
                } else if (in_market) {
                    /* Instant Pillowhead Couch-Teleport Gag in Farmers Market! */
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD, active_disguise, CONV_NO_RUMBLE,
                                  dlg_market_pillowhead, 2, cam_x, cam_y);
                } else if (!had_coffee) {
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD, active_disguise, CONV_NO_RUMBLE,
                                  dlg_pillowhead_first, 2, cam_x, cam_y);
                } else {
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD, active_disguise, CONV_NO_RUMBLE,
                                  dlg_pillowhead_repeat, 1, cam_x, cam_y);
                }

                /* Hop onto couch cushion beside Pillowhead for cozy snuggle */
                lead_x = in_market ? 60 : 180;
                lead_y = in_market ? 158 : 70;
                lead_dir = DIR_DOWN;
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
                sfx_heal();
                for (i = 0; i < 32; i++) {
                    npc_ticks++;
                    render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                 npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                                 active_disguise, &cam_x, &cam_y);
                }

                if (!had_coffee && !in_market) {
                    dialogue_show_pages(dlg_couch_save_first, 1);
                } else {
                    dialogue_show_pages(dlg_couch_save_repeat, 1);
                }

                /* Hop back onto porch deck */
                lead_x = in_market ? 56 : 176;
                lead_y = in_market ? 172 : 84;
                lead_dir = DIR_UP;
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);

                if (!had_coffee && !in_market) {
                    had_coffee = 1;
                    megaphone_heard = 1;
                    map_set_gate_state(megaphone_heard, fluffy_met, fluffy_cleared, active_disguise);
                    /* Megaphone Hook from the Burrowen Farmers Market! */
                    sfx_megaphone();
                    fx_tremor_banked(14, cam_x, cam_y);
                    dialogue_show_pages(dlg_megaphone, 5);
                }
                keys = joypad();
            } else if (target != INTERACT_NONE) {
                dialogue_show_interaction(target, lead_char, megaphone_heard,
                                          active_disguise, cam_x, cam_y);
                keys = joypad();
            }
        }

        prev_keys = keys;
        npc_ticks++;

        /* 5. Y-Sorted Render & Hardware Update */
        render_scene(lead_x, lead_y, lead_dir, lead_char, lead_frame, moved,
                     npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                     active_disguise, &cam_x, &cam_y);
    }
}

void main(void) {
    uint8_t scene_preset;

    DISPLAY_OFF;
    sound_init();
    tiles_load_all_vram();
    SPRITES_8x8;

    scene_preset = title_screen_run_banked();
    run_overworld(scene_preset);
}
