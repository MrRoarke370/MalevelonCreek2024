/* MalevelonCreek2024 v2.1.0 - Feb 8 - Apr 1, 2024 stratagem, booster, weapon & armor locks */
#include "creek_tuning.h"

static HfFn_SetStratagemCardEnabled orig_SetStratagemCardEnabled = NULL;
static HfFn_BuildArmoryList orig_BuildArmoryList = NULL;
static HfFn_SetArmorKit orig_SetArmorKit = NULL;
static HfFn_SetHelmetKit orig_SetHelmetKit = NULL;
static HfFn_SetCapeKit orig_SetCapeKit = NULL;

static const uint32_t kPostApr1Stratagems[] = {
    1u, 2u, 6u, 8u, 9u, 10u, 12u, 14u, 23u, 24u, 26u, 31u, 45u, 46u,
    50u, 51u, 52u, 54u, 55u, 57u, 59u, 61u, 67u, 81u, 87u, 88u, 89u,
    91u, 97u, 99u, 100u, 105u, 106u, 110u, 113u, 114u, 126u, 127u,
    131u, 135u, 142u
};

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
                if (w != starts[t] + i) {
                    for (uint32_t b = 0; b < 32u; b++) base[w * 32u + b] = entry[b];
                }
                w++;
            }
        }
        counts[t] = w - starts[t];
    }
}

static void Detour_SetStratagemCardEnabled(void* list, uint32_t key, uint8_t enabled)
{
    if (key >= 9u && key <= 20u) enabled = 0;
    for (size_t i = 0; i < sizeof(kPostApr1Stratagems) / sizeof(kPostApr1Stratagems[0]); i++) {
        if (kPostApr1Stratagems[i] == key) { enabled = 0; break; }
    }
    orig_SetStratagemCardEnabled(list, key, enabled);
}

static void Detour_BuildArmoryList(void* list) { orig_BuildArmoryList(list); creek_filter_armory_table(list); }
static void Detour_SetArmorKit(void* c, uint32_t e, uint32_t kit) { orig_SetArmorKit(c, e, (kit <= 55u) ? kit : 1u); }
static void Detour_SetHelmetKit(void* c, uint32_t e, uint32_t kit) { orig_SetHelmetKit(c, e, (kit <= 55u) ? kit : 1u); }
static void Detour_SetCapeKit(void* c, uint32_t e, uint32_t kit) { orig_SetCapeKit(c, e, (kit <= 35u) ? kit : 1u); }

int creek_install_arsenal_locks(const HfApi* hf, HfMod* mod)
{
    static const HfField kHudType = HF_FIELD(StratagemSettings, hud_type);
    HfValue hidden_hud = HF_U32(4u);
    for (size_t i = 0; i < sizeof(kPostApr1Stratagems) / sizeof(kPostApr1Stratagems[0]); i++) {
        hf->set_field(mod, kPostApr1Stratagems[i], &kHudType, &hidden_hud);
    }
    if (hf->size < offsetof(HfApi, hook_function) + sizeof(void*)) return 1;
    if (HF_HOOK(mod, SetStratagemCardEnabled, Detour_SetStratagemCardEnabled, &orig_SetStratagemCardEnabled) != 0) return 1;
    if (hf->hook_function(mod, "BuildArmoryList", (void*)Detour_BuildArmoryList, (void**)&orig_BuildArmoryList, -100) != 0) return 1;
    if (HF_HOOK(mod, SetArmorKit, Detour_SetArmorKit, &orig_SetArmorKit) != 0) return 1;
    if (HF_HOOK(mod, SetHelmetKit, Detour_SetHelmetKit, &orig_SetHelmetKit) != 0) return 1;
    if (HF_HOOK(mod, SetCapeKit, Detour_SetCapeKit, &orig_SetCapeKit) != 0) return 1;
    return 0;
}
