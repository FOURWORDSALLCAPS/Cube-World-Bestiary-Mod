#pragma once

// One confirmed pair: this creature race is tamed by this item.
// A female or alternate form stays its own race id until a session shows they share a bait.
struct BaitEntry {
    unsigned int race;
    char itemCategory;
    int itemId;
};
