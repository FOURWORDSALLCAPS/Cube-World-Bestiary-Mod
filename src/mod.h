#pragma once

#include "systems/bestiary_system.h"

class Mod : public GenericMod {
private:
    BestiarySystem* bestiary;

public:
    Mod();
    ~Mod();

    void Initialize() override;
    void OnGameTick(cube::Game* game) override;
};
