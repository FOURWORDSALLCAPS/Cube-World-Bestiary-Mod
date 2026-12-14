#include "bait_catalog.h"

// No pairs are confirmed yet, so every lookup misses.
// When the first pair is read in game, scan a static table of { race, itemCategory, itemId }.

const BaitEntry* BaitCatalog::FindByRace(unsigned int /*race*/) const {
    return nullptr;
}

const BaitEntry* BaitCatalog::FindByItem(char /*itemCategory*/, int /*itemId*/) const {
    return nullptr;
}
