#include "creek_tuning.h"

int creek_apply_difficulty_tuning(const HfApi* hf, HfMod* mod)
{
    static const HfField kPatrolInt = HF_FIELD_AT(DifficultySettings, patrol_interval, 1);
    static const HfField kPatrolCap = HF_FIELD_AT(DifficultySettings, patrol_cap, 1);
    static const HfField kTravInt = HF_FIELD_AT(DifficultySettings, traveller_interval, 1);
    static const HfField kPatrolGate = HF_FIELD(EnemyLimits, patrol_gate);
    static const HfField kRoamingGate = HF_FIELD(EnemyLimits, roaming_gate);

    for (uint32_t lvl = 1; lvl <= 10; lvl++) {
        float patrol_sec = (lvl >= 7) ? 52.0f : (75.0f - (float)lvl * 2.5f);
        float gunship_sec = (lvl >= 7) ? 115.0f : 150.0f;
        uint32_t bot_cap = (lvl >= 7) ? 48u : (24u + lvl * 2u);

        HfValue v_patrol = HF_F32(patrol_sec);
        HfValue v_trav = HF_F32(gunship_sec);
        HfValue v_cap = HF_U32(bot_cap);
        HfValue v_pgate = HF_U32(120u);
        HfValue v_rgate = HF_U32(85u);

        hf->set_field(mod, lvl, &kPatrolInt, &v_patrol);
        hf->set_field(mod, lvl, &kPatrolCap, &v_cap);
        hf->set_field(mod, lvl, &kTravInt, &v_trav);
        hf->set_field(mod, lvl, &kPatrolGate, &v_pgate);
        hf->set_field(mod, lvl, &kRoamingGate, &v_rgate);
    }
    return 0;
}
