# Korndy & Mr. Porky: The Harsher Harvest

> **Status:** Working Title — Story Bible & Game Design Foundation

## Overview

- **Working Title:** *Korndy & Mr. Porky: The Harsher Harvest*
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

- **Appearance:** Part human, part corn. Blonde spiky hair topped with a corn cob and silk, yellow corn-kernel body/suit, white sneakers. Carries a black KoЯn Explorer-style guitar and wears KoЯn headphones.
- **Personality:** Loves KoЯn and music (*"Music Makes Life Korny"*), constantly jumping around, spreads good vibes, flamboyant, and somewhat bipolar — swinging sharply between euphoric chill vibes and unhinged **Korn Mode**.
- **Role in Gameplay:** Drives social/musical interactions, sound-based puzzles, and mood-switched field abilities.
- **Backstory:** *(To be expanded — see Act 2 for core origin twist.)*

### Mr. Porky — *"BUFF. STOIC. SURVIVES."*

![Mr. Porky Concept Art](../assets/concept-art/mr-porky.png)

- **Appearance:** Absurdly jacked humanoid pig wearing dark olive cargo joggers (and a tattered hooded coat in **The Harsher World**).
- **Personality:** Completely stoic — never shows any emotion and never speaks (`...`). Eats meat/ribs, deadlifts heavy barbells, gently pets hedgehogs, and survives literally anything.
- **Role in Gameplay:** Silent powerhouse for heavy lifting, obstacle smashing, environmental survival, and deadpan physical comedy.

### Hedgehogs

- Abundant, recurring NPCs scattered everywhere across the game world — tucked into towns, routes, caves, and odd corners (including small variants such as wearing a scarf).
- Seemingly pure background charm early on, until their true significance surfaces in Act 4.

---

## 4-Act Story Blueprint

### Act 1 — Good Vibes Gone Rot

Korndy's bright, bizarre homeland (**The Coblands**) begins glitching as **Husk Corp** drains music and vibes from the land. Dimensional rifts from a bleak, ruined reality (**The Harsher World**) warp towns and unleash grotesque enemies across the map. Korndy teams up with silent drifter **Mr. Porky** to track down **6–8 Rift Anchors / Lost Amps** spread across distinct open-world regions.

### Act 2 — The Corn Spiral *(Twist #1)*

Infiltrating a Husk Corp facility, Korndy uncovers his true origin: he was bio-engineered as an *"endless good-vibes mascot"* — explaining both his part-corn physiology and his extreme mood swings. Worse, the dimensional rifts are not industrial accidents: someone is deliberately merging both worlds.

### Act 3 — The Harsher World *(Twists #2 & #3)*

Sealing the rifts begins healing The Coblands, but **Mr. Porky** starts fading and glitching out — revealing he natively belongs to **The Harsher World**. Before Korndy can react, the true mastermind — a burned-out, twisted prototype / alternate Korndy — flips the entire open-world map into **The Harsher World**, a brutal, darkly hilarious Dark World version of every region. Donning his tattered hooded coat, Mr. Porky leads the survival push through the ruined overworld.

### Act 4 — The Hedgehog Conspiracy & Finale

Amid the chaos, Korndy and Mr. Porky notice that the omnipresent **hedgehogs** are the only creatures completely unchanged across both realities. Following the hedgehogs' hidden clues scattered across the map unlocks a way to fuse the best of both worlds — saving Mr. Porky without losing The Coblands — before crashing the villain's fortress for an absurd finale.

---

## World Regions & Map Progression

> *Placeholder — ready to expand with region names, biomes, Coblands vs. Harsher World counterparts, town hubs, Rift Anchor / Lost Amp locations, and backtracking gates.*

- **Region 1:** *(TBD — Starting Town & Opening Route)*
- **Region 2:** *(TBD)*
- **Region 3:** *(TBD)*
- **Region 4:** *(TBD)*
- **Region 5:** *(TBD)*
- **Region 6:** *(TBD)*
- **Region 7–8 (Optional / Endgame):** *(TBD — Husk Corp Facility & Villain Fortress)*

---

## Enemies & Boss Roster

> *Placeholder — ready to expand with grotesque overworld hazards, Husk Corp enforcers, Harsher World variants, and set-piece boss encounters.*

- **Husk Corp Personnel & Constructs:** *(TBD)*
- **Harsher World Creatures:** *(TBD)*
- **Set-Piece Bosses (6–8 Rift Guardians + Endgame):** *(TBD)*

---

## Field Abilities & Key Items

> *Placeholder — ready to expand with progression unlocks, puzzle mechanics, and backtracking keys.*

- **Korndy Abilities (Music & Moods):** *(TBD — e.g., Chill Vibes, Korn Mode, Guitar Riffs, Lost Amps)*
- **Mr. Porky Abilities (Silent Strength & Survival):** *(TBD — e.g., Barbell/Boulder Lift, Smash, Harsher World Endurance)*
- **Key Items & Collectibles:** *(TBD — Rift Anchors, Lost Amps, Hedgehog Clues)*

---

## GBC Technical & Art Notes

- **Display Resolution:** `160 × 144` pixels (20 × 18 tiles at 8×8 px per tile)
- **Character Sprites:** `16 × 16` pixel metasprites (composed of 8×8 or 8×16 hardware OAM sprites)
- **Color Palettes:** GBC 4-color palettes (3 visible colors + transparency for sprites; 4 colors for background tiles)
- **Existing Concept Art & Turnarounds:** Front, side, and back turnaround concept art is already available for both **Korndy** (`../assets/concept-art/korndy.png`) and **Mr. Porky** (`../assets/concept-art/mr-porky.png`)
- **Cartridge Architecture:** MBC5 ROM banking for large open-world maps/dialogue/music, plus battery-backed SRAM for save files
- **Audio / Music Notes:** *(TBD — GBC 4-channel chiptune arrangement for KoЯn-inspired riffs & Coblands/Harsher World themes)*
