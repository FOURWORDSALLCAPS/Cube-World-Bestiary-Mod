#pragma once

#include "bait_entry.h"

// Lookups miss until a row exists. Callers must treat null as "not confirmed", not as "no bait".
class BaitCatalog {
public:
    const BaitEntry* FindByRace(unsigned int race) const;
    const BaitEntry* FindByItem(char itemCategory, int itemId) const;
};
