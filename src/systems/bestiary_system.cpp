#include "bestiary_system.h"

#include "../ui/bait_tooltip.h"

void BestiarySystem::Initialize() {
    // Name rewrite happens inside GenerateItemName. Do not edit item_identifier_map.
    InstallBaitNameHook();
}

void BestiarySystem::Update(cube::Game* /*game*/, cube::Creature* /*player*/) {
    // Idle until an item use on a creature can be seen from this tick.
}
