/* MalevelonCreek2024 v2.4.0 - Shared tuning declarations */
#ifndef CREEK_TUNING_H
#define CREEK_TUNING_H

#include "hellforge_mod.h"

#define CREEK_MOD_VERSION "2.4.0"

int creek_apply_roster_swaps(const HfApi* hf, HfMod* mod);
int creek_apply_difficulty_tuning(const HfApi* hf, HfMod* mod);
int creek_apply_damage_tuning(const HfApi* hf, HfMod* mod);
int creek_apply_weapon_era_stats(const HfApi* hf, HfMod* mod);
int creek_install_mission_locks(const HfApi* hf, HfMod* mod);
int creek_install_arsenal_locks(const HfApi* hf, HfMod* mod);
void creek_write_difficulty(const HfApi* hf, HfMod* mod, int live);
void creek_reapply_live_overrides(const HfApi* hf, HfMod* mod);
void creek_filter_armory_table(void* list);
void creek_filter_customization_kits(void* cust_mgr);

#endif
