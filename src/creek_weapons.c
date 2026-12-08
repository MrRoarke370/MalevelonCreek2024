/* MalevelonCreek2024 v2.1.0 - Patch 1.000.104 (pre-Apr 2) player weapon stats */
#include "creek_tuning.h"

typedef struct CreekDmgOverride {
    uint32_t id;
    int32_t std_dmg;
    int32_t dur_dmg;
    uint32_t stagger;
} CreekDmgOverride;

static const CreekDmgOverride kEraDamages[] = {
    {HF_DAMAGE_AR23_LIBERATOR_AND_3_OTHERS, 55, 11, 10},
    {HF_DAMAGE_AR23P_LIBERATOR_PENETRATOR_AND_2_OTHERS, 45, 9, 10},
    {HF_DAMAGE_AR23C_LIBERATOR_CONCUSSIVE, 55, 11, 35},
    {HF_DAMAGE_JAR5_DOMINATOR, 200, 50, 25},
    {HF_DAMAGE_SG8S_SLUGGER, 280, 70, 45},
    {HF_DAMAGE_R63_DILIGENCE, 112, 22, 12},
    {HF_DAMAGE_R63CS_DILIGENCE_COUNTER_SNIPER, 128, 25, 15},
    {HF_DAMAGE_APW1_ANTIMATERIEL_RIFLE, 450, 135, 25},
    {HF_DAMAGE_LAS16_SICKLE_AND_1_OTHER, 55, 5, 10},
    {HF_DAMAGE_AUTOMATON_ROCKET_DEVASTATOR_ROCKET_AND_6_OTHERS, 175, 175, 45},
};

static void creek_write_weapons(const HfApi* hf, HfMod* mod, int live)
{
    static const HfField kStdDmg = HF_FIELD(DamageInfo, standard_damage);
    static const HfField kDurDmg = HF_FIELD(DamageInfo, durable_damage);
    static const HfField kStagger = HF_FIELD(DamageInfo, stagger);
    static const HfField kQuasarCd = HF_FIELD(StratagemSettings, cooldown);

    for (size_t i = 0; i < sizeof(kEraDamages) / sizeof(kEraDamages[0]); i++) {
        HfValue v_std = HF_I32(kEraDamages[i].std_dmg);
        HfValue v_dur = HF_I32(kEraDamages[i].dur_dmg);
        HfValue v_stg = HF_U32(kEraDamages[i].stagger);
        uint32_t id = kEraDamages[i].id;
        if (live) {
            hf->set_live(mod, id, &kStdDmg, &v_std, 0);
            hf->set_live(mod, id, &kDurDmg, &v_dur, 0);
            hf->set_live(mod, id, &kStagger, &v_stg, 0);
        } else {
            hf->set_field(mod, id, &kStdDmg, &v_std);
            hf->set_field(mod, id, &kDurDmg, &v_dur);
            hf->set_field(mod, id, &kStagger, &v_stg);
        }
    }

    HfValue quasar_cd = HF_F32(5.0f);
    if (live) hf->set_live(mod, HF_STRATAGEM_LAS99_QUASAR_CANNON, &kQuasarCd, &quasar_cd, 0);
    else hf->set_field(mod, HF_STRATAGEM_LAS99_QUASAR_CANNON, &kQuasarCd, &quasar_cd);
}

int creek_apply_weapon_era_stats(const HfApi* hf, HfMod* mod)
{
    creek_write_weapons(hf, mod, 0);
    return 0;
}

void creek_reapply_live_overrides(const HfApi* hf, HfMod* mod)
{
    creek_write_weapons(hf, mod, 1);
}
