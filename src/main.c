#include "creek_tuning.h"

static void OnEntitiesReady(HfMod* mod, HfEvent event, void* user)
{
    (void)event;
    (void)user;
    HF_API(mod)->set_status(mod, "Active: Malevelon Creek (Feb-Apr 1, 2024) v2.0.0");
    HF_API(mod)->log(mod, "Malevelon Creek 2024 v2.0.0 (Patch 1.000.104) active.");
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
