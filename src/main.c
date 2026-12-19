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
#include "scene_render.h"
#include "popping.h"
#include "depot.h"

#define TRAIL_LEN  20

typedef struct {
    int16_t x;
    int16_t y;
    uint8_t dir;
    uint8_t frame;
} TrailNode;

static TrailNode trail[TRAIL_LEN];
static uint8_t trail_head = 0;
static uint8_t cur_rift_state = RIFT_NONE;
static uint8_t cur_boss_done  = 0;
static uint8_t bungalow_cam_y = 0;
static uint8_t couch_snuggle     = 0;
static uint8_t carrying_booth    = 0;
static uint8_t booth_lifted_once = 0;
static int16_t booth_x           = 160;
static int16_t booth_y           = 44;
static PopState pop_state;
static SceneRenderState g_rs;

static uint8_t can_move_to(int16_t nx, int16_t ny) {
    /* 10x8 foot hitbox inside logical 16x16 character base */
    if (map_is_solid_px(nx + 3,  ny + 7))  return 0;
    if (map_is_solid_px(nx + 12, ny + 7))  return 0;
    if (map_is_solid_px(nx + 3,  ny + 14)) return 0;
    if (map_is_solid_px(nx + 12, ny + 14)) return 0;
    return 1;
}

static void get_follower_pos(int16_t *fx, int16_t *fy, uint8_t *fdir) {
    uint8_t fol_idx = (uint8_t)(trail_head + 1);
    if (fol_idx >= TRAIL_LEN) fol_idx = 0;
    *fx   = pop_state.solo_porky ? pop_state.korndy_wait_x   : trail[fol_idx].x;
    *fy   = pop_state.solo_porky ? pop_state.korndy_wait_y   : trail[fol_idx].y;
    *fdir = pop_state.solo_porky ? pop_state.korndy_wait_dir : trail[fol_idx].dir;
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

static void init_trail_from(int16_t lx, int16_t ly, int16_t fx, int16_t fy, uint8_t dir) {
    uint8_t i;
    for (i = 0; i < TRAIL_LEN; i++) {
        trail[i].x = fx + (int16_t)(((lx - fx) * (int16_t)i) / (TRAIL_LEN - 1));
        trail[i].y = fy + (int16_t)(((ly - fy) * (int16_t)i) / (TRAIL_LEN - 1));
        trail[i].dir = dir;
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

static void render_scene(int16_t lead_x, int16_t lead_y, uint8_t lead_dir,
                         uint8_t lead_char, uint8_t lead_frame,
                         uint8_t moved, uint8_t npc_ticks, uint8_t porky_joined,
                         uint8_t megaphone_heard, uint8_t fluffy_cleared,
                         uint8_t active_disguise,
                         int16_t *out_cam_x, int16_t *out_cam_y) {
    uint8_t fol_idx = (uint8_t)(trail_head + 1);
    if (fol_idx >= TRAIL_LEN) fol_idx = 0;

    g_rs.map_id             = map_current();
    g_rs.disguises_unlocked = map_disguises_unlocked();
    g_rs.lead_x             = lead_x;
    g_rs.lead_y             = lead_y;
    g_rs.lead_dir           = lead_dir;
    g_rs.lead_char          = lead_char;
    g_rs.lead_frame         = lead_frame;
    g_rs.moved              = pop_state.solo_porky ? 0 : moved;
    if (pop_state.solo_porky) {
        g_rs.fol_x          = pop_state.korndy_wait_x;
        g_rs.fol_y          = pop_state.korndy_wait_y;
        g_rs.fol_dir        = pop_state.korndy_wait_dir;
        g_rs.fol_frame      = 0;
    } else {
        g_rs.fol_x          = trail[fol_idx].x;
        g_rs.fol_y          = trail[fol_idx].y;
        g_rs.fol_dir        = trail[fol_idx].dir;
        g_rs.fol_frame      = trail[fol_idx].frame;
    }
    g_rs.npc_ticks          = npc_ticks;
    g_rs.porky_joined       = porky_joined;
    g_rs.megaphone_heard    = megaphone_heard;
    g_rs.fluffy_cleared     = fluffy_cleared;
    g_rs.active_disguise    = active_disguise;
    g_rs.cur_rift_state     = cur_rift_state;
    g_rs.cur_boss_done      = cur_boss_done;
    g_rs.bungalow_cam_y     = bungalow_cam_y;
    g_rs.couch_snuggle      = couch_snuggle;
    g_rs.carrying_booth     = carrying_booth;
    g_rs.booth_x            = booth_x;
    g_rs.booth_y            = booth_y;
    g_rs.ravine_hh_x        = pop_state.hh_x;
    g_rs.ravine_hh_y        = pop_state.hh_y;
    g_rs.ravine_hh_z        = pop_state.hh_z;
    g_rs.lead_z             = 0;
    g_rs.shake_x            = 0;
    g_rs.shake_y            = 0;
    g_rs.pop_cooldown       = pop_state.cooldown;
    g_rs.pop_pfft_timer     = pop_state.pfft_timer;
    g_rs.pop_ready_sparkle  = pop_state.ready_sparkle;
    g_rs.korndy_hot_red     = 0;
    g_rs.pop_fx_tile        = 0;
    g_rs.pop_fx2_tile       = 0;

    render_scene_banked(&g_rs);

    *out_cam_x = g_rs.out_cam_x;
    *out_cam_y = g_rs.out_cam_y;
}

static void switch_map(uint8_t next_map, int16_t spawn_x, int16_t spawn_y,
                       uint8_t spawn_dir, uint8_t lead_char, uint8_t npc_ticks,
                       uint8_t porky_joined, uint8_t megaphone_heard,
                       uint8_t fluffy_cleared, uint8_t active_disguise,
                       int16_t *lead_x, int16_t *lead_y,
                       uint8_t *lead_dir, int16_t *cam_x, int16_t *cam_y) {
    sfx_door();
    screen_fade_out_black(tiles_bg_palettes_for_map(map_current()), 8, spr_palettes, 8);

    /* Load next map & reposition camera/sprites while LCD stays ON and palettes are black */
    if (carrying_booth) {
        carrying_booth = 0;
        booth_x = 160;
        booth_y = 44;
    }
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

    screen_fade_in_black(tiles_bg_palettes_for_map(next_map), 8, spr_palettes, 8);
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
    uint8_t camp_met_duo = 0;
    uint8_t walk_ticks = 0;
    uint8_t npc_ticks = 0;
    uint8_t keys, prev_keys = 0;
    uint8_t i;

    cur_rift_state = RIFT_NONE;
    cur_boss_done  = 0;
    pop_init_b8(&pop_state);
    depot_init_b9();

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
    } else if (scene_preset == SCENE_PRESET_M4_BRAMBLOS) {
        start_map = MAP_BRAMBLOS_CAMP;
        lead_x = 120; lead_y = 212; lead_dir = DIR_UP;
        porky_joined = 1; stubbed_toe = 1; had_coffee = 1; megaphone_heard = 1;
        fluffy_met = 1; fluffy_cleared = 1; schedule_read = 1;
        cur_rift_state = RIFT_CLEARED;
        cur_boss_done = 1;
    } else if (scene_preset == SCENE_PRESET_M4_RAVINE) {
        start_map = MAP_BRAMBLOS_RAVINE;
        lead_x = 120; lead_y = 188; lead_dir = DIR_UP;
        porky_joined = 1; stubbed_toe = 1; had_coffee = 1; megaphone_heard = 1;
        fluffy_met = 1; fluffy_cleared = 1; schedule_read = 1;
        cur_rift_state = RIFT_CLEARED;
        cur_boss_done = 1;
        camp_met_duo = 1;
    } else if (scene_preset == SCENE_PRESET_M5_DEPOT) {
        start_map = MAP_BRAMBLOS_YARD;
        lead_x = 120; lead_y = 212; lead_dir = DIR_UP;
        porky_joined = 1; stubbed_toe = 1; had_coffee = 1; megaphone_heard = 1;
        fluffy_met = 1; fluffy_cleared = 1; schedule_read = 1;
        cur_rift_state = RIFT_CLEARED;
        cur_boss_done = 1;
        camp_met_duo = 1;
        pop_state.unlocked = 1;
        pop_state.cutscene_done = 1;
    }
#else
    (void)scene_preset;
#endif

    DISPLAY_OFF;
    HIDE_WIN;
    hide_sprites_from(0);

    map_set_gate_state(megaphone_heard, fluffy_met, fluffy_cleared, active_disguise);
    map_set_m3_state(cur_rift_state, cur_boss_done);
    map_set_ravine_state(0, pop_state.hh_x, pop_state.hh_y);
    map_load(start_map);
    set_bkg_palette(0, 8, tiles_bg_palettes_for_map(start_map));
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

        /* 1. Duo Swap on SELECT (gated behind porky_joined; disabled while carrying booth/prop or solo across ravine) */
        if ((keys & J_SELECT) && !(prev_keys & J_SELECT)) {
            if (carrying_booth || pop_state.solo_porky ||
                depot_state.crate_state == PROP_CARRIED ||
                depot_state.drum_state == PROP_CARRIED) {
                sfx_bump();
            } else if (porky_joined) {
                lead_char = (lead_char == CHAR_KORNDY) ? CHAR_PORKY : CHAR_KORNDY;
                sfx_swap(lead_char == CHAR_PORKY);
            } else {
                sfx_bump();
            }
        }

        /* 1b. On-Demand Popping on B button (reusable core mechanic!) */
        if ((keys & J_B) && !(prev_keys & J_B) && !carrying_booth && porky_joined && pop_state.unlocked) {
            int16_t fx, fy;
            uint8_t fdir, pop_res;
            get_follower_pos(&fx, &fy, &fdir);

            if (map_current() >= MAP_BRAMBLOS_YARD) {
                uint8_t wf = (walk_ticks >> 3) & 1;
                if (depot_handle_b_pop_b9(map_current(), &lead_char,
                                          &lead_x, &lead_y, lead_dir,
                                          &fx, &fy, &fdir, active_disguise,
                                          &npc_ticks, &wf, &pop_state)) {
                    if (!pop_state.solo_porky) {
                        init_trail_from(lead_x, lead_y, fx, fy, lead_dir);
                    }
                    prev_keys = joypad();
                    continue;
                }
            }

            pop_res = pop_trigger_b_b8(&pop_state, &g_rs,
                                       &lead_x, &lead_y, &lead_dir, &lead_char,
                                       &fx, &fy, &fdir);
            if (pop_res == 2 && !pop_state.solo_porky) {
                init_trail_from(lead_x, lead_y, fx, fy, lead_dir);
            } else if (pop_res == 1 && map_current() == MAP_BRAMBLOS_RAVINE &&
                       !map_is_ravine_bridge_dropped() &&
                       pop_state.hh_x >= 140 && pop_state.hh_x <= 172 &&
                       pop_state.hh_y >= 52 && pop_state.hh_y <= 88) {
                /* Launched hedgehog landed right on the far wooden switch! */
                pop_run_bridge_drop_and_rejoin_b8(&pop_state, &g_rs,
                                                  &lead_x, &lead_y, &lead_dir, &lead_char,
                                                  &fx, &fy, &fdir);
            }
            cam_x = g_rs.out_cam_x;
            cam_y = g_rs.out_cam_y;
            prev_keys = joypad();
            continue;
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
                    dialogue_show_pages(dlg_toestub_snap, 1);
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
            /* North Bramblos Archway -> Enter Bramblos Base Camp (Milestone 4 Scene 1) */
            if (cur_boss_done && (keys & J_UP) && lead_y <= 12) {
                switch_map(MAP_BRAMBLOS_CAMP, 120, 220, DIR_UP, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
        } else if (map_current() == MAP_BRAMBLOS_CAMP) {
            /* South Camp Exit -> Return cleanly to Burrowen Bridge */
            if ((keys & J_DOWN) && lead_y >= 228 && lead_x >= 104 && lead_x <= 144) {
                switch_map(MAP_BRIDGE, 120, 18, DIR_DOWN, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
            /* North Trail Exit -> North Trail Ravine (Milestone 4 Scene 2!) */
            if ((keys & J_UP) && lead_y < 10 && lead_x >= 104 && lead_x <= 144) {
                switch_map(MAP_BRAMBLOS_RAVINE, 120, 220, DIR_UP, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
        } else if (map_current() == MAP_BRAMBLOS_RAVINE) {
            /* South Ravine Exit -> Return cleanly to Bramblos Base Camp (when duo is together) */
            if (!pop_state.solo_porky && (keys & J_DOWN) && lead_y >= 228 &&
                lead_x >= 104 && lead_x <= 144) {
                switch_map(MAP_BRAMBLOS_CAMP, 120, 18, DIR_DOWN, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
            /* Scene 2: Organic Popping Unlock Cutscene when approaching the ravine edge! */
            if (!pop_state.cutscene_done && lead_y <= 148) {
                int16_t fx = lead_x, fy = lead_y + 16;
                uint8_t fdir = DIR_UP;
                pop_run_ravine_cutscene_b8(&pop_state, &g_rs,
                                           &lead_x, &lead_y, &lead_dir, &lead_char,
                                           &fx, &fy, &fdir);
                cam_x = g_rs.out_cam_x;
                cam_y = g_rs.out_cam_y;
                prev_keys = joypad();
                continue;
            }
            /* Far-ledge chunky 16x16 bridge-release floor switch (x=19..20, y=8..9 -> px=152..167, py=64..79) */
            if (!map_is_ravine_bridge_dropped() &&
                lead_x + 12 >= 152 && lead_x + 3 < 168 &&
                lead_y + 14 >= 64 && lead_y + 7 < 82) {
                int16_t fx = pop_state.korndy_wait_x;
                int16_t fy = pop_state.korndy_wait_y;
                uint8_t fdir = pop_state.korndy_wait_dir;
                pop_run_bridge_drop_and_rejoin_b8(&pop_state, &g_rs,
                                                  &lead_x, &lead_y, &lead_dir, &lead_char,
                                                  &fx, &fy, &fdir);
                init_trail_from(lead_x, lead_y, fx, fy, lead_dir);
                cam_x = g_rs.out_cam_x;
                cam_y = g_rs.out_cam_y;
                prev_keys = joypad();
                continue;
            }
            /* Post-bridge solo rejoin if Mr. Porky walks back up to waiting Korndy */
            if (pop_state.solo_porky && map_is_ravine_bridge_dropped()) {
                int16_t rdx = lead_x - pop_state.korndy_wait_x;
                int16_t rdy = lead_y - pop_state.korndy_wait_y;
                if (rdx < 0) rdx = -rdx;
                if (rdy < 0) rdy = -rdy;
                if (rdx <= 20 && rdy <= 20) {
                    pop_state.solo_porky = 0;
                    init_trail_from(lead_x, lead_y,
                                    pop_state.korndy_wait_x, pop_state.korndy_wait_y, lead_dir);
                    sfx_heal();
                }
            }
            /* North Ravine Exit -> Scene 3: Ravine Puzzle Yard (Milestone 5!) */
            if (!pop_state.solo_porky && (keys & J_UP) && lead_y <= 10 &&
                lead_x >= 104 && lead_x <= 144) {
                switch_map(MAP_BRAMBLOS_YARD, 120, 220, DIR_UP, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
        } else if (map_current() == MAP_BRAMBLOS_YARD) {
            /* South Yard Exit -> Return to North Trail Ravine */
            if (!pop_state.solo_porky && (keys & J_DOWN) && lead_y >= 228 &&
                lead_x >= 104 && lead_x <= 144) {
                switch_map(MAP_BRAMBLOS_RAVINE, 120, 18, DIR_DOWN, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
            /* North Yard Exit -> Scene 4: Bramblos Bulk Depot (once Main Depot Log Bridge dropped!) */
            if (!pop_state.solo_porky && depot_state.main_bridge_dropped &&
                (keys & J_UP) && lead_y <= 10 && lead_x >= 104 && lead_x <= 144) {
                switch_map(MAP_BRAMBLOS_DEPOT, 120, 220, DIR_UP, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
                prev_keys = joypad();
                continue;
            }
        } else if (map_current() == MAP_BRAMBLOS_DEPOT) {
            /* South Depot Exit -> Return to Ravine Puzzle Yard */
            if ((keys & J_DOWN) && lead_y >= 228 && lead_x >= 104 && lead_x <= 144) {
                switch_map(MAP_BRAMBLOS_YARD, 120, 18, DIR_DOWN, lead_char, npc_ticks,
                           porky_joined, megaphone_heard, fluffy_cleared, active_disguise,
                           &lead_x, &lead_y, &lead_dir, &cam_x, &cam_y);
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

            if (map_current() >= MAP_BRAMBLOS_YARD) {
                int16_t fx, fy;
                uint8_t fdir, wf = lead_frame;
                get_follower_pos(&fx, &fy, &fdir);
                if (depot_handle_a_b9(map_current(), &lead_char,
                                      &lead_x, &lead_y, lead_dir,
                                      &fx, &fy, &fdir, active_disguise,
                                      &npc_ticks, &wf, &pop_state)) {
                    prev_keys = joypad();
                    continue;
                }
            }

            if (carrying_booth) {
                int16_t end_x = lead_x - 4;
                int16_t end_y = lead_y;
                uint8_t hit_couch = 0;
                if (lead_dir == DIR_UP)         end_y -= 36;
                else if (lead_dir == DIR_DOWN)  end_y += 36;
                else if (lead_dir == DIR_LEFT)  end_x -= 36;
                else                            end_x += 36;
                if (end_x < 24)  end_x = 24;
                if (end_x > 208) end_x = 208;
                if (end_y < 48)  end_y = 48; /* Keep north bridge exit clear */
                if (end_y > 208) end_y = 208;
                /* Protect Pillowhead's couch area (x<=96, y=136..192) */
                if (end_x <= 96 && end_y >= 136 && end_y <= 192) {
                    hit_couch = 1;
                    end_x = 108;
                    end_y = 160;
                }
                carrying_booth = 2;
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
                deadlift_toss_banked(cam_x, cam_y, lead_x - 4, lead_y - 14, end_x, end_y);
                booth_x = end_x;
                booth_y = end_y;
                carrying_booth = 0;
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
                if (hit_couch) {
                    dialogue_show_pages(dlg_booth_couch, 1);
                }
                prev_keys = joypad();
                continue;
            }

            if (lead_dir == DIR_UP)         { near_y -= 6;  far_y -= 12; }
            else if (lead_dir == DIR_DOWN)  { near_y += 6;  far_y += 12; }
            else if (lead_dir == DIR_LEFT)  { near_x -= 6;  far_x -= 12; }
            else                            { near_x += 6;  far_x += 12; }

            target = map_check_interact(near_x, near_y);
            if (target == INTERACT_NONE) {
                target = map_check_interact(far_x, far_y);
            }
            if (target == INTERACT_NONE && map_current() == MAP_MARKET &&
                cur_rift_state == RIFT_CLEARED &&
                ((near_x >= booth_x - 4 && near_x <= booth_x + 28 &&
                  near_y >= booth_y - 4 && near_y <= booth_y + 14) ||
                 (far_x >= booth_x - 4 && far_x <= booth_x + 28 &&
                  far_y >= booth_y - 4 && far_y <= booth_y + 14))) {
                target = INTERACT_WRECK_BOOTH;
            }

            if (target == INTERACT_MICROWAVE) {
                /* Scorched Microwave 2004 Sepia Flashback POP! Gag */
                dialogue_show_pages(dlg_microwave_pre, 2);
                fx_microwave_flashback_banked(cam_x, cam_y, lead_x, lead_y);
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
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
                                  fp, 1, cam_x, cam_y);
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

                /* Korndy spots the hedgehog on the crumbling edge (tiny involuntary POP! spark) */
                sfx_pop();
                fx_flash_shake_banked(0, 12, cam_x, cam_y);
                dialogue_show_pages(&dlg_hedgehog_rescue[0], 1);

                /* Now animate Mr. Porky scooping & carrying the hedgehog safely away from the rift! */
                scene4_hedgehog_rescue_banked(cam_x, cam_y, lead_x, lead_y);
                dialogue_show_pages(&dlg_hedgehog_rescue[1], 1);

                /* First Meeting & Korndy christens him "MR. PORKY" on the spot! */
                porky_joined = 1;
                init_trail(lead_x, lead_y);
                conv_view_run(CHAR_KORNDY, CONV_NPC_PORKY, DISGUISE_NONE, CONV_NO_RUMBLE,
                              dlg_porky_joins, 5, cam_x, cam_y);
                render_scene(lead_x, lead_y, DIR_UP, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
                sfx_heal();
                dialogue_show_pages(dlg_porky_banner, 1);

                /* Scene 5: Pasterick PR spin -> TV heist camera pan -> North Exit booth shove! */
                dialogue_show_pages(&dlg_cleanup_chaos[0], 5);
                scene5_pan_to_tv_banked(cam_x, cam_y, lead_x, lead_y);
                dialogue_show_pages(&dlg_cleanup_chaos[5], 2);
                scene5_haul_tv_and_block_exit_banked(lead_x, lead_y);
                dialogue_show_pages(&dlg_cleanup_chaos[7], 1);
                scene5_pan_back_banked(cam_x, cam_y, lead_x, lead_y);
                cur_rift_state = RIFT_BLOCKED;
                map_set_m3_state(cur_rift_state, cur_boss_done);
                map_load(MAP_MARKET);
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);
                keys = joypad();
            } else if (target == INTERACT_WRECK_BOOTH) {
                /* Scene 5: Freeform Link's Awakening Deadlift (Carry & Toss!) */
                if (lead_char == CHAR_KORNDY) {
                    sfx_bump();
                    dialogue_show_pages(dlg_booth_too_heavy, 2);
                } else {
                    carrying_booth = 2;
                    if (cur_rift_state == RIFT_BLOCKED) {
                        cur_rift_state = RIFT_CLEARED;
                        map_set_m3_state(cur_rift_state, cur_boss_done);
                        map_load(MAP_MARKET);
                    }
                    render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                 npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                                 active_disguise, &cam_x, &cam_y);
                    deadlift_hoist_banked(cam_x, cam_y,
                                          (uint8_t)(lead_x - cam_x),
                                          (uint8_t)(lead_y - cam_y));
                    carrying_booth = 1;
                    render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                                 npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                                 active_disguise, &cam_x, &cam_y);
                    if (!booth_lifted_once) {
                        booth_lifted_once = 1;
                        dialogue_show_pages(dlg_booth_first_lift, 3);
                    }
                }
                keys = joypad();
            } else if (target == INTERACT_PILLOWHEAD && lead_char == CHAR_KORNDY) {
                uint8_t in_market = (map_current() == MAP_MARKET);
                uint8_t in_camp   = (map_current() == MAP_BRAMBLOS_CAMP);
                if (in_camp) {
                    /* Milestone 4 Scene 1: Pillowhead's Bramblos Couch Rest / Heal & Save */
                    conv_view_run(lead_char, CONV_NPC_PILLOWHEAD, active_disguise, CONV_NO_RUMBLE,
                                  dlg_camp_pillowhead_korndy, 2, cam_x, cam_y);
                } else if (in_market && cur_rift_state >= RIFT_BLOCKED && !schedule_read) {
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

                /* Hop onto couch cushion beside Pillowhead for cozy rest/save */
                couch_snuggle = 1;
                lead_x = in_camp ? 60 : (in_market ? 60 : 180);
                lead_y = in_camp ? 174 : (in_market ? 158 : 70);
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

                if (in_camp) {
                    dialogue_show_pages(&dlg_camp_pillowhead_korndy[2], 1);
                } else if (!had_coffee && !in_market) {
                    dialogue_show_pages(dlg_couch_save_first, 1);
                } else {
                    dialogue_show_pages(dlg_couch_save_repeat, 1);
                }

                /* Hop back onto porch deck */
                couch_snuggle = 0;
                lead_x = in_camp ? 56 : (in_market ? 56 : 176);
                lead_y = in_camp ? 188 : (in_market ? 172 : 84);
                lead_dir = DIR_UP;
                render_scene(lead_x, lead_y, lead_dir, lead_char, 0, 0,
                             npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                             active_disguise, &cam_x, &cam_y);

                if (!had_coffee && !in_market && !in_camp) {
                    had_coffee = 1;
                    megaphone_heard = 1;
                    map_set_gate_state(megaphone_heard, fluffy_met, fluffy_cleared, active_disguise);
                    /* Megaphone Hook from the Burrowen Farmers Market! */
                    sfx_megaphone();
                    fx_tremor_banked(14, cam_x, cam_y);
                    dialogue_show_pages(dlg_megaphone, 5);
                }
                keys = joypad();
            } else if (target == INTERACT_ALEXANDER || target == INTERACT_BRAD) {
                if (!camp_met_duo) {
                    /* First campfire exchange: Alexander PASTE(TM) BOING! gag + Brad C-major strum */
                    conv_view_run(lead_char, CONV_NPC_ALEXANDER, active_disguise, CONV_NO_RUMBLE,
                                  dlg_camp_campfire, 7, cam_x, cam_y);
                    camp_met_duo = 1;
                } else if (target == INTERACT_ALEXANDER) {
                    conv_view_run(lead_char, CONV_NPC_ALEXANDER, active_disguise, CONV_NO_RUMBLE,
                                  dlg_alexander_repeat, 2, cam_x, cam_y);
                } else {
                    conv_view_run(lead_char, CONV_NPC_BRAD, active_disguise, CONV_NO_RUMBLE,
                                  dlg_brad_repeat, 2, cam_x, cam_y);
                }
                keys = joypad();
            } else if (target >= INTERACT_YARD_SIGN) {
                int16_t fx, fy;
                uint8_t fdir, wf = lead_frame;
                get_follower_pos(&fx, &fy, &fdir);
                depot_handle_interact_b9(target, &lead_char,
                                         &lead_x, &lead_y, &lead_dir,
                                         &fx, &fy, &fdir, active_disguise,
                                         &npc_ticks, &wf, &pop_state);
                keys = joypad();
            } else if (target != INTERACT_NONE) {
                dialogue_show_interaction(target, lead_char, megaphone_heard,
                                          active_disguise, cam_x, cam_y);
                keys = joypad();
            }
        }

        prev_keys = keys;
        npc_ticks++;
        pop_tick_b8(&pop_state);

        if (map_current() >= MAP_BRAMBLOS_YARD) {
            int16_t fx, fy;
            uint8_t fdir, wf = lead_frame;
            uint8_t was_solo = pop_state.solo_porky;
            get_follower_pos(&fx, &fy, &fdir);
            depot_tick_b9(map_current(), &lead_char,
                          &lead_x, &lead_y, &lead_dir,
                          &fx, &fy, &fdir, active_disguise,
                          &npc_ticks, &wf, &pop_state);
            if (was_solo && !pop_state.solo_porky) {
                init_trail_from(lead_x, lead_y, fx, fy, lead_dir);
            }
        }

        /* 5. Y-Sorted Render & Hardware Update */
        render_scene(lead_x, lead_y, lead_dir, lead_char, lead_frame, moved,
                     npc_ticks, porky_joined, megaphone_heard, fluffy_cleared,
                     active_disguise, &cam_x, &cam_y);
    }
}

void main(void) {
    uint8_t scene_preset;

    DISPLAY_OFF;
    if (_cpu == CGB_TYPE) {
        cpu_fast();
    }
    sound_init();
    tiles_load_all_vram();
    SPRITES_8x8;

    scene_preset = title_screen_run_banked();
    run_overworld(scene_preset);
}
