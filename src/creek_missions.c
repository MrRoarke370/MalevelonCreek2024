/* MalevelonCreek2024 v2.5.0 - Post-April 1 operation table filter */
#include "creek_tuning.h"

static HfFn_CollectOperationsForDifficulty orig_CollectOperations = NULL;

static uint32_t Detour_CollectOperations(
    uint64_t unused, uint32_t rdx, uint32_t r8, uint32_t difficulty,
    uint32_t s5, uint32_t s6, uint64_t unused2, uint32_t* rows)
{
    uint32_t count = orig_CollectOperations(unused, rdx, r8, difficulty, s5, s6, unused2, rows);
    uint32_t kept = 0;
    for (uint32_t i = 0; i < count; i++) {
        if (rows[i] <= 3u) rows[kept++] = rows[i];
    }
    if (kept == 0u && count > 0u) {
        rows[0] = (difficulty >= 5u) ? 3u : 0u;
        kept = 1u;
    }
    return kept;
}

int creek_install_mission_locks(const HfApi* hf, HfMod* mod)
{
    if (hf->size < offsetof(HfApi, hook_function) + sizeof(void*)) return 1;
    return HF_HOOK(mod, CollectOperationsForDifficulty, Detour_CollectOperations, &orig_CollectOperations);
}
