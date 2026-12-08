/* MalevelonCreek2024 v2.4.0 - Entry point and live entity hooks */
#include "creek_tuning.h"

static void OnEntitiesReady(HfMod* mod, HfEvent event, void* user)
{
    (void)event;
    (void)user;
    const HfApi* hf = HF_API(mod);
    creek_write_difficulty(hf, mod, 1);
    creek_reapply_live_overrides(hf, mod);
    creek_filter_armory_table(hf_global_Armory(mod));
    creek_filter_customization_kits(hf_global_CustomizationManager(mod));
    hf->set_status(mod, "Active: Malevelon Creek (Feb-Apr 1, 2024) v" CREEK_MOD_VERSION);
    hf->log(mod, "Malevelon Creek 2024 v" CREEK_MOD_VERSION " (Patch 1.000.104) active.");
}

HF_MOD_EXPORT int hellforge_mod_init(const HfApi* hf, HfMod* mod)
{
    if (hf->version < 17) return 1;
    if (hf->size < sizeof(HfApi)) return 1;

    if (creek_apply_roster_swaps(hf, mod) != 0) return 1;
    if (creek_apply_difficulty_tuning(hf, mod) != 0) return 1;
    if (creek_apply_damage_tuning(hf, mod) != 0) return 1;
    if (creek_apply_weapon_era_stats(hf, mod) != 0) return 1;
    if (creek_install_mission_locks(hf, mod) != 0) return 1;
    if (creek_install_arsenal_locks(hf, mod) != 0) return 1;

    hf->on(mod, HF_EVENT_ENTITIES_READY, OnEntitiesReady, NULL);
    return 0;
}
