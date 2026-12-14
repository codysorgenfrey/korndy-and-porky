# *(Game Title TBD)* — Korndy & Mr. Porky

> **Status:** Story Bible & Game Design Foundation *(Game Title TBD)*

## Overview

- **Game Title:** *(TBD)*
- **World Name:** **Quilvane** *(flipped into **Baseline™** in Act 3)*
- **Platform:** Game Boy Color (`.gbc`)
- **Toolchain:** GBDK-2020 (C)
- **Hardware Target:** Emulators and real Game Boy Color hardware (flashcart-ready, MBC5 ROM/RAM banking, SRAM battery-backed saves)

---

## Core Design Pillars

1. **Sprawling Open-World Exploration:** Inspired by *Pokémon Sapphire* — interconnected towns, routes, dungeons, hidden secrets, ability-gated backtracking, and a long-form campaign targeting a **10–15+ hour blind playthrough** without guides or cheats.
2. **No Monster-Catching or Turn-Based Battling:** Intentionally avoids Pokémon-style creature collection and menu-driven turn-based combat.
3. **Hybrid Gameplay:** Overworld exploration, quests, environmental puzzles, swappable/combined field abilities (Korndy's music/moods & Mr. Porky's silent superhuman strength), dark-comedy NPC encounters, and memorable set-piece boss showdowns.
4. **Tone:** Pure comedy — funny, dark, and grotesque humor (inspired by *High on Life*), backed by genuinely wild, high-stakes plot twists.

---

## Main Characters

### Korndy — *"Cody, but corn."*

![Korndy Concept Art](../assets/concept-art/korndy.png)

- **Appearance:** Bright yellow, part-human, part-corn. Blonde spiky hair topped with a corn cob and silk, yellow corn-kernel body/suit, white sneakers. Carries a black Explorer-style electric guitar and oversized headphones.
- **Personality:** Flamboyant, bouncy, aggressively cheerful, and obsessed with loud music and heavy metal (*"Music Makes Life Korny"*). Swings wildly between blindingly sunny good vibes and an unhinged heavy-metal meltdown — then snaps right back to cheerful like nothing happened.
- **Powers & Mechanics:**
  - **Sunny Side *(Weaponized Corniness)*:** Blinding positivity, terrible corn puns, corn-silk/husk tricks (grappling, pulling switches), and charming weird NPCs & hedgehogs.
  - **Dark Side — *POPPED MODE*:** Timed/cooldown utility "super power": when stressed, hyped, or pissed, his internal kernels overheat and he violently **POPS** into a screeching, headbanging heavy-metal maniac — letting him **launch Mr. Porky** (or other things like completely unbothered hedgehog NPCs) onto hard-to-reach ledges, across gaps, or onto distant switches before cooling right back down to cheerful Korndy.
- **Backstory:** *(See Act 2 — bio-engineered as a discontinued "endless good-vibes mascot.")*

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

- **Appearance & Vibe:** Orange triangular pillow head, oversized blue sweater, and one arm (*"One arm. More than enough."*).
- **Lifestyle:** Loves walks, coffee, and cozy TV time with his pink pillow girlfriend and their hedgehog — completely unfazed even when **Quilvane** gets flipped into **Baseline™**.

---

## 4-Act Story Blueprint

### Act 1 — Good Vibes Gone Rot

Korndy's bright, bizarre homeland (**Quilvane**) treats everyday absurdity as totally normal until **PASTE™** begins smoothing local culture into bland corporate compliance while cheerful sponsor **Pasterick** plasters wholesome paste ads everywhere. A dimensional rift from a bleak, sterile reality (**Baseline™ / The Harsher World**) opens near **Burrowen**, dropping silent, 300-lb **Mr. Porky** into town. Korndy is the only one not terrified of him, and Porky teams up with Korndy after watching him protect a hedgehog. Sparked by a personal PASTE™ rollout incident, the duo traces the PASTE™ supply chain across **Burrowen**, **Bramblos**, **Urchmere**, and **Snoutia**.

### Act 2 — The Corn Spiral *(Twist #1 & Twist #2)*

Infiltrating a buried Bio-Lab in **Spindra Mesa**, Korndy uncovers his true origin: he isn't a natural citizen of **Quilvane**, but a discontinued, bio-engineered *"endless good-vibes mascot"* — explaining both his part-corn physiology and his violent **POPPED MODE** meltdowns. Pushing on to **Nocthallow** and sealing its Rift Anchor triggers **Twist #2**: **Mr. Porky** begins violently glitching and fading, revealing he natively belongs to **Baseline™** and closing the rifts is slowly erasing him.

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
  - **Don Al Dente** (*Snoutia*)
  - **Bharat** (*Nocthallow*)
  - **Bharat Twins** (*Nocthallow*)
  - **Modular Rivals / Mini-Bosses:** Any supporting cast member can optionally double as a comedic set-piece encounter depending on regional quest flow.
  - **Pasterick (Final Boss)** (*PASTE™ HQ — Building A*)
  - **Boss Hog (Unseen Mastermind)** — Glimpsed only in shadow; not directly fought.

---

## Field Abilities & Key Items

> *Detailed progression and backtracking gates live in [World & Plot Blueprint](world-and-plot.md).*

- **Korndy Abilities:** **POPPED MODE** (timed/cooldown utility launch — launches Mr. Porky or unbothered hedgehogs onto ledges, across gaps, or onto switches), **Corn-Silk Grapple / Weaponized Corniness** (pull switches, charm weirdos & hedgehogs), **Vibe Tuning**.
- **Mr. Porky Abilities:** **Porker Toss** (cardiac-arrest bacon sandwiches; Porker grease reserved sparingly for the finale payoff), **Deadlift** (boulders, wrecked cars, rude NPCs).
- **Traversal Unlocks & Key Items:** **Rob's Fish (Gut-Steer)**, **Llama Strut**, Rift Anchors, Lost Amps, Hedgehog Network clues.

---

## GBC Technical & Art Notes

- **Display Resolution:** `160 × 144` pixels (20 × 18 tiles at 8×8 px per tile)
- **Character Sprites:** `16 × 16` pixel metasprites (composed of 8×8 or 8×16 hardware OAM sprites)
- **Color Palettes:** GBC 4-color palettes (3 visible colors + transparency for sprites; 4 colors for background tiles)
- **Existing Concept Art & Turnarounds:** Character concept art sheets are available in `../assets/concept-art/` for **Korndy**, **Mr. Porky**, **Pasterick**, **Bharat**, **Bharat Twins**, **Rob**, **Alexander & Brad**, **Holy Macaroni & Evil Macaroni**, **Llamas in Sunglasses**, and **Pillowhead**.
- **Cartridge Architecture:** MBC5 ROM banking for large open-world maps/dialogue/music, plus battery-backed SRAM for save files
- **Audio / Music Notes:** *(TBD — GBC 4-channel chiptune arrangement for original heavy-metal riffs & Quilvane / Baseline™ themes)*
