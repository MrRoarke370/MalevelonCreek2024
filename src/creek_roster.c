/* MalevelonCreek2024 v2.1.0 - Pre-April 2 Automaton enemy roster swaps */
#include "creek_tuning.h"

typedef struct CreekSwapDef {
    const char* name;
    uint64_t unit;
    uint64_t replacement;
} CreekSwapDef;

static const CreekSwapDef kCreekSwaps[] = {
    {"mrroarke370.malevelon-creek-2024:barrager_tank", HF_ENTITY_BARRAGER_TANK, HF_ENTITY_SHREDDER_TANK},
    {"mrroarke370.malevelon-creek-2024:war_strider", HF_ENTITY_WAR_STRIDER, HF_ENTITY_SHREDDER_TANK},
    {"mrroarke370.malevelon-creek-2024:gunship", HF_ENTITY_GUNSHIP, HF_ENTITY_BRAWLER},
    {"mrroarke370.malevelon-creek-2024:reinforced_strider", HF_ENTITY_REINFORCED_SCOUT_STRIDER, HF_ENTITY_SCOUT_STRIDER},
    {"mrroarke370.malevelon-creek-2024:conflag_dev", HF_ENTITY_CONFLAGRATION_DEVASTATOR, HF_ENTITY_BRAWLER},
    {"mrroarke370.malevelon-creek-2024:pyro_trooper", HF_ENTITY_PYRO_TROOPER, HF_ENTITY_BRAWLER},
};

static int creek_preload_unit(const HfApi* hf, HfMod* mod, const char* name, uint64_t unit)
{
    HfEnemy preload = {0};
    preload.size = sizeof(HfEnemy);
    preload.factions = HF_ENEMY_AUTOMATONS;
    preload.name = name;
    preload.unit = unit;
    preload.group = "mrroarke370/malevelon-creek-2024/preload";
    for (int i = 0; i < HF_ENEMY_LEVELS; i++) preload.weights[i] = 1.0f;
    preload.flags = HF_ENEMY_ALWAYS_LOADED;
    return hf->add_enemy(mod, &preload);
}

int creek_apply_roster_swaps(const HfApi* hf, HfMod* mod)
{
    if (creek_preload_unit(hf, mod, "mrroarke370.malevelon-creek-2024:preload_tank", HF_ENTITY_SHREDDER_TANK) != 0) return 1;
    if (creek_preload_unit(hf, mod, "mrroarke370.malevelon-creek-2024:preload_brawler", HF_ENTITY_BRAWLER) != 0) return 1;
    if (creek_preload_unit(hf, mod, "mrroarke370.malevelon-creek-2024:preload_strider", HF_ENTITY_SCOUT_STRIDER) != 0) return 1;

    size_t count = sizeof(kCreekSwaps) / sizeof(kCreekSwaps[0]);
    for (size_t i = 0; i < count; i++) {
        HfEnemySwap swap = {0};
        swap.size = sizeof(HfEnemySwap);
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
