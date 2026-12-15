#include "mod.h"

Mod::Mod()
    : bestiary(nullptr) {
}

Mod::~Mod() {
    delete bestiary;
}

void Mod::Initialize() {
    if (!bestiary) {
        bestiary = new BestiarySystem();
    }
    bestiary->Initialize();
}

void Mod::OnGameTick(cube::Game* game) {
    if (!game || !bestiary) {
        return;
    }
    cube::Creature* player = game->GetPlayer();
    if (!player) {
        return;
    }
    bestiary->Update(game, player);
}
