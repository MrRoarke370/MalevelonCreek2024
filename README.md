# MalevelonCreek2024

**Author:** MrRoarke370  
**Version:** 1.0.0  
**Mod ID:** `mrroarke370.malevelon-creek-2024`  
**Built For:** HellForge 0.5.0-beta (`806685d`) / HELLDIVERS 2 build `25480438` (SDK 20)

Recreate the magic and conditions of the infamous Malevelon Creek battles that raged from February to April 2024.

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
* **Historical Timeline:** Replicates the **February–April 2, 2024** campaign era (*Operation Swift Disassembly*), including the April 2 Automaton counterattack reinforcements (**Gunships** and **Factory Striders**) while excluding later subfactions and units.
* **Custom Galactic War Script (`campaign/war-script.json`):** Adds the *Liberation of Malevelon Creek* Major Order (`35` Medal reward) and Severin Sector dispatches warning of heavy Automaton resistance and frequent Ion Storms.

---

## Mod Features & Functions

### 1. April 2, 2024 Automaton Enemy Roster (`src/creek_roster.c`)
Removes post-April 2024 units and subfactions via `add_enemy_swap`, replacing them with authentic early-2024 counterparts while keeping Gunships and Factory Striders active:
* **Barrager Tank** -> **Hulk**
* **War Strider** -> **Hulk Obliterator**
* **Reinforced Scout Strider** -> **Scout Strider**
* **Conflagration Devastator & Incendiary MG Devastator** -> **Brawler**
* **Hulk Firebomber** -> **Hulk**
* **Pyro Trooper** -> **Assault Raider**

### 2. Enemy Director & Patrol Cadence (`src/creek_director.c`)
Tunes `DifficultySettings` and `EnemyLimits` across difficulties 1–10 to match relentless launch-era patrol pressure:
* **Roaming Patrol Intervals:** Reduced to `52.0s` on difficulties 7–10 (scaled `75.0s - 2.5s * level` on lower difficulties).
* **Active Automaton Patrol Cap:** Raised to `48` on difficulties 7–10 (`24 + 2 * level` on difficulties 1–6).
* **Gunship Traveller Intervals:** Set to `115.0s` on difficulties 7–10 (`150.0s` on difficulties 1–6).
* **Spawn Gates:** Increases active patrol gate to `120` and roaming gate to `85`.

### 3. Launch-Era Automaton Weapon Lethality (`src/creek_damage.c`)
Adjusts `DamageInfo` rows to restore pre-nerf Automaton firepower and flinch impact (without altering player stratagem cooldowns, call-in times, or stratagem slots):
* **Rocket Devastators & Gunship Rockets:** `175` standard damage, `175` durable damage, and `45` stagger force.
* **Heavy Devastators & Small Automaton Projectiles:** `48` standard damage and `28` stagger force.
* **Factory Strider Chin Cannons:** `220` standard damage.


---

## Installation & Usage

1. **One-Click Import:**
   * Download the mod `.zip` archive from the repository releases (or the repository `.zip`).
   * Open HellForge -> **03 MODS**, click **Add mods...**, and select the `.zip` file.
   * Under **03 MODS -> GAMEPLAY** (the top section for synced gameplay mods, above **CLIENT ONLY**), toggle on **Battle for Malevelon Creek (Feb-Apr 2024)**—HellForge automatically compiles the source with its built-in Zig toolchain on first launch.
   * *(Note: Do not keep both an unpacked folder and a `.zip` copy of this mod in `HellForge/mods/` at the same time, or HellForge will skip both due to duplicate mod IDs.)*
2. **Activate the Historical Campaign (Optional — Galactic War Map & Briefings Only):**
   * *Note: This step only configures the Galactic War map and Super Destroyer UI. All April 2, 2024 enemy swaps (including removing War Striders, Barrager Tanks, and Incineration Corps units), patrol cadences, and weapon tuning from Step 1 still apply to Automaton missions even if you skip this.*
   * **Extract `war-script.json`:** `Add mods...` does not copy campaign scripts automatically. Double-click the downloaded `.zip` file in File Explorer, open the `campaign/` folder inside it, and copy `war-script.json` into your root `HellForge/` directory (next to `HellForge.exe`). This displays the *Liberation of Malevelon Creek* Major Order (`35` Medal reward) and Severin Sector Alert dispatch on your ship's Galactic War terminal.
   * **Configure Malevelon Creek:** In HellForge -> **04 GALACTIC WAR -> Custom Planets**, set **Planet `196` (Malevelon Creek)** to **Automaton** control with modern subfaction map overrides disabled so Malevelon Creek is active and selectable on the war map.
3. **Co-op Multiplayer:**
   * Because `"gameplay": true` is enabled in `hellforge-mod.json`, friends joining your lobby must have the same mod enabled (or accept HellForge's in-game **GET IT** / mod-sync prompt).
4. **Verify:**
   * After launching a session, check `HellForge/logs/mod-mrroarke370.malevelon-creek-2024.log` to confirm `Malevelon Creek 2024 tuning active.`

---

## Repository Structure

* `hellforge-mod.json` — Mod manifest (`mrroarke370.malevelon-creek-2024`, SDK 20)
* `CMakeLists.txt` — CMake build configuration
* `src/creek_tuning.h` — Shared function declarations
* `src/main.c` — Mod entry point and initialization hook
* `src/creek_roster.c` — April 2, 2024 enemy unit swap rules
* `src/creek_director.c` — Patrol cadence, Gunship intervals, and spawn gate overrides
* `src/creek_damage.c` — Launch-era Automaton projectile and stagger tuning
* `campaign/war-script.json` — Optional Galactic War Major Order and Severin Sector dispatches
