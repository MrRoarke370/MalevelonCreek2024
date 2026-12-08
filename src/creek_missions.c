#include "creek_tuning.h"

static HfFn_CollectOperationsForDifficulty orig_CollectOperations = NULL;
static HfFn_SelectObjectives orig_SelectObjectives = NULL;

static uint32_t Detour_CollectOperations(
    uint64_t unused, uint32_t rdx, uint32_t r8, uint32_t difficulty,
    uint32_t s5, uint32_t s6, uint64_t unused2, uint32_t* rows)
{
    uint32_t count = orig_CollectOperations(unused, rdx, r8, difficulty, s5, s6, unused2, rows);
    uint32_t kept = 0;
    for (uint32_t i = 0; i < count; i++) {
        if (rows[i] <= 6u) rows[kept++] = rows[i];
    }
    return (kept > 0u) ? kept : count;
}

static uint32_t Detour_SelectObjectives(uint8_t* inputs, uint32_t* ids, uint32_t* classes)
{
    if (inputs) {
        uint16_t row = *(uint16_t*)(inputs + 8);
        if (row >= 32u) {
            uint32_t seed = *(uint32_t*)inputs;
            for (uint16_t try_i = 0; try_i < 32u; try_i++) {
                *(uint16_t*)(inputs + 8) = (uint16_t)((seed + try_i) % 32u);
                uint32_t n = orig_SelectObjectives(inputs, ids, classes);
                if (n > 0u) return n;
            }
            *(uint16_t*)(inputs + 8) = row;
        }
    }
    return orig_SelectObjectives(inputs, ids, classes);
}

int creek_install_mission_locks(const HfApi* hf, HfMod* mod)
{
    if (hf->size < offsetof(HfApi, hook_function) + sizeof(void*)) return 1;
    if (HF_HOOK(mod, CollectOperationsForDifficulty, Detour_CollectOperations, &orig_CollectOperations) != 0) return 1;
    if (HF_HOOK(mod, SelectObjectives, Detour_SelectObjectives, &orig_SelectObjectives) != 0) return 1;
    return 0;
}
