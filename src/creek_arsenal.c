/* MalevelonCreek2024 v2.6.0 - Feb 8 - Apr 1, 2024 booster and Armory weapon/throwable filters */
#include "creek_tuning.h"

static HfFn_SetStratagemCardEnabled orig_SetStratagemCardEnabled = NULL;
static HfFn_BuildArmoryList orig_BuildArmoryList = NULL;

static int creek_is_era_item(uint32_t id)
{
    static const uint32_t kAllowed[] = {
        HF_ITEM_AR23_LIBERATOR, HF_ITEM_AR23P_LIBERATOR_PENETRATOR, HF_ITEM_AR23C_LIBERATOR_CONCUSSIVE,
        HF_ITEM_SG8_PUNISHER, HF_ITEM_SG8S_SLUGGER, HF_ITEM_SG8P_PUNISHER_PLASMA,
        HF_ITEM_SG225_BREAKER, HF_ITEM_SG225SP_BREAKER_SPRAY_PRAY, HF_ITEM_SG225IE_BREAKER_INCENDIARY,
        HF_ITEM_JAR5_DOMINATOR, HF_ITEM_R63_DILIGENCE, HF_ITEM_R63CS_DILIGENCE_COUNTER_SNIPER,
        HF_ITEM_SMG37_DEFENDER, HF_ITEM_MP98_KNIGHT, HF_ITEM_LAS5_SCYTHE, HF_ITEM_LAS16_SICKLE,
        HF_ITEM_PLAS1_SCORCHER, HF_ITEM_ARC12_BLITZER, HF_ITEM_P2_PEACEMAKER, HF_ITEM_P19_REDEEMER,
        HF_ITEM_P4_SENATOR, HF_ITEM_LAS7_DAGGER, HF_ITEM_G6_FRAG, HF_ITEM_G12_HIGH_EXPLOSIVE,
        HF_ITEM_G10_INCENDIARY, HF_ITEM_G16_IMPACT, HF_ITEM_G3_SMOKE, HF_ITEM_G23_STUN
    };
    for (size_t i = 0; i < sizeof(kAllowed) / sizeof(kAllowed[0]); i++) {
        if (kAllowed[i] == id) return 1;
    }
    return 0;
}

void creek_filter_armory_table(void* list)
{
    if (!list) return;
    uint8_t* base = (uint8_t*)list;
    uint32_t* starts = (uint32_t*)(base + 0x1B24);
    uint32_t* counts = (uint32_t*)(base + 0x1B40);
    for (uint32_t t = 1; t <= 4; t++) {
        if (t == 2) continue;
        uint32_t w = starts[t];
        for (uint32_t i = 0; i < counts[t]; i++) {
            uint8_t* entry = base + (starts[t] + i) * 32u;
            if (creek_is_era_item(*(uint32_t*)entry)) {
                if (w != starts[t] + i) for (uint32_t b = 0; b < 32u; b++) base[w * 32u + b] = entry[b];
                w++;
            }
        }
        counts[t] = w - starts[t];
    }
}

static void Detour_SetStratagemCardEnabled(void* list, uint32_t key, uint8_t enabled)
{
    if (key >= 9u && key <= 20u) enabled = 0;
    orig_SetStratagemCardEnabled(list, key, enabled);
}

static void Detour_BuildArmoryList(void* list) { orig_BuildArmoryList(list); creek_filter_armory_table(list); }

int creek_install_arsenal_locks(const HfApi* hf, HfMod* mod)
{
    if (hf->size < offsetof(HfApi, hook_function) + sizeof(void*)) return 1;
    if (HF_HOOK(mod, SetStratagemCardEnabled, Detour_SetStratagemCardEnabled, &orig_SetStratagemCardEnabled) != 0) return 1;
    if (hf->hook_function(mod, "BuildArmoryList", (void*)Detour_BuildArmoryList, (void**)&orig_BuildArmoryList, -100) != 0) return 1;
    return 0;
}
