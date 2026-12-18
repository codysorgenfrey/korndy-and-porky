#ifndef SCRIPTS_H
#define SCRIPTS_H

#include "dialogue.h"

#define SCRIPTS_BANK 4

/* Scene 1 & Scene 2 Part 1 (Milestone 1) */
extern const DialoguePage dlg_wakeup[2];
extern const DialoguePage dlg_microwave_pre[2];
extern const DialoguePage dlg_microwave_post[1];
extern const DialoguePage dlg_toestub[2];
extern const DialoguePage dlg_toestub_snap[1];
extern const DialoguePage dlg_pillowhead_first[2];
extern const DialoguePage dlg_pillowhead_repeat[1];
extern const DialoguePage dlg_pillowhead_porky[3];
extern const DialoguePage dlg_couch_save_first[1];
extern const DialoguePage dlg_couch_save_repeat[1];
extern const DialoguePage dlg_megaphone[5];
extern const DialoguePage dlg_tv_korndy[2];
extern const DialoguePage dlg_tv_porky[2];
extern const DialoguePage dlg_hedgehog_korndy[2];
extern const DialoguePage dlg_hedgehog_porky[2];
extern const DialoguePage dlg_signpost[2];
extern const DialoguePage dlg_mailbox[1];
extern const DialoguePage dlg_north_before_coffee[1];
extern const DialoguePage dlg_poster[2];
extern const DialoguePage dlg_photo[2];
extern const DialoguePage dlg_table_hedgehog[3];
extern const DialoguePage dlg_bed[1];

/* Scene 2 Part 2: Fluffy's Gate & Terrible Yellow Disguises */
extern const DialoguePage dlg_fluffy_no_disguise[2];
extern const DialoguePage dlg_fluffy_taxi[1];
extern const DialoguePage dlg_fluffy_duck[1];
extern const DialoguePage dlg_fluffy_pencil[1];
extern const DialoguePage dlg_fluffy_banana[2];
extern const DialoguePage dlg_fluffy_cleared[1];

extern const DialoguePage dlg_equip_taxi[1];
extern const DialoguePage dlg_equip_duck[1];
extern const DialoguePage dlg_equip_pencil[1];
extern const DialoguePage dlg_equip_banana[1];

/* Scene 3: Burrowen Farmers Market & Meet Pasterick */
extern const DialoguePage dlg_market_pillowhead[2];
extern const DialoguePage dlg_market_tv[2];
extern const DialoguePage dlg_townie1[2];
extern const DialoguePage dlg_townie2[2];
extern const DialoguePage dlg_townie3[2];
extern const DialoguePage dlg_market_sign[2];
extern const DialoguePage dlg_paste_sign[1];
extern const DialoguePage dlg_paste_mailbox[1];
extern const DialoguePage dlg_stall_brew[1];
extern const DialoguePage dlg_stall_knits[1];
extern const DialoguePage dlg_stall_jam[1];
extern const DialoguePage dlg_stall_corn[1];
extern const DialoguePage dlg_pasterick_booth[6];

/* Scene 4: The Baseline(TM) Rift & Mr. Porky Joins */
extern const DialoguePage dlg_rift_tear[2];
extern const DialoguePage dlg_hedgehog_rescue[2];
extern const DialoguePage dlg_porky_joins[5];
extern const DialoguePage dlg_porky_banner[1];

/* Scene 5: PASTE(TM) Clean-Up, TV Confiscation & Organic Deadlift Tutorial */
extern const DialoguePage dlg_cleanup_chaos[8];
extern const DialoguePage dlg_pillowhead_tv_gone[3];
extern const DialoguePage dlg_rollout_schedule[4];
extern const DialoguePage dlg_pillowhead_select_tip[2];
extern const DialoguePage dlg_check_pillowhead[1];
extern const DialoguePage dlg_booth_too_heavy[2];
extern const DialoguePage dlg_booth_deadlift[2];
extern const DialoguePage dlg_booth_cleared[1];
extern const DialoguePage dlg_booth_first_lift[3];
extern const DialoguePage dlg_booth_couch[1];
extern const DialoguePage dlg_empty_crate[1];
extern const DialoguePage dlg_rift_patch[1];

/* Scene 6: Burrowen Bridge & Fluffy's Bridge Charge */
extern const DialoguePage dlg_bridge_sign[1];
extern const DialoguePage dlg_bramblos_sign[1];
extern const DialoguePage dlg_fluffy_bridge_intro[5];
extern const DialoguePage dlg_fluffy_boss_ko[3];
extern const DialoguePage dlg_fluffy_victory[5];
extern const DialoguePage dlg_fluffy_ko[1];

/* Milestone 4, Scene 1: Bramblos Base Camp */
extern const DialoguePage dlg_camp_pillowhead_korndy[3];
extern const DialoguePage dlg_camp_pillowhead_porky[3];
extern const DialoguePage dlg_camp_empty_crate[1];
extern const DialoguePage dlg_camp_campfire[7];
extern const DialoguePage dlg_alexander_repeat[2];
extern const DialoguePage dlg_brad_repeat[2];
extern const DialoguePage dlg_camp_hedgehogs[6];
extern const DialoguePage dlg_camp_notice[1];
extern const DialoguePage dlg_paste_drum[2];
extern const DialoguePage dlg_tapped_tree[1];
extern const DialoguePage dlg_camp_tent[1];
extern const DialoguePage dlg_camp_fire[1];
extern const DialoguePage dlg_ravine_block[2];

/* Milestone 4, Scene 2: North Trail Ravine & On-Demand Popping */
extern const DialoguePage dlg_ravine_pace[2];
extern const DialoguePage dlg_ravine_zippo[2];
extern const DialoguePage dlg_ravine_unlock[2];
extern const DialoguePage dlg_ravine_sign[1];
extern const DialoguePage dlg_ravine_switch_up[1];
extern const DialoguePage dlg_ravine_switch_dn[1];
extern const DialoguePage dlg_ravine_hh[2];
extern const DialoguePage dlg_depot_gate[2];
extern const DialoguePage dlg_ravine_bridge_drop[1];

/* Milestone 5, Scene 3: Two-Wing Ravine Puzzle Yard */
extern const DialoguePage dlg_yard_sign[2];
extern const DialoguePage dlg_yard_heavy_korndy[2];
extern const DialoguePage dlg_yard_crate_blocking[1];
extern const DialoguePage dlg_yard_porky_slip[2];
extern const DialoguePage dlg_yard_nuke_gag[2];
extern const DialoguePage dlg_yard_hh_landed[2];
extern const DialoguePage dlg_yard_east_first[2];
extern const DialoguePage dlg_yard_both_locks[1];
extern const DialoguePage dlg_yard_wswitch_slick[1];
extern const DialoguePage dlg_yard_eswitch_drum[1];
extern const DialoguePage dlg_yard_hh_hint[2];

/* Milestone 5, Scene 4: Bramblos Bulk Depot, Rift & Pasterick Cameo */
extern const DialoguePage dlg_depot_clipboard[3];
extern const DialoguePage dlg_depot_rift[2];
extern const DialoguePage dlg_depot_chute[1];
extern const DialoguePage dlg_depot_tv_intro[2];
extern const DialoguePage dlg_depot_pasterick_slip[3];
extern const DialoguePage dlg_depot_scooter_tv[1];
extern const DialoguePage dlg_depot_scooter_exit[4];
extern const DialoguePage dlg_depot_boss_cliff[3];
extern const DialoguePage dlg_depot_alex_idle[1];
extern const DialoguePage dlg_depot_brad_idle[1];

#endif
