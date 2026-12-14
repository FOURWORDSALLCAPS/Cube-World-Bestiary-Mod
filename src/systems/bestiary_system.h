#pragma once

#include "../../CWSDK/cwsdk.h"
#include "../catalog/bait_catalog.h"

class BestiarySystem {
public:
    void Initialize();
    void Update(cube::Game* game, cube::Creature* player);

    const BaitCatalog& Catalog() const { return catalog; }

private:
    BaitCatalog catalog;
};
