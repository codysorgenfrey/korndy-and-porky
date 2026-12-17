# Korndy & Mr. Porky: Stick Together

> **Status:** Story Bible & Game Design Foundation

## Overview

- **Game Title:** **Korndy & Mr. Porky: Stick Together**
- **World Name:** **Quilvane** *(flipped into **Baseline™** in Act 3)*
- **Platform:** Game Boy Color (`.gbc`)
- **Toolchain:** GBDK-2020 (C)
- **Hardware Target:** Emulators and real Game Boy Color hardware (flashcart-ready, MBC5 ROM/RAM banking, SRAM battery-backed saves)

---

## Core Design Pillars

1. **Sprawling Open-World Exploration:** Inspired by *Pokémon Sapphire* — interconnected towns, routes, dungeons, hidden secrets, ability-gated backtracking, and a long-form campaign targeting a **10–15+ hour blind playthrough** without guides or cheats.
2. **No Monster-Catching or Turn-Based Battling:** Intentionally avoids Pokémon-style creature collection and menu-driven turn-based combat.
3. **Overworld vs. Boss Combat *(Locked In)*:** Overworld exploration focuses on **puzzles, jokes, and light non-lethal slapstick** (bonking, lifting, pushing, and popping things interactively — no random trash-mob fights). Full **real fights are reserved for Boss Battles** using a shared **Duo HP bar**; hitting 0 HP respawns you on **Pillowhead's last couch save** (implying lore-unkillable Mr. Porky fireman-carried you both back).
4. **Tone:** Pure comedy — funny, dark, and grotesque humor (inspired by *High on Life*), backed by genuinely wild, high-stakes plot twists.

---

## Main Characters

### Korndy — *"Cody, but corn."*

![Korndy Concept Art](../assets/concept-art/korndy.png)

- **Appearance:** Bright yellow, part-human, part-corn. Blonde spiky hair topped with a corn cob and silk, yellow corn-kernel body/suit, white sneakers. Carries a black Explorer-style electric guitar and oversized headphones.
- **Personality:** Flamboyant, bouncy, aggressively cheerful, and obsessed with loud music and heavy metal (*"Music Makes Life Korny"*). Swings wildly between blindingly sunny good vibes and an unhinged heavy-metal meltdown — then snaps right back to cheerful like nothing happened.
- **Powers & Mechanics:**
  - **Sunny Side *(Weaponized Corniness)*:** Blinding positivity, terrible corn puns, corn-silk/husk tricks (grappling, pulling switches), and charming weird NPCs & hedgehogs.
  - **Popping *(On-Demand Duo Launch Move)*:** No formal "mode" name — Korndy simply **pops** on demand (short cooldown), triggered by Mr. Porky's rotating library of deadpan dark-comedy micro-animations (flicking a **Zippo lighter** under Korndy's corn head, delivering a **stone-faced haymaker**, focusing a **magnifying glass**, slapping a **pat of butter + match** on his head, or jamming **heavy-metal headphones** onto his ears at max volume). Popping **launches Mr. Porky** (or completely unbothered hedgehog NPCs) onto hard-to-reach ledges, across gaps, or onto distant switches before Korndy snaps right back to cheerful.
- **Backstory:** *(See Act 2 — bio-engineered as a discontinued "endless good-vibes mascot.")*

#### Korndy's Corn Profanities *(Voice & Dialogue Bank)*

Use these for Korndy's sudden heavy-metal meltdowns, pratfalls, and startled reactions (before snapping right back to aggressively cheerful):

- `"Husk my life!!!"` *(Used in Act 1, Scene 1 — Bungalow doorframe toe-stub gag)*
- `"What the shuck?!"`
- `"Mother husker!"`
- `"Oh, for corn's sake!"`
- `"Cob-dammit!"`
- `"Well, kernel me sideways."`
- `"Son of a cob"`

#### Enemy Corn Taunts *(vs. Korndy — Voice & Dialogue Bank)*

Save these for bosses, security guards, and enemies threatening or bantering with Korndy:

- `"Time to meet your maize-er."` *(Adapted in Act 1, Scene 2 — Fluffy's Gate warning)*
- `"Say your prayers, kernel. You’re about to get popped."`
- `"Consider yourself… *shucked*."`
- `"I’m gonna cream you."`
- `"Looks like you’re in hot water now."`
- `"I’ve got an ear for revenge."`
- `"You’re all washed up—time to hit the butter."`
- `"Hasta la vista, baby corn."`

### Mr. Porky — *"BUFF. STOIC. SURVIVES."*

![Mr. Porky Concept Art](../assets/concept-art/mr-porky.png)

- **Appearance:** Absurdly jacked humanoid pig wearing dark olive cargo joggers (and a tattered hooded coat in **Baseline™ / The Harsher World**).
- **Personality:** Completely stoic — never shows any emotion and never speaks (`...`). Eats meat/ribs, deadlifts heavy barbells, gently pets hedgehogs, and survives literally anything.
- **Powers & Mechanics:**
  - **Signature Attack — *Porkers*:** Silently hurls absurdly high-calorie **bacon sandwiches ("Porkers")** at enemies, giving them **cardiac arrest** (peak dark/grotesque comedy).
  - **Deadlift & Survival:** Silent powerhouse for lifting/throwing boulders, wrecked cars, and rude NPCs, plus surviving brutal environmental hazards.
  - **Major Plot Payoff — *Porker Grease vs. PASTE™*:** Pasterick's **PASTE™** glues reality, people, and machinery into lifeless corporate conformity. Porker grease is so ungodly slick that **PASTE™** cannot adhere to it — kept out of routine overworld puzzles and used **very sparingly** so the finale twist lands when it breaks Pasterick's ultimate **PASTE™** trap.

### Hedgehogs

- Abundant, recurring NPCs scattered everywhere across the game world — tucked into towns, routes, caves, and odd corners (including small variants such as wearing a scarf).
- Seemingly pure background charm early on, until their true significance surfaces in Act 4.

---

## Final Boss & Villains

### Pasterick — *"Paste Makes Life Better! ♥"*

![Pasterick Concept Art](../assets/concept-art/pasterick.png)

- **Public Persona:** Outwardly a cute, goofy *"Professional Paste Enthusiast"* rocking a hedgehog mullet, questionable dental hygiene, and relentlessly wholesome slogans (*"Paste Makes Life Better! ♥"*, *"Same Great Paste! Brighter Days! ♥"*). Acts like an eager, friendly sponsor early in the adventure.
- **True Nature:** The ruthless corporate-sellout face of **PASTE™** — systematically grinding both worlds' music, soul, and dimensional reality-rifts into PASTE™ for maximum profit. Serves as the **Final Boss** in **PASTE™ HQ — Building A**, though in defeat he reveals he is actually the loyal right-hand man (explaining the hedgehog mullet) to an even bigger mastermind.

### Boss Hog *(Unseen True Mastermind)*

- **Role:** Pasterick's shadowy corporate-sellout **hedgehog-monster** boss pulling every string behind **PASTE™** from the top of the org chart.
- **Presentation:** Never confronted directly — only alluded to and glimpsed as a looming silhouette in the dark at the very end of the game.

---

## Boss Concepts *(Loose Ideas — Subject to Iteration)*

### Fluffy *(Burrowen Farmers Market Guard & Bridge Mini-Boss)*

![Fluffy Concept Art](../assets/concept-art/fluffy.png)

- **Appearance & Vibe:** Massive, dead-serious anthropomorphized Bengal tiger wearing a black tactical vest with a giant **"FLUFFY"** patch.
- **Role:** First guards the **Burrowen Farmers Market** gate out of genuine concern someone will boil Korndy with butter (bypassed via a zero-effort non-produce disguise: taxi sign, rubber-duck beak, or pencil eraser). Later blocks **Burrowen Bridge** as the game's first mini-boss — his tiger instincts override his security training at the sight of 300-lb **Mr. Porky**, forcing rapid-fire **Porker Toss** to halt his charge and drop PASTE™'s **Regional Rollout & Supply Schedule**.

### Don Al Dente *(Snoutia Food-Mafia Boss)*

- **Role:** Runs **Snoutia**'s culinary crime syndicate with **Holy Macaroni** and **Evil Macaroni** as his good-cop / bad-cop enforcers, cutting shady distribution deals with **Pasterick** above a hidden **PASTE™ Refinery**.
- **Encounter:** Major Act 1 boss showdown inside his kitchen-headquarters.

### Bharat — *"High on Life"*

![Bharat Concept Art](../assets/concept-art/bharat.png)

- **Vibe:** Smokes, scary, mean — subtly wooden skin texture, glowing red eyes, sharp Victorian/mobster suit and bow tie, always clutching a lit cigar (*"Life tastes better in smoke."*).
- **Quirk:** Despite his intimidating aura, has a weird soft spot for offering hedgehogs cigars.

### Bharat Twins — *"Creepy. Grumpy. Together."*

![Bharat Twins Concept Art](../assets/concept-art/bharat-twins.png)

- **Older Twin (Olive Suit):** Strange, quiet, and deeply unsettling.
- **Younger Twin (Ornate Burgundy Vest):** Grumpy, suspicious, and constantly judging everyone.
- **Companion:** Accompanied by an unwilling hedgehog companion.

---

## Supporting Cast *(Friends or Foes — Modular)*

> *Roles, allegiances, and questlines are intentionally modular so characters can enter as allies, rivals, comic-relief detours, or mini-bosses.*

### Rob — *"Tight lines!" / "Life is better on the water"*

![Rob Concept Art](../assets/concept-art/rob.png)

- **Appearance & Vibe:** Wears an emerald velvet tuxedo and bow tie while hauling a bass. Loves fish, fancy outfits, hedgehogs, and good times.
- **Core Lore:** Rob must **always** be holding his fish — it's both his signature trait and his greatest weakness. Sometimes the fish is huge, sometimes tiny; whether it's the same fish mysteriously changing sizes is an unsolved mystery.
- **Traversal Unlock — *Rob's Fish (Gut-Steer)*:** For water traversal, Rob's fish swells up and **swallows Korndy & Mr. Porky whole**, letting them steer it like a living submarine from the inside using its guts (while Rob still refuses to let go of it on shore).

### Alexander & Brad — *"Same Chaos Different Hair"*

![Alexander & Brad Concept Art](../assets/concept-art/alexander-and-brad.png)

- **The Duo:** Chaotic *"Hedgehog Crew"* pair.
- **Alexander:** Tall, big curly hair, silly outdoor guy who plays acoustic guitar (*"Same Weird Face Always"*).
- **Brad:** Round glasses, iconic deadpan face, laid-back legend (*"Always This Face lol"*).

### Holy Macaroni & Evil Macaroni — *"Different Pasta. A Brighter World."*

![Holy Macaroni & Evil Macaroni Concept Art](../assets/concept-art/macaroni-duo.png)

- **Role:** Good-cop / bad-cop protection-racket enforcers for **Snoutia**'s food-mafia boss **Don Al Dente**.
- **Holy Macaroni:** Elbow macaroni with an angel halo — the suspiciously wholesome "good cop" who politely hugs you while shaking you down.
- **Evil Macaroni:** Elbow macaroni with devil horns and a tail — the scheming "bad cop", *"all that is dark and unseemly in the world of pasta"* (and somehow still cute).

### Llamas in Sunglasses — *"Good Vibes / High Places / Better Friends"*

![Llamas in Sunglasses Concept Art](../assets/concept-art/llamas-in-sunglasses.png)

- **The Trio:** A brown llama in pink shades and a cream llama in blue shades, decked out in rainbow tassels, rolling alongside a sunglasses-wearing hedgehog.

### Pillowhead — *"A Softer Kind of Guy"*

![Pillowhead Concept Art](../assets/concept-art/pillowhead.png)

- **Appearance & Vibe:** Orange triangular pillow head, oversized blue sweater, and one arm (*"One arm. More than enough."*). Korndy's grounded best friend since '98 — subtly, calmly jealous once **Mr. Porky** becomes Korndy's new "duo".
- **Lifestyle & Mechanics:** Loves walks, coffee, and cozy TV time with his **pink pillow girlfriend** (who lives inside his portable TV and gets confiscated by PASTE™ at the Burrowen Farmers Market) and their hedgehog. Inexplicably hauls his **teleporting porch couch** into every region of **Quilvane** (even dungeons and **Baseline™** breakrooms), serving as the game's **Rest / Heal / Save** spot and **Duo HP respawn point** — staying completely unfazed even after the Baseline™ flip.

---

## 4-Act Story Blueprint

### Act 1 — Good Vibes Gone Rot

Korndy's bright, bizarre homeland (**Quilvane**) treats everyday absurdity as totally normal until **Pasterick** rolls out **PASTE™** — a show-don't-tell product whose booth only says *"Paste Makes Life Better! ♥"* while locals casually eat it, rub it on scrapes, paint mailboxes, and spackle dimensional cracks with it, smoothing local culture into bland corporate compliance. A **Baseline™** rift tears open at the **Burrowen Farmers Market**, dropping silent, 300-lb **Mr. Porky** into town; he teams up with Korndy after they save unbothered hedgehogs together. When PASTE™'s crew confiscates **Pillowhead's TV** (pink pillow girlfriend still inside!) and **Fluffy** drops PASTE™'s **Regional Rollout & Supply Schedule** on Burrowen Bridge, the duo chases the convoy across **Burrowen**, **Bramblos**, **Urchmere**, and **Snoutia**. *(See [Act 1 Opening Blueprint](act1-opening.md).)*

### Act 2 — The Corn Spiral *(Twist #1 & Twist #2)*

Infiltrating a buried Bio-Lab in **Spindra Mesa**, Korndy uncovers his true origin: he isn't a natural citizen of **Quilvane**, but a discontinued, bio-engineered *"endless good-vibes mascot"* — explaining both his part-corn physiology and his violent popping meltdowns. Pushing on to **Nocthallow** and sealing its Rift Anchor triggers **Twist #2**: **Mr. Porky** begins violently glitching and fading, revealing he natively belongs to **Baseline™** and closing the rifts is slowly erasing him.

### Act 3 — The Harsher World Flip *(Twist #3)*

**Pasterick** drops the goofy paste-enthusiast act completely and flips the entire open-world map into **Baseline™** — a sterile, gray, darkly hilarious corporate wasteland where Quilvane's whimsical hedgehog-rooted region names are overwritten by soulless corporate zone labels (*Zone 1: Housing* through *Zone 6: Executive Annex*). Donning his tattered hooded coat, Mr. Porky leads the survival push through the rebranded zones (where only Pillowhead remains completely unfazed, sipping coffee on his couch). Every creature warps *except* the omnipresent **hedgehogs** — following the **Hedgehog Network's** clues unlocks a way to anchor Mr. Porky without losing **Quilvane**.

### Act 4 — Finale & The Shadow of Boss Hog

Crashing **PASTE™ HQ — Building A**, Korndy and Mr. Porky face **Pasterick** in a final showdown where **Porker Grease** (kept rare until the climax) breaks his ultimate **PASTE™** trap and fuses the best of both worlds so Porky can stay. In defeat, Pasterick reveals he was never the top of the org chart — merely the right-hand man to **Boss Hog**, an unseen corporate-sellout **hedgehog monster** glimpsed only as a looming shadow.

---

## World Regions & Map Progression *(Summary — See Full Blueprint)*

> *For the full 8-region open-world blueprint, field ability unlocks, corporate rebrand mapping, and Act-by-Act progression, see [World & Plot Blueprint](world-and-plot.md).*

1. **Burrowen** *(→ Zone 1: Housing)* — Starter hub anchored by **Pillowhead** & his pink pillow girlfriend.
2. **Bramblos** *(→ Zone 2: Timber Asset)* — Forest campgrounds anchored by **Alexander & Brad** (*Hedgehog Crew*).
3. **Urchmere** *(→ Zone 3: Drainage)* — Lake & coastal docks anchored by **Rob**.
4. **Snoutia** *(→ Zone 4: Commissary)* — Pasta district & food-mafia turf anchored by **Don Al Dente**, **Holy Macaroni**, & **Evil Macaroni**.
5. **Spindra Mesa** *(→ Zone 5: Logistics)* — Desert mesas & buried Bio-Lab anchored by **Llamas in Sunglasses**.
6. **Nocthallow** *(→ Zone 6: Executive Annex)* — Smoky gothic estate anchored by **Bharat & the Bharat Twins**.
7. **Baseline™ *(Act 3 — The Harsher World Flip)*** — Entire open-world map rebranded and warped into Mr. Porky's bleak corporate wasteland.
8. **PASTE™ HQ — Building A *(Act 4)*** — Endgame corporate dungeon, **Pasterick** final boss showdown, and the shadowy reveal of **Boss Hog**.

---

## Enemies & Boss Roster

> *Draft roster — ready to expand with grotesque overworld hazards, PASTE™ enforcers, Baseline™ variants, and additional Rift Guardians.*

- **PASTE™ Corporate Enforcers & Constructs:** *(TBD — mascots, paste-bots, PR goons, PASTE™ mutants)*
- **Baseline™ / Harsher World Creatures:** *(TBD)*
- **Planned / Loose Boss Encounters:**
  - **Fluffy (Mini-Boss)** (*Burrowen Bridge*)
  - **Don Al Dente** (*Snoutia*)
  - **Bharat** (*Nocthallow*)
  - **Bharat Twins** (*Nocthallow*)
  - **Modular Rivals / Mini-Bosses:** Any supporting cast member can optionally double as a comedic set-piece encounter depending on regional quest flow.
  - **Pasterick (Final Boss)** (*PASTE™ HQ — Building A*)
  - **Boss Hog (Unseen Mastermind)** — Glimpsed only in shadow; not directly fought.

---

## Field Abilities & Key Items

> *Detailed progression and backtracking gates live in [World & Plot Blueprint](world-and-plot.md).*

- **Korndy & Duo Abilities:** **Popping** (on-demand launch with short cooldown, triggered by Mr. Porky's deadpan Zippo/haymaker/magnifying-glass/butter-and-match/headphones gags — launches Mr. Porky or unbothered hedgehogs onto ledges, across gaps, or onto switches), **Corn-Silk Grapple / Weaponized Corniness** (pull switches, charm weirdos & hedgehogs), **Vibe Tuning**.
- **Mr. Porky Abilities:** **Porker Toss** (cardiac-arrest bacon sandwiches; Porker grease reserved sparingly for the finale payoff), **Deadlift** (freeform carry-and-toss for wrecked booths, boulders, wrecked cars, rude NPCs).
- **Traversal Unlocks & Key Items:** **Rob's Fish (Gut-Steer)**, **Llama Strut**, Rift Anchors, Lost Amps, PASTE™ Regional Rollout & Supply Schedule, Hedgehog Network clues.

---

## GBC Technical & Art Notes

- **Display Resolution:** `160 × 144` pixels (20 × 18 tiles at 8×8 px per tile)
- **Character Sprites:** `16 × 16` pixel metasprites (composed of 8×8 or 8×16 hardware OAM sprites)
- **Color Palettes:** GBC 4-color palettes (3 visible colors + transparency for sprites; 4 colors for background tiles)
- **Existing Concept Art & Turnarounds:** Character concept art sheets are available in `../assets/concept-art/` for **Korndy**, **Mr. Porky**, **Pasterick**, **Fluffy**, **Bharat**, **Bharat Twins**, **Rob**, **Alexander & Brad**, **Holy Macaroni & Evil Macaroni**, **Llamas in Sunglasses**, and **Pillowhead** (plus `box-art-and-cartridge.png`).
- **Cartridge Architecture:** MBC5 ROM banking for large open-world maps/dialogue/music, plus battery-backed SRAM for save files
- **Audio / Music Notes:** *(TBD — GBC 4-channel chiptune arrangement for original heavy-metal riffs & Quilvane / Baseline™ themes)*
