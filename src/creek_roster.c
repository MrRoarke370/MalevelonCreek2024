#include "creek_tuning.h"

typedef struct CreekSwapDef {
    const char* name;
    uint64_t unit;
    uint64_t replacement;
} CreekSwapDef;

static const CreekSwapDef kCreekSwaps[] = {
    {"mrroarke370.malevelon-creek-2024:barrager_tank", HF_ENTITY_BARRAGER_TANK, HF_ENTITY_HULK},
    {"mrroarke370.malevelon-creek-2024:war_strider", HF_ENTITY_WAR_STRIDER, HF_ENTITY_HULK_OBLITERATOR},
    {"mrroarke370.malevelon-creek-2024:reinforced_strider", HF_ENTITY_REINFORCED_SCOUT_STRIDER, HF_ENTITY_SCOUT_STRIDER},
    {"mrroarke370.malevelon-creek-2024:conflag_dev", HF_ENTITY_CONFLAGRATION_DEVASTATOR, HF_ENTITY_BRAWLER},
    {"mrroarke370.malevelon-creek-2024:incendiary_dev", HF_ENTITY_INCENDIARY_MG_DEVASTATOR, HF_ENTITY_BRAWLER},
    {"mrroarke370.malevelon-creek-2024:hulk_firebomber", HF_ENTITY_HULK_FIREBOMBER, HF_ENTITY_HULK},
    {"mrroarke370.malevelon-creek-2024:pyro_trooper", HF_ENTITY_PYRO_TROOPER, HF_ENTITY_ASSAULT_RAIDER},
};

int creek_apply_roster_swaps(const HfApi* hf, HfMod* mod)
{
    size_t count = sizeof(kCreekSwaps) / sizeof(kCreekSwaps[0]);
    for (size_t i = 0; i < count; i++) {
        HfEnemySwap swap = {sizeof(HfEnemySwap)};
        swap.factions = HF_ENEMY_AUTOMATONS;
        swap.name = kCreekSwaps[i].name;
        swap.unit = kCreekSwaps[i].unit;
        swap.replacement = kCreekSwaps[i].replacement;
        swap.priority = 9;

        if (hf->add_enemy_swap(mod, &swap) != 0) {
            hf->log(mod, "creek_roster: swap %zu refused: %s", i, hf->last_log(mod));
            return 1;
        }
    }
    return 0;
}
