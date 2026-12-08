/* MalevelonCreek2024 v2.2.0 - Feb 8 - Apr 1, 2024 stratagem, booster, weapon & armor locks */
#include "creek_tuning.h"

static HfFn_SetStratagemCardEnabled orig_SetStratagemCardEnabled = NULL;
static HfFn_BuildArmoryList orig_BuildArmoryList = NULL;
static HfFn_SetArmorKit orig_SetArmorKit = NULL;
static HfFn_SetHelmetKit orig_SetHelmetKit = NULL;
static HfFn_SetCapeKit orig_SetCapeKit = NULL;

static const uint32_t kPostApr1Stratagems[] = {
    /* Post-Apr 1, 2024 StratagemType IDs (1..149) */
    1u, 2u, 6u, 8u, 9u, 10u, 12u, 14u, 23u, 24u, 26u, 31u, 45u, 46u,
    50u, 51u, 52u, 54u, 55u, 57u, 59u, 61u, 67u, 81u, 87u, 88u, 89u,
    91u, 97u, 99u, 100u, 105u, 106u, 110u, 113u, 114u, 126u, 127u,
    131u, 135u, 142u,
    /* Matching 32-bit stable_id hashes from hellforge_content.h */
    0x7756f32cu, 0x64dbeffcu, 0x8518b86bu, 0x1c4bb6bdu, 0x2d741bf8u,
    0x4ceb772fu, 0x8577190eu, 0xdf6c920au, 0x393e6019u, 0x823d2463u,
    0x9d28d826u, 0x3ecc4baeu, 0xfe02c2e3u, 0x26640a59u, 0x1b7853acu,
    0xd4e8c390u, 0xbdbde856u, 0x77adef81u, 0x04610b4du, 0x4312d593u,
    0x93d3c05cu, 0xf77d6b07u, 0x103db8dcu, 0x2e2e6fd8u, 0x8763e173u,
    0x219bb243u, 0x4fb52679u, 0xb7f54989u, 0x351b2b3eu, 0xc40048d8u,
    0xc682a504u, 0xea902c4bu, 0xad00e173u, 0xcdfbf3c2u, 0x14118731u,
    0x8703e7b7u, 0xfa1e1428u, 0x1e86bfc1u, 0x092b178bu, 0xa9a97cd7u,
    0x004f214cu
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
    if (key >= 1u && key <= 8u) { orig_SetStratagemCardEnabled(list, key, enabled); return; }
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
    if (hf->size < offsetof(HfApi, hook_function) + sizeof(void*)) return 1;
    if (HF_HOOK(mod, SetStratagemCardEnabled, Detour_SetStratagemCardEnabled, &orig_SetStratagemCardEnabled) != 0) return 1;
    if (hf->hook_function(mod, "BuildArmoryList", (void*)Detour_BuildArmoryList, (void**)&orig_BuildArmoryList, -100) != 0) return 1;
    if (HF_HOOK(mod, SetArmorKit, Detour_SetArmorKit, &orig_SetArmorKit) != 0) return 1;
    if (HF_HOOK(mod, SetHelmetKit, Detour_SetHelmetKit, &orig_SetHelmetKit) != 0) return 1;
    if (HF_HOOK(mod, SetCapeKit, Detour_SetCapeKit, &orig_SetCapeKit) != 0) return 1;
    return 0;
}
