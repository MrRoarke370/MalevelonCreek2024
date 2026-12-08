/* MalevelonCreek2024 v2.1.0 - Launch-era patrol cadence and traveller cap */
#include "creek_tuning.h"

void creek_write_difficulty(const HfApi* hf, HfMod* mod, int live)
{
    static const HfField kPatrolInt = HF_FIELD_AT(DifficultySettings, patrol_interval, 1);
    static const HfField kPatrolCap = HF_FIELD_AT(DifficultySettings, patrol_cap, 1);
    static const HfField kTravCap = HF_FIELD_AT(DifficultySettings, traveller_cap, 1);

    for (uint32_t lvl = 1; lvl <= 10; lvl++) {
        float patrol_sec = (lvl >= 7) ? 52.0f : (75.0f - (float)lvl * 2.5f);
        uint32_t bot_cap = (lvl >= 7) ? 48u : (24u + lvl * 2u);

        HfValue v_patrol = HF_F32(patrol_sec);
        HfValue v_cap = HF_U32(bot_cap);
        HfValue v_tcap = HF_U32(0u);

        if (live) {
            hf->set_live(mod, lvl, &kPatrolInt, &v_patrol, 0);
            hf->set_live(mod, lvl, &kPatrolCap, &v_cap, 0);
            hf->set_live(mod, lvl, &kTravCap, &v_tcap, 0);
        } else {
            hf->set_field(mod, lvl, &kPatrolInt, &v_patrol);
            hf->set_field(mod, lvl, &kPatrolCap, &v_cap);
            hf->set_field(mod, lvl, &kTravCap, &v_tcap);
        }
    }
}

int creek_apply_difficulty_tuning(const HfApi* hf, HfMod* mod)
{
    creek_write_difficulty(hf, mod, 0);
    return 0;
}
