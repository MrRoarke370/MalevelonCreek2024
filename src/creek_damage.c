/* MalevelonCreek2024 v2.1.0 - Launch-era Automaton weapon lethality */
#include "creek_tuning.h"

int creek_apply_damage_tuning(const HfApi* hf, HfMod* mod)
{
    static const HfField kStdDmg = HF_FIELD(DamageInfo, standard_damage);
    static const HfField kDurDmg = HF_FIELD(DamageInfo, durable_damage);
    static const HfField kStagger = HF_FIELD(DamageInfo, stagger);

    HfValue rocket_std = HF_I32(175), rocket_dur = HF_I32(175), rocket_stg = HF_U32(45);
    uint32_t rocket_id = HF_DAMAGE_AUTOMATON_ROCKET_DEVASTATOR_ROCKET_AND_6_OTHERS;

    HfValue laser_std = HF_I32(48), laser_stg = HF_U32(28);
    uint32_t laser_id = HF_DAMAGE_SMALL_AUTOMATON_PROJECTILE_AND_7_OTHERS;

    HfValue basic_std = HF_I32(35), basic_stg = HF_U32(18);
    uint32_t basic_id = HF_DAMAGE_AUTOMATON_BASIC_PROJECTILE_AND_13_OTHERS;

    hf->set_field(mod, rocket_id, &kStdDmg, &rocket_std);
    hf->set_field(mod, rocket_id, &kDurDmg, &rocket_dur);
    hf->set_field(mod, rocket_id, &kStagger, &rocket_stg);
    hf->set_field(mod, laser_id, &kStdDmg, &laser_std);
    hf->set_field(mod, laser_id, &kStagger, &laser_stg);
    hf->set_field(mod, basic_id, &kStdDmg, &basic_std);
    hf->set_field(mod, basic_id, &kStagger, &basic_stg);
    return 0;
}
