#include "creek_tuning.h"

static const HfEnemySwap kCreekSwaps[] = {
    {HF_ENTITY_BARRAGER_TANK, HF_ENTITY_HULK},
    {HF_ENTITY_WAR_STRIDER, HF_ENTITY_HULK_OBLITERATOR},
    {HF_ENTITY_REINFORCED_SCOUT_STRIDER, HF_ENTITY_SCOUT_STRIDER},
    {HF_ENTITY_CONFLAGRATION_DEVASTATOR, HF_ENTITY_BRAWLER},
    {HF_ENTITY_INCENDIARY_MG_DEVASTATOR, HF_ENTITY_BRAWLER},
    {HF_ENTITY_HULK_FIREBOMBER, HF_ENTITY_HULK},
    {HF_ENTITY_PYRO_TROOPER, HF_ENTITY_ASSAULT_RAIDER},
};

int creek_apply_roster_swaps(const HfApi* hf, HfMod* mod)
{
    size_t count = sizeof(kCreekSwaps) / sizeof(kCreekSwaps[0]);
    for (size_t i = 0; i < count; i++) {
        if (hf->add_enemy_swap(mod, &kCreekSwaps[i]) != 0) {
            hf->log(mod, "creek_roster: swap %zu refused: %s", i, hf->last_log(mod));
            return 1;
        }
    }
    return 0;
}
