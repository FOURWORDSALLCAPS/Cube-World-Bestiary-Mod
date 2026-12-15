#include "bestiary_system.h"

#include "../ui/bait_tooltip.h"
#include "../ui/creature_preview.h"

void BestiarySystem::Initialize() {
    // Name rewrite happens inside GenerateItemName. Do not edit item_identifier_map.
    InstallBaitNameHook();
    InstallCreaturePreviewHooks();
}

void BestiarySystem::Update(cube::Game* game, cube::Creature* /*player*/) {
    PollCreaturePreview(game);
}
