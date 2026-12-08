/* MalevelonCreek2024 v2.4.0 - Strict Feb 8 - Apr 1, 2024 stratagem, booster, weapon & armor allowlists */
#include "creek_tuning.h"

static HfFn_SetStratagemCardEnabled orig_SetStratagemCardEnabled = NULL;
static HfFn_BuildArmoryList orig_BuildArmoryList = NULL;
static HfFn_SetArmorKit orig_SetArmorKit = NULL;
static HfFn_SetHelmetKit orig_SetHelmetKit = NULL;
static HfFn_SetCapeKit orig_SetCapeKit = NULL;

static int creek_is_era_stratagem_hash(uint32_t key)
{
    static const uint32_t kAllowedHashes[] = {
        0xf583b70bu, 0x33ef371eu, 0xddde011au, 0x00dae676u, 0x49cfda04u,
        0x26c50c61u, 0xc37dfb01u, 0x880384ffu, 0x342fd96bu, 0xb1ee312au,
        0xa7619b75u, 0x1fc9ca61u, 0x33babe96u, 0x4c561b17u, 0x376cd317u,
        0x6472975au, 0x84ebe436u, 0xbe55db09u, 0xedc80afcu, 0xe51a48f4u,
        0xb7e90b5au, 0xe4b4f558u, 0x2ac7580fu, 0xb77a3f9du, 0xa39552a5u,
        0xa83cf95du, 0xd9efc7d3u, 0x2528336du, 0x3b21ee6au, 0x28d77b55u,
        0x1cf5bd48u, 0xdd588e38u, 0xe9de8d7fu, 0x8a41c607u, 0xc74c740du,
        0x23b71612u, 0x1b4f8fa2u, 0x3376096eu, 0xc7e2797bu, 0x2aaea4fcu,
        0x71b6d7dau, 0x35f2078fu, 0x8f349f3bu, 0x39d7e6a4u, 0x1e61988bu,
        0x5563504du, 0x38be3206u, 0x5e52ffcau, 0x00c19c58u, 0x02bbff50u,
        0xfcb5ffa9u, 0xf8f90965u, 0x87147bdbu, 0xc4bc2b6fu, 0x2ab17685u,
        0x4d67103du, 0x9ec3f5aau, 0x799a07dbu, 0x68835223u, 0x32ef9ab3u,
        0xa371c29du, 0x76031695u, 0x83970a39u, 0xae094363u, 0xbe58bfa5u,
        0xb2e060bbu, 0xcb778090u, 0x06e60500u, 0x9c77755bu, 0x8365609bu
    };
    for (size_t i = 0; i < sizeof(kAllowedHashes) / sizeof(kAllowedHashes[0]); i++) {
        if (kAllowedHashes[i] == key) return 1;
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

void creek_filter_customization_kits(void* cust_mgr)
{
    if (!cust_mgr) return;
    uint8_t* mgr = (uint8_t*)cust_mgr;
    uint8_t** kits_ptr = (uint8_t**)(mgr + 0x0);
    uint32_t* kit_count = (uint32_t*)(mgr + 0x8);
    if (!*kits_ptr || *kit_count == 0u || *kit_count > 4096u) return;
    uint8_t* kits = *kits_ptr;
    uint32_t w = 0;
    for (uint32_t i = 0; i < *kit_count; i++) {
        uint8_t* row = kits + i * 0x30u;
        uint32_t id = *(uint32_t*)(row + 0x0);
        uint32_t type = *(uint32_t*)(row + 0x28);
        uint32_t max_id = (type == 2u) ? 35u : 55u;
        if (id <= max_id) {
            if (w != i) {
                for (uint32_t b = 0; b < 0x30u; b++) kits[w * 0x30u + b] = row[b];
            }
            w++;
        }
    }
    *kit_count = w;
}

static void Detour_SetStratagemCardEnabled(void* list, uint32_t key, uint8_t enabled)
{
    if (key >= 1u && key <= 8u) { orig_SetStratagemCardEnabled(list, key, enabled); return; }
    if (key >= 9u && key <= 20u) enabled = 0;
    else if (!creek_is_era_stratagem_hash(key)) enabled = 0;
    orig_SetStratagemCardEnabled(list, key, enabled);
}

static void Detour_BuildArmoryList(void* list) { orig_BuildArmoryList(list); creek_filter_armory_table(list); }
static void Detour_SetArmorKit(void* c, uint32_t e, uint32_t kit) { orig_SetArmorKit(c, e, (kit <= 55u) ? kit : 1u); }
static void Detour_SetHelmetKit(void* c, uint32_t e, uint32_t kit) { orig_SetHelmetKit(c, e, (kit <= 55u) ? kit : 1u); }
static void Detour_SetCapeKit(void* c, uint32_t e, uint32_t kit) { orig_SetCapeKit(c, e, (kit <= 35u) ? kit : 1u); }

int creek_install_arsenal_locks(const HfApi* hf, HfMod* mod)
{
    static const HfField kHudType = HF_FIELD(StratagemSettings, hud_type);
    static const uint32_t kHideStratagems[] = {
        1u, 2u, 6u, 8u, 9u, 10u, 12u, 14u, 16u, 23u, 24u, 26u, 31u, 39u,
        45u, 46u, 50u, 51u, 52u, 54u, 55u, 57u, 59u, 61u, 67u, 81u, 87u,
        88u, 89u, 91u, 97u, 99u, 100u, 105u, 106u, 110u, 113u, 114u, 126u,
        127u, 131u, 135u, 142u
    };
    HfValue mission_hud = HF_U32(1u); /* Move post-Apr 1 stratagems out of player picker without creating SPECIAL tab */
    for (size_t i = 0; i < sizeof(kHideStratagems) / sizeof(kHideStratagems[0]); i++) {
        hf->set_field(mod, kHideStratagems[i], &kHudType, &mission_hud);
    }
    if (hf->size < offsetof(HfApi, hook_function) + sizeof(void*)) return 1;
    if (HF_HOOK(mod, SetStratagemCardEnabled, Detour_SetStratagemCardEnabled, &orig_SetStratagemCardEnabled) != 0) return 1;
    if (hf->hook_function(mod, "BuildArmoryList", (void*)Detour_BuildArmoryList, (void**)&orig_BuildArmoryList, -100) != 0) return 1;
    if (HF_HOOK(mod, SetArmorKit, Detour_SetArmorKit, &orig_SetArmorKit) != 0) return 1;
    if (HF_HOOK(mod, SetHelmetKit, Detour_SetHelmetKit, &orig_SetHelmetKit) != 0) return 1;
    if (HF_HOOK(mod, SetCapeKit, Detour_SetCapeKit, &orig_SetCapeKit) != 0) return 1;
    return 0;
}
