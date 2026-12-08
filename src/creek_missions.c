#include "creek_tuning.h"

static HfFn_GenerateRegionMissions orig_GenerateRegionMissions = NULL;

static void Detour_GenerateRegionMissions(void* rcx, void* rdx, void* r8)
{
    (void)rcx;
    (void)rdx;
    (void)r8;
}

int creek_install_mission_locks(const HfApi* hf, HfMod* mod)
{
    if (hf->size < offsetof(HfApi, hook_function) + sizeof(void*)) return 1;
    return HF_HOOK(mod, GenerateRegionMissions, Detour_GenerateRegionMissions, &orig_GenerateRegionMissions);
}
