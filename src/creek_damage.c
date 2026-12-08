#include "creek_tuning.h"

int creek_apply_damage_tuning(const HfApi* hf, HfMod* mod)
{
    static const HfField kStdDmg = HF_FIELD(DamageInfo, standard_damage);
    static const HfField kDurDmg = HF_FIELD(DamageInfo, durable_damage);
    static const HfField kStagger = HF_FIELD(DamageInfo, stagger);

    HfValue rocket_std = HF_I32(175);
    HfValue rocket_dur = HF_I32(175);
    HfValue rocket_stg = HF_U32(45);
    uint32_t rocket_id = HF_DAMAGE_AUTOMATON_ROCKET_DEVASTATOR_ROCKET_AND_6_OTHERS;

    HfValue laser_std = HF_I32(48);
    HfValue laser_stg = HF_U32(28);
    uint32_t laser_id = HF_DAMAGE_SMALL_AUTOMATON_PROJECTILE_AND_7_OTHERS;

    hf->set_field(mod, rocket_id, &kStdDmg, &rocket_std);
    hf->set_field(mod, rocket_id, &kDurDmg, &rocket_dur);
    hf->set_field(mod, rocket_id, &kStagger, &rocket_stg);
    hf->set_field(mod, laser_id, &kStdDmg, &laser_std);
    hf->set_field(mod, laser_id, &kStagger, &laser_stg);
    return 0;
}
