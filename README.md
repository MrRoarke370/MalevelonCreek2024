# MalevelonCreek2024

**Author:** MrRoarke370  
**Version:** 2.5.0  
**Mod ID:** `mrroarke370.malevelon-creek-2024`  
**Built For:** HellForge 0.5.0-beta (`2436b97`) / HELLDIVERS 2 build `25480438` (SDK 20)

Recreate the authentic conditions of the infamous Battle for Malevelon Creek from **February 8 through April 1, 2024 (Patch `1.000.104`)**—stopping strictly before the April 2, 2024 counterattack and all subsequent content updates.

> *"Remember the Creek!"*  
> *"Malevelon Creek broke before the Helldivers did!"*  
> *"Spill oil!"*  
> *"For Super Earth! Hold the line!"*  
> *"Space Vietnam — When the trees start speaking binary!"*  
> *"I've spent too much damn time in Space Vietnam, I'm now afraid of bushes and toasters."*  
> *"Creek Crawlers"*  
> *"I didn't fight at Malevelon Creek... I survived it."*  
> *"Joel, why don't ya just liberate it?"*  
> *"Clankers!"*

---

## Scenario & Campaign Setup

* **Target Planet:** Malevelon Creek (Planet Index `196`, Severin Sector) under Automaton occupation.
* **Strict Historical Cutoff (Feb 8 – Apr 1, 2024 / Patch `1.000.104`):** Enforces exact launch-era through March 28, 2024 rules—no post-April 1 Warbonds, weapons, stratagems, boosters, armor kits, enemies, or post-April 1 mission types.
* **Custom Galactic War Script (`campaign/war-script.json`):** Adds the *Liberation of Malevelon Creek* Major Order (`35` Medal reward) and Severin Sector dispatches warning of heavy Automaton resistance and frequent Ion Storms.

---

## Mod Features & Functions (v2.5.0)

### 1. Pre-April 2 Automaton Enemy Roster (`src/creek_roster.c`)
Preloads baseline early-2024 Automaton units via a dedicated `HF_ENEMY_ALWAYS_LOADED` group and replaces post-April 1 units via `add_enemy_swap`:
* **Barrager Tank** -> **Shredder Tank**
* **War Strider** -> **Shredder Tank**
* **Gunship** -> **Brawler** *(Gunships debuted April 2, 2024)*
* **Reinforced Scout Strider** -> **Scout Strider**
* **Conflagration Devastator** -> **Brawler**
* **Pyro Trooper** -> **Brawler**

### 2. Enemy Director & Patrol Cadence (`src/creek_director.c`)
Tunes `DifficultySettings` across difficulties 1–10 (and re-applies live on `HF_EVENT_ENTITIES_READY`) to match launch-era patrol pressure while disabling post-April 1 traveller spawns:
* **Roaming Patrol Intervals:** Reduced to `52.0s` on difficulties 7–10 (scaled `75.0s - 2.5s * level` on lower difficulties).
* **Active Automaton Patrol Cap:** Raised to `48` on difficulties 7–10 (`24 + 2 * level` on difficulties 1–6).
* **Traveller Cap:** Set to `0` (`traveller_cap = 0`) to prevent post-April 1 aerial/strider travellers.

### 3. Launch-Era Automaton Weapon Lethality (`src/creek_damage.c`)
Adjusts `DamageInfo` rows to restore pre-nerf Automaton firepower and flinch impact (without altering player stratagem cooldowns, call-in times, or stratagem slots):
* **Rocket Devastators:** `175` standard damage, `175` durable damage, and `45` stagger force.
* **Heavy Devastators & Medium Automaton Projectiles:** `48` standard damage and `28` stagger force.
* **Basic Automaton Troopers & Raiders:** `35` standard damage and `18` stagger force.

### 4. Patch `1.000.104` (Pre-April 2) Player Weapon Balance (`src/creek_weapons.c`)
Reverts player weapons to their pre-April 2, 2024 stats (re-applied live via `set_live` at `HF_EVENT_ENTITIES_READY`) before Patch `1.000.200` and the 60-day buff patches:
* **AR-23 Liberator / Carbine / StA-52 / M-105 Stalwart:** `55` standard damage (`11` durable), `10` stagger.
* **AR-23P Liberator Penetrator:** `45` standard damage (`9` durable), `10` stagger.
* **AR-23C Liberator Concussive:** `55` standard damage (`11` durable), `35` stagger.
* **JAR-5 Dominator:** `200` standard damage (`50` durable), `25` stagger *(pre-April 2 buff)*.
* **SG-8S Slugger:** `280` standard damage (`70` durable), `45` stagger *(pre-April 2 nerf)*.
* **R-63 Diligence & R-63CS Counter Sniper:** `112` and `128` standard damage *(pre-April 2 buff)*.
* **APW-1 Anti-Materiel Rifle:** `450` standard damage (`135` durable) *(pre-April 2 +30% buff)*.
* **LAS-16 Sickle:** `55` standard damage (`5` durable).
* **LAS-99 Quasar Cannon:** `5.0s` base cooldown (`10s` cycle time from its March 28, 2024 release).

### 5. Classic Feb–Apr 1, 2024 Operations Only (`src/creek_missions.c`)
Hooks `CollectOperationsForDifficulty` to restrict the Galactic War table strictly to launch-era open-terrain Automaton operations (`rows 0–3`, with automatic fallback to `rows 0` or `3` on high difficulties so post-April 1 operation rows never leak), suppressing post-April 1 mission types:
* **Suppressed Post-April 1 Operations:** Colony/City operations, *Evacuate High-Value Assets*, *Eliminate Automaton Factory Strider*, *Destroy Command Bunkers*, *Commando Operations* (*Acquire Evidence*, *Extract Intel*, *Secure Black Box*), Industrial & Lava Biome missions (*Rapid Acquisition*, *Confiscate Assets*, *Seize Industrial Complex*, *Bio-Processors*), and *Cyberstan Megafactory* missions.

### 6. Era-Locked Arsenal, Warbonds, Boosters & Armor (`src/creek_arsenal.c`)
Enforces Feb 8 – Apr 1, 2024 equipment rules (*Helldivers Mobilize!*, *Steeled Veterans*, *Cutting Edge*, *EXO-45 Patriot*, *MG-206 HMG*, and *LAS-99 Quasar Cannon*; excludes *Democratic Detonation* and all later updates):
* **Stratagems (`StratagemSettings.loadout_weight` & `SetStratagemCardEnabled`):** Sets `loadout_weight = 5` (exceeding the loadout's maximum capacity of `4`) and greys out post-April 1 stratagems so post-April 1 vehicles, tanks, exosuits, and stratagems cannot be slotted into a loadout.
* **Boosters (`SetStratagemCardEnabled`):** Disables post-April 1 boosters (`9..20`), leaving only the **8** pre-April 1 boosters (*Vitality Enhancement*, *Stamina Enhancement*, *Muscle Enhancement*, *UAV Recon*, *Hellpod Space Optimization*, *Increased Reinforcement Budget*, *Flexible Reinforcement Budget*, and *Localization Confusion*) selectable.
* **Weapons & Throwables (`BuildArmoryList` & `hf_global_Armory`):** Filters both the armory builder and live `hf_global_Armory` table to Feb–Apr 1, 2024 primaries, secondaries, and grenades.
* **Armor, Helmets & Capes (`SetArmorKit` / `SetHelmetKit` / `SetCapeKit`):** Clamps any post-April 1 armor, helmet, or cape selection back to launch-era **B-01 Tactical** kits when equipped.

---

## Mod Safety & Compliance

This mod adheres strictly to HellForge's official community safety rules:
* **No Scripts or Security Changes:** Contains zero PowerShell (`.ps1`), `.bat`, or `.cmd` scripts and never requires Command Prompt, `-ExecutionPolicy Bypass`, or Windows security modifications.
* **Does Not Touch `app\` or `game\`:** Installs solely via HellForge's **Add mods...** importer into `mods/` and applies all changes cleanly in memory at runtime through official SDK 20 APIs (`add_enemy`, `add_enemy_swap`, `set_field`, `set_live`, and `HF_HOOK`).
* **Self-Contained & Open Source:** Release archives ship only this mod's own prebuilt files (`malevelon_creek_2024.dll`, `hellforge-mod.json`, `README.md`, `LICENSE`, and optional `campaign/war-script.json`)—never bundling HellForge binaries or SDK files—with full C source code publicly auditable in this repository.

---

## Installation & Usage

1. **One-Click Import:**
   * Download `MalevelonCreek2024_2.5.0.zip` from the repository releases.
   * Open HellForge -> **03 MODS**, click **Add mods...**, and select `MalevelonCreek2024_2.5.0.zip`.
   * Under **03 MODS -> GAMEPLAY** (the top section for synced gameplay mods, above **CLIENT ONLY**), toggle on **Battle for Malevelon Creek (Feb-Apr 1, 2024)**.
   * *(Note: Do not keep both an unpacked folder and a `.zip` copy of this mod in `HellForge/mods/` at the same time, or HellForge will skip both due to duplicate mod IDs.)*
2. **Reset F8 Editor Overrides & Restart (Required if You Use F8 Editor):**
   * Because HellForge's built-in **F8 Editor** (`hellforge.editor`) applies saved personal tweaks *after* regular mods, any active F8 edits can conflict with this mod's Patch `1.000.104` weapon, patrol, and damage values.
   * Launch the game, stand on your Super Destroyer's bridge, press **`F8`** to open the F8 Editor, and click **Reset All** to restore all game values to default and clear saved F8 overrides.
   * **Exit and restart the game** completely after resetting—restarting allows `MalevelonCreek2024` to re-apply its historical Patch `1.000.104` values cleanly over the reset defaults.
3. **Activate the Historical Campaign (Optional — Galactic War Map & Briefings Only):**
   * *Note: This step only configures the Galactic War map and Super Destroyer UI. All April 1, 2024 enemy swaps, mission locks, arsenal locks, patrol cadences, and weapon tuning from Step 1 still apply to Automaton missions even if you skip this.*
   * **Extract `war-script.json`:** `Add mods...` does not copy campaign scripts automatically. Double-click `MalevelonCreek2024_2.5.0.zip` in File Explorer, open the `campaign/` folder inside it, and copy `war-script.json` into your root `HellForge/` directory (next to `HellForge.exe`). This displays the *Liberation of Malevelon Creek* Major Order (`35` Medal reward) and Severin Sector Alert dispatch on your ship's Galactic War terminal.
   * **Configure Malevelon Creek & Disable Modern Subfactions/SEAF:** In HellForge -> **04 GALACTIC WAR**, uncheck **Subfactions** (so modern subfactions such as *The Jet Brigade* do not appear) and uncheck **SEAF** (so 2025+ SEAF troopers do not spawn), then under **Custom Planets** set **Planet `196` (Malevelon Creek)** to **Automaton** control so Malevelon Creek is active and selectable on the war map.
4. **Co-op Multiplayer:**
   * Because `"gameplay": true` is enabled in `hellforge-mod.json`, friends joining your lobby must have the same mod enabled (or accept HellForge's in-game **GET IT** / mod-sync prompt).
5. **Verify:**
   * After launching a session, check `HellForge/logs/mod-mrroarke370.malevelon-creek-2024.log` to confirm `Malevelon Creek 2024 v2.5.0 (Patch 1.000.104) active.`

---

## Repository Structure

* `hellforge-mod.json` — Mod manifest (`mrroarke370.malevelon-creek-2024`, v2.5.0, SDK 20)
* `CMakeLists.txt` — CMake build configuration
* `src/creek_tuning.h` — Shared function declarations
* `src/main.c` — Mod entry point, initialization, and `HF_EVENT_ENTITIES_READY` live-override hook
* `src/creek_roster.c` — Pre-April 2 Automaton enemy unit swap & preload rules
* `src/creek_director.c` — Launch-era patrol cadence and traveller cap overrides
* `src/creek_damage.c` — Launch-era Automaton projectile and stagger tuning
* `src/creek_weapons.c` — Patch `1.000.104` (pre-April 2) player weapon damage & cooldown stats
* `src/creek_missions.c` — Post-April 1 operation blocker (`CollectOperationsForDifficulty`)
* `src/creek_arsenal.c` — Feb 8 – Apr 1, 2024 stratagem, booster, weapon, and armor allowlists
* `campaign/war-script.json` — Optional Galactic War Major Order and Severin Sector dispatches
