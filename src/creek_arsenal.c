#include "creek_tuning.h"

static HfFn_SetStratagemCardEnabled orig_SetStratagemCardEnabled = NULL;
static HfFn_BuildArmoryList orig_BuildArmoryList = NULL;
static HfFn_SetArmorKit orig_SetArmorKit = NULL;
static HfFn_SetHelmetKit orig_SetHelmetKit = NULL;
static HfFn_SetCapeKit orig_SetCapeKit = NULL;

static int creek_is_era_stratagem(uint32_t t)
{
    static const uint32_t kAllowed[] = {
        3, 4, 7, 11, 13, 18, 19, 21, 22, 25, 27, 28, 30, 32, 33, 34, 35, 38,
        40, 41, 42, 43, 44, 49, 53, 56, 58, 63, 65, 66, 68, 70, 73, 74, 75,
        79, 80, 83, 85, 92, 93, 96, 98, 101, 103, 104, 107, 111, 112, 115,
        117, 118, 119, 120, 121, 123, 124, 125, 128, 129, 130, 132, 133, 134,
        136, 137, 139, 140, 141, 142, 144, 145, 146, 147, 148, 149
    };
    for (size_t i = 0; i < sizeof(kAllowed) / sizeof(kAllowed[0]); i++) {
        if (kAllowed[i] == t) return 1;
    }
    return 0;
}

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

static void Detour_SetStratagemCardEnabled(void* list, uint32_t key, uint8_t enabled)
{
    if (!creek_is_era_stratagem(key)) enabled = 0;
    orig_SetStratagemCardEnabled(list, key, enabled);
}

static void Detour_BuildArmoryList(void* list)
{
    orig_BuildArmoryList(list);
    uint8_t* base = (uint8_t*)list;
    uint32_t* starts = (uint32_t*)(base + 0x1B24);
    uint32_t* counts = (uint32_t*)(base + 0x1B40);
    for (uint32_t t = 1; t <= 4; t++) {
        uint32_t write_idx = starts[t];
        for (uint32_t i = 0; i < counts[t]; i++) {
            uint8_t* entry = base + (starts[t] + i) * 32u;
            uint32_t item_id = *(uint32_t*)entry;
            if (creek_is_era_item(item_id)) {
                if (write_idx != starts[t] + i) {
                    for (uint32_t b = 0; b < 32u; b++) base[write_idx * 32u + b] = entry[b];
                }
                write_idx++;
            }
        }
        counts[t] = write_idx - starts[t];
    }
}

static void Detour_SetArmorKit(void* c, uint32_t e, uint32_t kit) { orig_SetArmorKit(c, e, (kit <= 55u) ? kit : 1u); }
static void Detour_SetHelmetKit(void* c, uint32_t e, uint32_t kit) { orig_SetHelmetKit(c, e, (kit <= 55u) ? kit : 1u); }
static void Detour_SetCapeKit(void* c, uint32_t e, uint32_t kit) { orig_SetCapeKit(c, e, (kit <= 55u) ? kit : 1u); }

int creek_install_arsenal_locks(const HfApi* hf, HfMod* mod)
{
    if (hf->size < offsetof(HfApi, hook_function) + sizeof(void*)) return 1;
    if (HF_HOOK(mod, SetStratagemCardEnabled, Detour_SetStratagemCardEnabled, &orig_SetStratagemCardEnabled) != 0) return 1;
    if (HF_HOOK(mod, BuildArmoryList, Detour_BuildArmoryList, &orig_BuildArmoryList) != 0) return 1;
    if (HF_HOOK(mod, SetArmorKit, Detour_SetArmorKit, &orig_SetArmorKit) != 0) return 1;
    if (HF_HOOK(mod, SetHelmetKit, Detour_SetHelmetKit, &orig_SetHelmetKit) != 0) return 1;
    if (HF_HOOK(mod, SetCapeKit, Detour_SetCapeKit, &orig_SetCapeKit) != 0) return 1;
    return 0;
}
