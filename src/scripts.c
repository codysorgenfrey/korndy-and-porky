#pragma bank 4

#include "scripts.h"
#include "tiles.h"

/* --- Scene 1 & Scene 2 Part 1 (Milestone 1) --- */

const DialoguePage dlg_wakeup[2] = {
    { "KORNDY", PORTRAIT_KORNDY, "MORNIN', QUILVANE! TIME TO..." },
    { "KORNDY", PORTRAIT_KORNDY, "RADIATE HIGH-FRUCTOSE CHARISMA!" },
};

const DialoguePage dlg_microwave_pre[2] = {
    { "MICROWAVE", PORTRAIT_NONE, "A SCORCHED MICROWAVE." },
    { "MICROWAVE", PORTRAIT_NONE, "THE 'POPCORN' BUTTON IS TAPED OVER: NEVER AGAIN." },
};

const DialoguePage dlg_microwave_post[1] = {
    { "KORNDY", PORTRAIT_KORNDY, "WHEW! STILL SMELLS LIKE '04 IN HERE!" },
};

const DialoguePage dlg_toestub[2] = {
    { "KORNDY", PORTRAIT_KORNDY, "BONK! OW!! STUBBED MY TOE ON THE DOORFRAME!!" },
    { "KORNDY", PORTRAIT_KORNDY, "HUSK MY LIFE!!!" },
};

const DialoguePage dlg_toestub_snap[1] = {
    { "KORNDY", PORTRAIT_KORNDY, "HAHA! TOTALLY FINE! LET'S GO!" },
};

const DialoguePage dlg_pillowhead_first[2] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "WHOA, HEARD THAT DOORFRAME!" },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "PULL UP A CUSHION, MAN." },
};

const DialoguePage dlg_pillowhead_repeat[1] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "PULL UP A CUSHION ANYTIME, MAN." },
};

const DialoguePage dlg_pillowhead_porky[3] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "OH. COOL. SO YOU TWO ARE A 'DUO' NOW." },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "NEAT. I'VE BEEN HIS PAL SINCE '98." },
    { "MR. PORKY",  PORTRAIT_PORKY,      "..." },
};

const DialoguePage dlg_couch_save_first[1] = {
    { "REST & SAVE", PORTRAIT_NONE, "TOES UN-STUBBED! HP RESTORED & GAME SAVED." },
};

const DialoguePage dlg_couch_save_repeat[1] = {
    { "REST & SAVE", PORTRAIT_NONE, "HP RESTORED & GAME SAVED." },
};

const DialoguePage dlg_megaphone[5] = {
    { "MEGAPHONE",  PORTRAIT_NONE,       "FREE SAMPLES! COME GET YOUR FREE SAMPLES..." },
    { "MEGAPHONE",  PORTRAIT_NONE,       "AT THE BURROWEN FARMERS MARKET!" },
    { "KORNDY",     PORTRAIT_KORNDY,     "FREE SAMPLES! SAY LESS, BESTIE!" },
    { "KORNDY",     PORTRAIT_KORNDY,     "HEADING NORTH!" },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "HAVE FUN, MAN! DON'T GET BOILED." },
};

const DialoguePage dlg_tv_korndy[2] = {
    { "PINK PILLOW", PORTRAIT_TV, "HI KORNDY! * DON'T LET HIM FORGET..." },
    { "PINK PILLOW", PORTRAIT_TV, "TO UNPLUG ME IF IT RAINS!" },
};

const DialoguePage dlg_tv_porky[2] = {
    { "PINK PILLOW", PORTRAIT_TV,    "OH! HELLO BIG GUY! * VERY STOIC." },
    { "MR. PORKY",   PORTRAIT_PORKY, "..." },
};

const DialoguePage dlg_hedgehog_korndy[2] = {
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "SNIFF SNIFF. TOTALLY UNBOTHERED." },
    { "KORNDY",   PORTRAIT_KORNDY,   "NOT A QUILL OUT OF PLACE, KING!" },
};

const DialoguePage dlg_hedgehog_porky[2] = {
    { "HEDGEHOG",  PORTRAIT_HEDGEHOG, "CALM HEDGEHOG NOISES! *" },
    { "MR. PORKY", PORTRAIT_PORKY,    "..." },
};

const DialoguePage dlg_signpost[2] = {
    { "BURROWEN SIGN", PORTRAIT_NONE, "BURROWEN - QUILVANE'S COZIEST STARTER HUB!" },
    { "BURROWEN SIGN", PORTRAIT_NONE, "NORTH: FARMERS MARKET." },
};

const DialoguePage dlg_mailbox[1] = {
    { "MAILBOX", PORTRAIT_NONE, "KORNDY'S BUNGALOW. FULL OF METAL ZINES." },
};

const DialoguePage dlg_north_before_coffee[1] = {
    { "KORNDY", PORTRAIT_KORNDY, "SHOULD GRAB COFFEE WITH PILLOWHEAD FIRST!" },
};

const DialoguePage dlg_poster[2] = {
    { "METAL POSTER", PORTRAIT_NONE, "CRUSHING SKULLS TOUR '99!" },
    { "METAL POSTER", PORTRAIT_NONE, "YOUR FAVORITE ALBUM." },
};

const DialoguePage dlg_photo[2] = {
    { "FAMILY PHOTO", PORTRAIT_NONE, "A FRAMED PHOTO OF A CORNFIELD." },
    { "FAMILY PHOTO", PORTRAIT_NONE, "THE WHOLE FAMILY?" },
};

const DialoguePage dlg_table_hedgehog[3] = {
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "..." },
    { "KORNDY",   PORTRAIT_KORNDY,   "MORNING, LITTLE KING!" },
    { "KORNDY",   PORTRAIT_KORNDY,   "LOOKING SHARP!" },
};

const DialoguePage dlg_bed[1] = {
    { "KORNDY'S BED", PORTRAIT_NONE, "NO TIME FOR NAPS! QUILVANE NEEDS ME!" },
};

/* --- Scene 2 Part 2: Fluffy's Gate & Terrible Yellow Disguises --- */

const DialoguePage dlg_fluffy_no_disguise[2] = {
    { "FLUFFY", PORTRAIT_NONE, "NO WAY, BUDDY. STEP IN THERE AND..." },
    { "FLUFFY", PORTRAIT_NONE, "YOU'LL MEET YOUR MAIZE-ER!" },
};

const DialoguePage dlg_fluffy_taxi[1] = {
    { "FLUFFY", PORTRAIT_NONE, "WATCH OUT, THE YELLOW ONES DON'T STOP!" },
};

const DialoguePage dlg_fluffy_duck[1] = {
    { "FLUFFY", PORTRAIT_NONE, "DON'T WORRY, I'LL PUT THE TRAFFIC STOP ON YOUR BILL." },
};

const DialoguePage dlg_fluffy_pencil[1] = {
    { "FLUFFY", PORTRAIT_NONE, "LOOKIN SHARP, GET THE LEAD OUT!" },
};

const DialoguePage dlg_fluffy_banana[2] = {
    { "FLUFFY", PORTRAIT_NONE, "DID YOU KNOW MONKEYS OPEN..." },
    { "FLUFFY", PORTRAIT_NONE, "BANANAS FROM THE BOTTOM?" },
};

const DialoguePage dlg_fluffy_cleared[1] = {
    { "FLUFFY", PORTRAIT_NONE, "HEAD RIGHT IN, CITIZEN. STAY SAFE!" },
};

const DialoguePage dlg_equip_taxi[1] = {
    { "DISGUISE", PORTRAIT_NONE, "EQUIPPED CHECKERED TAXI ROOF SIGN!" },
};

const DialoguePage dlg_equip_duck[1] = {
    { "DISGUISE", PORTRAIT_NONE, "EQUIPPED ORANGE RUBBER DUCK BEAK!" },
};

const DialoguePage dlg_equip_pencil[1] = {
    { "DISGUISE", PORTRAIT_NONE, "EQUIPPED GIANT PINK PENCIL ERASER!" },
};

const DialoguePage dlg_equip_banana[1] = {
    { "DISGUISE", PORTRAIT_NONE, "EQUIPPED BANANA PEEL & STICKER!" },
};

/* --- Scene 3: Burrowen Farmers Market & Meet Pasterick --- */

const DialoguePage dlg_market_pillowhead[2] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "HEY MAN, FIGURED WE'D GRAB SOME..." },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "FREE SAMPLES TOO. PULL UP A CUSHION!" },
};

const DialoguePage dlg_market_tv[2] = {
    { "PINK PILLOW", PORTRAIT_TV, "BZZT! GREAT RECEPTION OUT HERE! *" },
    { "PINK PILLOW", PORTRAIT_TV, "LOVE THE... TOTALLY NORMAL HAT!" },
};

const DialoguePage dlg_townie1[2] = {
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "BEST BREAKFAST I'VE HAD ALL WEEK!" },
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "SO GLOSSY! REALLY COATS THE RIBS!" },
};

const DialoguePage dlg_townie2[2] = {
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "CLEARED MY SCRAPED KNEE RIGHT UP!" },
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "CAN'T BEND IT NOW, SO ZERO PAIN!" },
};

const DialoguePage dlg_townie3[2] = {
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "MY HEADACHE IS GONE, LUNCH OPTIMIZED..." },
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "AND I FEEL 14 PERCENT STANDARDIZED!" },
};

const DialoguePage dlg_market_sign[2] = {
    { "MARKET SIGN", PORTRAIT_NONE, "BURROWEN FARMERS MARKET - OPEN DAILY!" },
    { "MARKET SIGN", PORTRAIT_NONE, "NORTH: PASTE DEMO BOOTH. FREE SAMPLES!" },
};

const DialoguePage dlg_paste_sign[1] = {
    { "PASTE BOOTH", PORTRAIT_NONE, "\"PASTE MAKES LIFE BETTER!\" FREE JARS!" },
};

const DialoguePage dlg_paste_mailbox[1] = {
    { "MAILBOX", PORTRAIT_NONE, "FRESHLY COATED IN PASTE. ODDLY SMOOTH." },
};

const DialoguePage dlg_stall_brew[1] = {
    { "BREWERY STAND", PORTRAIT_NONE, "MEXICAN CORN LAGER ON TAP! KORNDY FEELS CONFLICTED." },
};

const DialoguePage dlg_stall_knits[1] = {
    { "QUILL KNITS", PORTRAIT_NONE, "HAND-KNIT HEDGEHOG PONCHOS! EACH ONE HAS 400 HOLES." },
};

const DialoguePage dlg_stall_jam[1] = {
    { "JAM STAND", PORTRAIT_NONE, "BERRY & PEACH JAM! 'NO GUITARS. NOT THAT KIND OF JAM.'" },
};

const DialoguePage dlg_stall_corn[1] = {
    { "SHUCKING DEMO", PORTRAIT_NONE, "LIVE CORN SHUCKING AT NOON! GLAD I WORE A DISGUISE." },
};

const DialoguePage dlg_pasterick_booth[6] = {
    { "PASTERICK", PORTRAIT_NONE, "PASTE MAKES LIFE BETTER! CARE FOR..." },
    { "PASTERICK", PORTRAIT_NONE, "A FREE SAMPLE? ONE JAR DOES IT ALL!" },
    { "PASTERICK", PORTRAIT_NONE, "...WAIT. THAT'S A DISCONTINUED-" },
    { "PASTERICK", PORTRAIT_NONE, "UH, I MEAN! WHAT A DELIGHTFUL..." },
    { "PASTERICK", PORTRAIT_NONE, "LOCAL PRODUCE ENTHUSIAST!" },
    { "PASTERICK", PORTRAIT_NONE, "WHOA! MY DEMO JAR- DON'T SPILL IT!" },
};

/* =========================================================================
 * SCENE 4: THE BASELINE(TM) RIFT & MR. PORKY JOINS
 * ========================================================================= */

const DialoguePage dlg_rift_tear[2] = {
    { "", PORTRAIT_NONE, "CRACK!! A GRAY-BEIGE RIFT RIPS OPEN!" },
    { "PASTERICK", PORTRAIT_NONE, "CODE BEIGE! CONTAIN THE BASELINE!" },
};

const DialoguePage dlg_hedgehog_rescue[2] = {
    { "KORNDY", PORTRAIT_KORNDY, "WAIT- THERE'S A HEDGEHOG ON THE EDGE!" },
    { "KORNDY", PORTRAIT_KORNDY, "NICE JOB! NOT A QUILL OUT OF PLACE!" },
};

const DialoguePage dlg_porky_joins[5] = {
    { "KORNDY", PORTRAIT_KORNDY, "WHOA! THANKS, BIG GUY! WHO ARE YOU?!" },
    { "???", PORTRAIT_PORKY, "..." },
    { "KORNDY", PORTRAIT_KORNDY, "NOT MUCH OF A TALKER? NICE BACON SANDWICH!" },
    { "KORNDY", PORTRAIT_KORNDY, "I'M CALLING YOU... MR. PORKY!" },
    { "MR. PORKY", PORTRAIT_PORKY, "..." },
};

const DialoguePage dlg_porky_banner[1] = {
    { "", PORTRAIT_PORKY, "MR. PORKY JOINED THE DUO!" },
};

/* =========================================================================
 * SCENE 5: PASTE(TM) CLEAN-UP, TV CONFISCATION & DEADLIFT TUTORIAL
 * ========================================================================= */

const DialoguePage dlg_cleanup_chaos[8] = {
    { "PASTERICK", PORTRAIT_NONE, "YOU TWO CAUSED AN UNPERMITTED..." },
    { "PASTERICK", PORTRAIT_NONE, "AGRICULTURAL DISTURBANCE!" },
    { "PASTERICK", PORTRAIT_NONE, "NOTHING PERSONAL, FOLKS!" },
    { "PASTERICK", PORTRAIT_NONE, "JUST KEEPING QUILVANE SMOOTH AND COMPLIANT!" },
    { "PASTERICK", PORTRAIT_NONE, "CLEAN-UP CREW! SPACKLE THAT RIFT!" },
    { "PINK TV", PORTRAIT_NONE, "EXCUSE ME?! PUT ME DOWN! WE WERE HAVING COFFEE!" },
    { "PASTE CREW", PORTRAIT_NONE, "UNLICENSED TV! ROUTING TO BRAMBLOS DEPOT!" },
    { "KORNDY", PORTRAIT_KORNDY, "HEY! THEY SHOVED THEIR BOOTH OVER THE EXIT!" },
};

/* Beat 1: TV Confiscation ONLY */
const DialoguePage dlg_pillowhead_tv_gone[3] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "WELL, THAT'S A BUMMER. GRAB HER FROM BRAMBLOS?" },
    { "KORNDY", PORTRAIT_KORNDY, "NOBODY CONFISCATES PILLOWHEAD'S TV GIRLFRIEND!!" },
    { "MR. PORKY", PORTRAIT_PORKY, "..." },
};

/* Beat 2: PASTE(TM) Regional Rollout & Supply Schedule ONLY */
const DialoguePage dlg_rollout_schedule[4] = {
    { "", PORTRAIT_NONE, "PILLOWHEAD HANDS YOU A DROPPED CLIPBOARD." },
    { "SCHEDULE", PORTRAIT_NONE, "PASTE ROLLOUT: BURROWEN (DONE) -> BRAMBLOS..." },
    { "SCHEDULE", PORTRAIT_NONE, "... -> URCHMERE -> SNOUTIA!" },
    { "KORNDY", PORTRAIT_KORNDY, "BRAMBLOS IS JUST OVER BURROWEN BRIDGE!" },
};

/* Beat 3: Pillowhead teaches SELECT to swap leads ONLY */
const DialoguePage dlg_pillowhead_select_tip[2] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "THAT NORTH EXIT IS BLOCKED SOLID..." },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "TRY PRESSING SELECT TO SWAP LEADS!" },
};

const DialoguePage dlg_check_pillowhead[1] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "SOMEONE HELP! MY TV... ER, GIRLFRIEND!" },
};

const DialoguePage dlg_booth_too_heavy[2] = {
    { "KORNDY", PORTRAIT_KORNDY, "HRNGH! THIS BOOTH WEIGHS A TON!" },
    { "KORNDY", PORTRAIT_KORNDY, "NO WAY I CAN BUDGE THIS BY MYSELF..." },
};

const DialoguePage dlg_booth_deadlift[2] = {
    { "MR. PORKY", PORTRAIT_PORKY, "..." },
    { "KORNDY", PORTRAIT_KORNDY, "WHOA! HE'S DEADLIFTING THE WHOLE BOOTH!" },
};

const DialoguePage dlg_booth_cleared[1] = {
    { "", PORTRAIT_NONE, "MR. PORKY TOSSED IT LIKE A FOLDING CHAIR." },
};

const DialoguePage dlg_booth_first_lift[3] = {
    { "PASTERICK", PORTRAIT_NONE, "HEY! THAT'S LEASED TRADE-SHOW PROPERTY!" },
    { "PASTERICK", PORTRAIT_NONE, "DO YOU KNOW WHAT MY SECURITY DEPOSIT WAS?!" },
    { "", PORTRAIT_NONE, "PRESS A TO TOSS THE BOOTH!" },
};

const DialoguePage dlg_booth_couch[1] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "NOT ON THE UPHOLSTERY, BIG GUY." },
};

const DialoguePage dlg_empty_crate[1] = {
    { "EMPTY CRATE", PORTRAIT_NONE, "ONLY A PINK FUZZY OUTLINE REMAINS..." },
};

const DialoguePage dlg_rift_patch[1] = {
    { "PASTE PATCH", PORTRAIT_NONE, "THE RIFT IS TROWELED OVER IN BEIGE PASTE." },
};

/* =========================================================================
 * SCENE 6: BURROWEN BRIDGE & FLUFFY'S BRIDGE CHARGE
 * ========================================================================= */

const DialoguePage dlg_bridge_sign[1] = {
    { "BRIDGE SIGN", PORTRAIT_NONE, "BURROWEN BRIDGE - GATEWAY TO BRAMBLOS!" },
};

const DialoguePage dlg_bramblos_sign[1] = {
    { "NORTH SIGN", PORTRAIT_NONE, "BRAMBLOS AHEAD! WALK NORTH TO CONTINUE." },
};

const DialoguePage dlg_fluffy_bridge_intro[5] = {
    { "FLUFFY", PORTRAIT_NONE, "HALT! BRIDGE IS LOCKED DOWN! CRIME SCENE PERIMETER!" },
    { "FLUFFY", PORTRAIT_NONE, "PUBLIC SAFETY FIRST! NOBODY CROSSES!" },
    { "FLUFFY", PORTRAIT_NONE, "...WAIT A SECOND. WHY DO YOU SMELL LIKE FRESH BACON?!" },
    { "KORNDY", PORTRAIT_KORNDY, "UH OH! MR. PORKY STUFF HIM!" },
    { "", PORTRAIT_NONE, "PRESS A TO TOSS PORKERS!" },
};

const DialoguePage dlg_fluffy_boss_ko[3] = {
    { "KORNDY", PORTRAIT_KORNDY, "WHOA! TOO MUCH TIGER!! RETREAT!!" },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "REST UP ON MY COUCH! YOU GOT THIS!" },
    { "MR. PORKY", PORTRAIT_PORKY, "..." },
};

const DialoguePage dlg_fluffy_victory[5] = {
    { "FLUFFY", PORTRAIT_NONE, "GHK... TOO MUCH... BACON..." },
    { "FLUFFY", PORTRAIT_NONE, "MY... CHOLESTEROL..." },
    { "", PORTRAIT_NONE, "FLUFFY KEELS OVER IN CARDIAC ARREST!" },
    { "KORNDY", PORTRAIT_KORNDY, "WHOA! WELL... THE BRIDGE IS CLEAR!" },
    { "MR. PORKY", PORTRAIT_PORKY, "..." },
};

const DialoguePage dlg_fluffy_ko[1] = {
    { "", PORTRAIT_NONE, "OUT COLD. SMELLS LIKE BACON." },
};

/* =========================================================================
 * MILESTONE 4, SCENE 1: BRAMBLOS BASE CAMP
 * ========================================================================= */

const DialoguePage dlg_camp_pillowhead_korndy[3] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "NICE BREEZE UP HERE. QUIET, TOO. TOO QUIET." },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "MISS HER YELLING AT COMMERCIAL BREAKS." },
    { "", PORTRAIT_NONE, "RESTED ON COUCH! FULL HP & SAVED!" },
};

const DialoguePage dlg_camp_pillowhead_porky[3] = {
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "OH, HEY BIG GUY. STILL HOVERING?" },
    { "PILLOWHEAD", PORTRAIT_PILLOWHEAD, "COOL. COOL COOL COOL." },
    { "MR. PORKY", PORTRAIT_PORKY, "..." },
};

const DialoguePage dlg_camp_empty_crate[1] = {
    { "EMPTY CRATE", PORTRAIT_NONE, "PILLOWHEAD'S TV USED TO SIT RIGHT HERE." },
};

const DialoguePage dlg_camp_campfire[7] = {
    { "", PORTRAIT_NONE, "ALEXANDER DABS PASTE(TM) ON HIS CHEEK... BOING!" },
    { "ALEXANDER", PORTRAIT_NONE, "WELCOME TO ZONE 2: SAP EXTRACTION -" },
    { "ALEXANDER", PORTRAIT_NONE, "WHERE WE DRAW THE LINE AT ASYMMETRY." },
    { "KORNDY", PORTRAIT_KORNDY, "OH COB! YOUR FACE!" },
    { "", PORTRAIT_NONE, "(BRAD STRUMS A BLAND C-MAJOR CHORD.)" },
    { "BRAD", PORTRAIT_NONE, "I USED TO HAVE A BAD ANGLE..." },
    { "BRAD", PORTRAIT_NONE, "...NOW I HAVE A BRAND GUIDELINE." },
};

const DialoguePage dlg_alexander_repeat[2] = {
    { "", PORTRAIT_NONE, "ALEXANDER DABS MORE PASTE(TM)... BOING!" },
    { "ALEXANDER", PORTRAIT_NONE, "SMOOTHING MY FACE WAS OUT OF SCOPE FOR Q2." },
};

const DialoguePage dlg_brad_repeat[2] = {
    { "", PORTRAIT_NONE, "(BRAD STRUMS A BLAND C-MAJOR CHORD.)" },
    { "BRAD", PORTRAIT_NONE, "NEXT SONG: QUARTERLY ALIGNMENT." },
};

const DialoguePage dlg_camp_hedgehogs[6] = {
    { "", PORTRAIT_NONE, "THEY PAW DABS OF PASTE(TM) ONTO THEIR QUILLS..." },
    { "", PORTRAIT_NONE, "...IT SLIDES RIGHT OFF! TOTALLY UNAFFECTED." },
    { "KORNDY", PORTRAIT_KORNDY, "LOOKS LIKE THAT PASTE(TM) WON'T STICK TO 'EM -" },
    { "KORNDY", PORTRAIT_KORNDY, "GUESS THEY'RE JUST TOO SHARP!" },
    { "MR. PORKY", PORTRAIT_PORKY, "..." },
    { "", PORTRAIT_NONE, "(MR. PORKY GIVES A TINY, PROUD NOD.)" },
};

const DialoguePage dlg_camp_notice[1] = {
    { "NOTICE", PORTRAIT_NONE, "UNAUTHORIZED WHIMSY WILL BE STANDARDIZED." },
};

const DialoguePage dlg_paste_drum[2] = {
    { "BULK DRUM", PORTRAIT_NONE, "STENCILED: ZONE 2: SAP EXTRACTION." },
    { "BULK DRUM", PORTRAIT_NONE, "BEIGE HOSES DRAIN PINE SAP INTO PASTE(TM) DRUMS." },
};

const DialoguePage dlg_tapped_tree[1] = {
    { "TAPPED PINE", PORTRAIT_NONE, "THIS PINE LOOKS PALE AND DRY FROM THE SAP-TAP." },
};

const DialoguePage dlg_camp_tent[1] = {
    { "CAMP TENT", PORTRAIT_NONE, "A COZY BRAMBLOS TENT. SMELLS LIKE PINE NEEDLES." },
};

const DialoguePage dlg_camp_fire[1] = {
    { "CAMPFIRE", PORTRAIT_NONE, "OPEN PASTE(TM) JARS SIT RIGHT BESIDE THE FIRE." },
};

const DialoguePage dlg_ravine_block[2] = {
    { "NORTH TRAIL", PORTRAIT_NONE, "NORTH TRAIL RAVINE -> PASTE(TM) BULK DEPOT." },
    { "KORNDY", PORTRAIT_KORNDY, "HEAD NORTH! LET'S CHECK OUT THAT RAVINE!" },
};

/* =========================================================================
 * MILESTONE 4, SCENE 2: NORTH TRAIL RAVINE & ON-DEMAND POPPING
 * ========================================================================= */

const DialoguePage dlg_ravine_pace[2] = {
    { "KORNDY", PORTRAIT_KORNDY, "A RAVINE! A LITERAL METAPHORICAL GULF!" },
    { "KORNDY", PORTRAIT_KORNDY, "WHAT ARE WE GONNA DO, BIG GUY - GROW WINGS?!" },
};

const DialoguePage dlg_ravine_zippo[2] = {
    { "KORNDY", PORTRAIT_KORNDY, "WAIT - WHAT'S THE LIGHTER FOR?" },
    { "KORNDY", PORTRAIT_KORNDY, "O-DAY OU-YAY OKE-SMAY EED-WAY!? ...WAIT A SECOND-" },
};

const DialoguePage dlg_ravine_unlock[2] = {
    { "KORNDY", PORTRAIT_KORNDY, "WHOA! MY SINUSES ARE SO CLEAR! DO THAT AGAIN!" },
    { "", PORTRAIT_NONE, "UNLOCKED: ON-DEMAND POPPING! PRESS B TO POP!" },
};

const DialoguePage dlg_ravine_sign[1] = {
    { "NOTICE", PORTRAIT_NONE, "BRIDGE REMOVED FOR PEDESTRIAN OPTIMIZATION." },
};

const DialoguePage dlg_ravine_switch_up[1] = {
    { "WOOD SWITCH", PORTRAIT_NONE, "A CHUNKY BRIDGE SWITCH. STEP ON IT!" },
};

const DialoguePage dlg_ravine_switch_dn[1] = {
    { "WOOD SWITCH", PORTRAIT_NONE, "CLICKED DOWN! THE LOG BRIDGE IS IN PLACE." },
};

const DialoguePage dlg_ravine_hh[2] = {
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "ZZZ... SNORT..." },
    { "KORNDY", PORTRAIT_KORNDY, "UNBOTHERED! FACE HIM & PRESS B TO LAUNCH HIM!" },
};

const DialoguePage dlg_depot_gate[2] = {
    { "DEPOT TRAIL", PORTRAIT_NONE, "NORTH: RAVINE PUZZLE YARD -> BULK DEPOT." },
    { "KORNDY", PORTRAIT_KORNDY, "HEAD NORTH! LET'S FIND PILLOWHEAD'S TV!" },
};

const DialoguePage dlg_ravine_bridge_drop[1] = {
    { "", PORTRAIT_NONE, "CLUNK! A LOG BRIDGE DROPPED ACROSS THE RAVINE!" },
};

/* =========================================================================
 * MILESTONE 5, SCENE 3: TWO-WING RAVINE PUZZLE YARD
 * ========================================================================= */

const DialoguePage dlg_yard_sign[2] = {
    { "DEPOT SAFETY", PORTRAIT_NONE, "BOTH WING SWITCHES OPEN THE DEPOT BRIDGE!" },
    { "DEPOT SAFETY", PORTRAIT_NONE, "WEST: SLICK PASTE SPILL! EAST: HEAVY DRUM." },
};

const DialoguePage dlg_yard_heavy_korndy[2] = {
    { "KORNDY", PORTRAIT_KORNDY, "TOO HEAVY FOR A CORN COB!" },
    { "", PORTRAIT_NONE, "PRESS SELECT FOR MR. PORKY & A TO DEADLIFT!" },
};

const DialoguePage dlg_yard_crate_blocking[1] = {
    { "KORNDY", PORTRAIT_KORNDY, "THAT CRATE IS IN THE WAY! DEADLIFT IT WITH A!" },
};

const DialoguePage dlg_yard_porky_slip[2] = {
    { "", PORTRAIT_NONE, "WHOOOP! MR. PORKY SLIPPED RIGHT BACK OVER!" },
    { "KORNDY", PORTRAIT_KORNDY, "TOO SLICK! WE NEED SOMETHING PASTE-IMMUNE!" },
};

const DialoguePage dlg_yard_nuke_gag[2] = {
    { "", PORTRAIT_NONE, "...KA-BOOOOM!! A MUSHROOM CLOUD RISES!" },
    { "KORNDY", PORTRAIT_KORNDY, "WHAT IN THE FARMER'S NAME WAS IN THAT CRATE?!" },
};

const DialoguePage dlg_yard_hh_landed[2] = {
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "*BLINK* ... *BLINK*" },
    { "KORNDY", PORTRAIT_KORNDY, "STUCK RIGHT ON THE PASTE! WEST LOCK ENGAGED!" },
};

const DialoguePage dlg_yard_east_first[2] = {
    { "", PORTRAIT_NONE, "CLANK! EAST LOCK SET! RETURN PLANK DROPPED!" },
    { "KORNDY", PORTRAIT_KORNDY, "NOW LET'S WEIGH DOWN THAT SLICK WEST SWITCH!" },
};

const DialoguePage dlg_yard_both_locks[1] = {
    { "", PORTRAIT_NONE, "CLUNK! BOTH LOCKS SET! DEPOT BRIDGE DROPPED!" },
};

const DialoguePage dlg_yard_wswitch_slick[1] = {
    { "WEST SWITCH", PORTRAIT_NONE, "COATED IN SLICK LEAKING PASTE(TM)!" },
};

const DialoguePage dlg_yard_eswitch_drum[1] = {
    { "EAST SWITCH", PORTRAIT_NONE, "A HEAVY PASTE(TM) DRUM SITS ON THIS SWITCH." },
};

const DialoguePage dlg_yard_hh_hint[2] = {
    { "HEDGEHOG", PORTRAIT_HEDGEHOG, "SNORT... *BLINK*" },
    { "KORNDY", PORTRAIT_KORNDY, "PASTE-IMMUNE! CLEAR THE CRATE & POP (B) HIM!" },
};

/* =========================================================================
 * MILESTONE 5, SCENE 4: BRAMBLOS BULK DEPOT, RIFT & PASTERICK CAMEO
 * ========================================================================= */

const DialoguePage dlg_depot_clipboard[3] = {
    { "ZONE 2 REPORT", PORTRAIT_NONE, "ZONE 2 REPORT: A & B: FACES UNFIXABLE..." },
    { "ZONE 2 REPORT", PORTRAIT_NONE, "(ONE LINE). BRAINS COMPLIANT." },
    { "ZONE 2 REPORT", PORTRAIT_NONE, "HEDGEHOGS: IMMUNE TO PASTE(TM). DO NOT ENGAGE." },
};

const DialoguePage dlg_depot_rift[2] = {
    { "BASELINE RIFT", PORTRAIT_NONE, "A FLICKERING GRAY-BEIGE RIFT HUMS OPENLY!" },
    { "KORNDY", PORTRAIT_KORNDY, "THEY'RE DUMPING BRAMBLOS TREE SAP STRAIGHT IN!" },
};

const DialoguePage dlg_depot_chute[1] = {
    { "LOADING CHUTE", PORTRAIT_NONE, "SAP DRUMS ROLL STRAIGHT INTO THE RIFT..." },
};

const DialoguePage dlg_depot_tv_intro[2] = {
    { "PINK PILLOW", PORTRAIT_TV, "KORNDY! THEY'RE TRYING TO DOWNGRADE ME TO..." },
    { "PINK PILLOW", PORTRAIT_TV, "STANDARD DEF! THIS CART HAS AWFUL SUSPENSION!" },
};

const DialoguePage dlg_depot_pasterick_slip[3] = {
    { "PASTERICK", PORTRAIT_NONE, "BATCH NO. 04?! HOW'D YOU GET OUT OF- UH, HEY!" },
    { "PASTERICK", PORTRAIT_NONE, "RESTRICTED AREA! YOU CAN'T BE IN HERE!" },
    { "KORNDY", PORTRAIT_KORNDY, "FARMER'S NAME! HAND OVER PILLOWHEAD'S GIRL!" },
};

const DialoguePage dlg_depot_scooter_tv[1] = {
    { "PINK PILLOW", PORTRAIT_TV, "HEY WATCH YOUR HANDS YOU IDIOT!" },
};

const DialoguePage dlg_depot_scooter_exit[4] = {
    { "PASTERICK", PORTRAIT_NONE, "GOTTA RUN! SPONSORING A FISHING CONTEST..." },
    { "PASTERICK", PORTRAIT_NONE, "AT URCHMERE WATERFRONT! ALEXANDER, BRAD -" },
    { "PASTERICK", PORTRAIT_NONE, "PLEASE HANDLE THEIR ONBOARDING!" },
    { "PASTERICK", PORTRAIT_NONE, "PASTE MAKES LIFE BETTER! *" },
};

const DialoguePage dlg_depot_boss_cliff[3] = {
    { "ALEXANDER", PORTRAIT_NONE, "LET'S TAKE THIS OFFLINE - PERMANENTLY." },
    { "BRAD", PORTRAIT_NONE, "HOLD MUSIC STARTS NOW. STAY ON THE LINE." },
    { "", PORTRAIT_NONE, "MILESTONE 5 CLEAR! BOSS FIGHT IN MILESTONE 6!" },
};

const DialoguePage dlg_depot_alex_idle[1] = {
    { "ALEXANDER", PORTRAIT_NONE, "DUO BOSS COMING IN MILESTONE 6. STAY TUNED." },
};

const DialoguePage dlg_depot_brad_idle[1] = {
    { "BRAD", PORTRAIT_NONE, "ONBOARDING SCHEDULED FOR MILESTONE 6." },
};
