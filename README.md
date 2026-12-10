# MalevelonCreek2024

**Author:** MrRoarke370  
**Version:** 2.7.0  
**Mod ID:** `mrroarke370.malevelon-creek-2024`  
**Built For:** HellForge 0.5.0-beta (`2436b97`) / HELLDIVERS 2 build `25480438` (SDK 20)

Recreate the authentic conditions of the infamous Battle for Malevelon Creek from **February 8 through April 1, 2024 (Patches `1.000.100`–`1.000.104`)**—stopping strictly before the April 2, 2024 counterattack and all subsequent content updates.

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
* **Historical Target Era (Feb 8 – Apr 1, 2024 / Patches `1.000.100`–`1.000.104`):** Tunes Automaton enemy rosters, infinite Rocket Devastator ammo, patrol pressure, Automaton projectile & multi-limb blast lethality, `2.0x` player headshot lethality, early-2024 player armor baseline, March 2024 player weapon stats, boosters, Armory weapons/grenades, and an in-game **`CREEK-ERA (FEB-APR 1, 2024)`** stratagem section to match launch day through March 28, 2024.
* **Custom Galactic War Script (`campaign/war-script.json`):** Adds the *Liberation of Malevelon Creek* Major Order (`35` Medal reward) and Severin Sector dispatches warning of heavy Automaton resistance and frequent Ion Storms.

---

## Current HellForge SDK Limitations (v2.7.0)

While **v2.7.0** adds an in-game **`CREEK-ERA (FEB-APR 1, 2024)`** custom stratagem category at the bottom of the Hellpod Stratagem Picker so every player can easily find and pick all **50** authentic Creek-era stratagems, we have reached the current technical boundaries of **HellForge SDK 20** for hiding vanilla UI entries:
* **Post-April 1 Stratagems in Default Categories:** Vehicles (FRVs), Tanks, post-April 1 Exosuits, and newer stratagems remain visible in the default upper categories of the Hellpod Stratagem Picker because SDK 20 does not currently expose a hook to remove vanilla entries from the stratagem picker grid when HellForge's profile unlock is active. Use the dedicated **`CREEK-ERA (FEB-APR 1, 2024)`** section at the bottom of the picker for guaranteed era-accurate loadouts.
* **Post-April 1 Armor, Helmets & Capes:** Newer armor sets remain selectable in the Armory because SDK 20 does not yet map the Armory's armor/helmet/cape UI list builder.
* **Post-April 1 Mission & Map Variants:** Newer Automaton mission types and city/colony map variants may still appear on the war table because SDK 20 does not yet expose individual mission-row filtering without affecting faction selection.

**For the most authentic Creek experience, pick your stratagems from the in-game `CREEK-ERA (FEB-APR 1, 2024)` section and self-select Feb 8 – Apr 1, 2024 armor and classic open-terrain operations.** If HellForge expands its SDK capabilities in these areas in the future, this mod will be updated to refine the early-2024 experience further.

---

## Mod Features & Functions (v2.7.0)

### 1. Pre-April 2 Automaton Enemy Roster & Infinite Rocket Devastator Ammo (`src/creek_roster.c`)
Preloads baseline early-2024 Automaton units via a dedicated `HF_ENEMY_ALWAYS_LOADED` group, replaces post-April 1 units via `add_enemy_swap`, and restores unending Rocket Devastator volleys:
* **Infinite Rocket Devastator Ammo:** Restores launch-era unending rocket salvos from Rocket Devastators.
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
* **Note:** The Patch 1.000.104 patrol cadence and enemy-count changes target Automatons only; Terminid and Illuminate patrols are not affected.

### 3. Launch-Era Automaton Weapon Lethality, 2.0x Headshots & Early-2024 Armor (`src/creek_damage.c`)
Adjusts `DamageInfo` rows and live damage hooks to restore pre-nerf Automaton firepower, flinch impact, headshot lethality, and early-2024 player armor mitigation (without altering player stratagem cooldowns, call-in times, or stratagem slots):
* **2.0x Player Headshot Lethality:** Restores launch-era 200% headshot damage against Helldivers (before the September 2024 150% change).
* **Early-2024 Armor & Multi-Limb Rocket Blast Lethality:** Reverts player armor protection to the early-2024 baseline and restores pre-April 2 multi-limb explosion splash lethality on Automaton rockets.
* **Rocket Devastators:** `175` standard damage, `175` durable damage, and `45` stagger force.
* **Heavy Devastators & Medium Automaton Projectiles:** `48` standard damage and `28` stagger force.
* **Basic Automaton Troopers & Raiders:** `35` standard damage and `18` stagger force.
### 4. Expanded March 2024 (`1.000.100`–`1.000.104`) Player Weapon Balance (`src/creek_weapons.c`)
Reverts player weapons to their exact **March 6 – April 1, 2024** stats (re-applied live via `set_live` at `HF_EVENT_ENTITIES_READY`) before Patch `1.000.200` and the 60-day buff patches:
* **Carried over from v2.6.0:**
  * **RS-422 Railgun:** Post-March 6 Safe-mode armor penetration nerf & Unsafe charge scaling.
  * **SG-225 Breaker:** `13`-round magazine and `55` recoil.
  * **FLAM-40 Flamethrower:** `+50%` DPS buff.
  * **LAS-98 Laser Cannon:** Heavy armor penetration (`AP 4`) and increased durable damage.
  * **SG-8 Punisher:** `405` damage and `60` total ammo capacity.
  * **SG-225SP Breaker Spray&Pray:** Light armor penetration (`AP 2`) and `330` RPM fire rate.
  * **LAS-99 Quasar Cannon:** `5.0s` recharge cooldown (`10s` cycle time from its March 28, 2024 release).
* **New for v2.7.0:**
  * **R-63CS Diligence Counter Sniper:** Light Armor Penetration (`AP 2`) and `128` damage.
  * **PLAS-1 Scorcher:** `15`-round magazine and `250` RPM fire rate.
  * **SG-8S Slugger:** `280` damage (`70` durable) with pre-April 2 high stagger (`45`) and demolition force (`30`).
  * **APW-1 Anti-Materiel Rifle:** `450` damage (`135` durable) *(pre-April 2 +30% buff)*.
  * **JAR-5 Dominator:** `200` damage (`50` durable) and `25` stagger *(pre-April 2 buff)*.
  * **AR-23 Liberator / Carbine / StA-52 / M-105 Stalwart:** `55` standard damage (`11` durable), `10` stagger.
  * **AR-23P Liberator Penetrator:** `45` standard damage (`9` durable), `10` stagger.
  * **AR-23C Liberator Concussive:** `55` standard damage (`11` durable), `35` stagger.
  * **R-63 Diligence:** `112` standard damage.
  * **LAS-16 Sickle:** `55` standard damage (`5` durable).
* **Note:** The Patch 1.000.104 weapon balance built into the mod, along with era-locked boosters, Armory filters, and the `CREEK-ERA (FEB-APR 1, 2024)` stratagem section, apply across all bot, bug, and squid planets and missions whenever the mod is toggled ON in HellForge (03 MODS).

### 5. In-Game `CREEK-ERA (FEB-APR 1, 2024)` Stratagem Section, Boosters & Armory (`src/creek_arsenal.c`)
Provides an in-game loadout section for all 50 Creek-era stratagems and restricts selectable boosters and Armory weapons/grenades to items released on or before **April 1, 2024** (*Helldivers Mobilize!*, *Steeled Veterans*, and *Cutting Edge*; excludes *Democratic Detonation* and later updates):
* **In-Game `CREEK-ERA (FEB-APR 1, 2024)` Stratagem Section (`add_stratagem_category` & `add_stratagem`):** Registers a dedicated **`CREEK-ERA (FEB-APR 1, 2024)`** category at the bottom of the Hellpod stratagem loadout screen containing all **50** authentic stratagems from launch through March 28, 2024 (including the Patriot Exosuit, Quasar Cannon, and Heavy Machine Gun) so every player can find and pick era-accurate stratagems right in-game.
* **Boosters (`SetStratagemCardEnabled`):** Disables post-April 1 boosters (`9..20`), leaving only the **8** pre-April 1 boosters (*Vitality Enhancement*, *Stamina Enhancement*, *Muscle Enhancement*, *UAV Recon*, *Hellpod Space Optimization*, *Increased Reinforcement Budget*, *Flexible Reinforcement Budget*, and *Localization Confusion*) selectable.
* **Weapons & Throwables (`BuildArmoryList` & `hf_global_Armory`):** Filters both the armory builder and live `hf_global_Armory` table to Feb–Apr 1, 2024 primaries, secondaries, and grenades.

### 6. Native Automaton Planet Operations (`src/creek_missions.c`)
Preserves the game's native Automaton mission generation on Malevelon Creek so all generated operations remain 100% Automaton forces.

---

## Mod Safety & Compliance

This mod adheres strictly to HellForge's official community safety rules:
* **No Scripts or Security Changes:** Contains zero PowerShell (`.ps1`), `.bat`, or `.cmd` scripts and never requires Command Prompt, `-ExecutionPolicy Bypass`, or Windows security modifications.
* **Does Not Touch `app\` or `game\`:** Installs solely via HellForge's **Add mods...** importer into `mods/` and applies all changes cleanly in memory at runtime through official SDK 20 APIs (`add_enemy`, `add_enemy_swap`, `add_stratagem_category`, `add_stratagem`, `set_field`, `set_live`, and `HF_HOOK`).
* **Self-Contained & Open Source:** Release archives ship only this mod's own prebuilt files (`malevelon_creek_2024.dll`, `hellforge-mod.json`, `README.md`, `LICENSE`, and optional `campaign/war-script.json`)—never bundling HellForge binaries or SDK files—with full C source code publicly auditable in this repository.
---

## Installation & Usage

1. **One-Click Import:**
   * Download `MalevelonCreek2024_2.7.0.zip` from the repository releases.
   * Open HellForge -> **03 MODS**, click **Add mods...**, and select `MalevelonCreek2024_2.7.0.zip`.
   * Under **03 MODS -> GAMEPLAY** (the top section for synced gameplay mods, above **CLIENT ONLY**), toggle on **Battle for Malevelon Creek (Feb-Apr 1, 2024)**.
   * *(Note: Do not keep both an unpacked folder and a `.zip` copy of this mod in `HellForge/mods/` at the same time, or HellForge will skip both due to duplicate mod IDs.)*
2. **Reset F8 Editor Overrides & Restart (Required if You Use F8 Editor):**
   * Because HellForge's built-in **F8 Editor** (`hellforge.editor`) applies saved personal tweaks *after* regular mods, any active F8 edits can conflict with this mod's Patch `1.000.104` weapon, patrol, and damage values.
   * Launch the game, stand on your Super Destroyer's bridge, press **`F8`** to open the F8 Editor, and click **Reset All** to restore all game values to default and clear saved F8 overrides.
   * **Exit and restart the game** completely after resetting—restarting allows `MalevelonCreek2024` to re-apply its historical Patch `1.000.104` values cleanly over the reset defaults.
3. **Activate the Historical Campaign (Optional — Galactic War Map & Briefings Only):**
   * *Note: This step only configures the Galactic War map and Super Destroyer UI. All April 1, 2024 enemy swaps, booster/weapon locks, patrol cadences, lethality multipliers, and weapon tuning from Step 1 still apply to Automaton missions even if you skip this.*
   * **Extract `war-script.json`:** `Add mods...` does not copy campaign scripts automatically. Double-click `MalevelonCreek2024_2.7.0.zip` in File Explorer, open the `campaign/` folder inside it, and copy `war-script.json` into your root `HellForge/` directory (next to `HellForge.exe`). This displays the *Liberation of Malevelon Creek* Major Order (`35` Medal reward) and Severin Sector Alert dispatch on your ship's Galactic War terminal.
   * **Configure Malevelon Creek & Disable Modern Subfactions/SEAF:** In HellForge -> **04 GALACTIC WAR**, uncheck **Subfactions** (so modern subfactions such as *The Jet Brigade* do not appear) and uncheck **SEAF** (so 2025+ SEAF troopers do not spawn), then under **Custom Planets** set **Planet `196` (Malevelon Creek)** to **Automaton** control so Malevelon Creek is active and selectable on the war map.
4. **Co-op Multiplayer:**
   * Because `"gameplay": true` is enabled in `hellforge-mod.json`, friends joining your lobby must have the same mod enabled (or accept HellForge's in-game **GET IT** / mod-sync prompt).
5. **Verify:**
   * After launching a session, check `HellForge/logs/mod-mrroarke370.malevelon-creek-2024.log` to confirm `Malevelon Creek 2024 v2.7.0 (Patch 1.000.104) active.`

---

## Repository Structure

* `hellforge-mod.json` — Mod manifest (`mrroarke370.malevelon-creek-2024`, v2.7.0, SDK 20)
* `CMakeLists.txt` — CMake build configuration
* `src/creek_tuning.h` — Shared function declarations
* `src/main.c` — Mod entry point, initialization, and `HF_EVENT_ENTITIES_READY` live-override hook
* `src/creek_roster.c` — Pre-April 2 Automaton enemy unit swap, preload rules, and infinite Rocket Devastator ammo
* `src/creek_director.c` — Launch-era patrol cadence and traveller cap overrides
* `src/creek_damage.c` — Launch-era Automaton projectile, stagger, 2.0x headshot, early-2024 armor, and multi-limb blast lethality tuning
* `src/creek_weapons.c` — March 6 – April 1, 2024 (`1.000.100`–`1.000.104`) player weapon stats & cooldown overrides
* `src/creek_missions.c` — Native Automaton planet mission preservation
* `src/creek_arsenal.c` — In-game `CREEK-ERA (FEB-APR 1, 2024)` stratagem section (50 stratagems), 8 pre-April 1 boosters, and Armory weapon/throwable filters
* `campaign/war-script.json` — Optional Galactic War Major Order and Severin Sector dispatches
