#pragma once

namespace cube {
class Game;
}

void InstallCreaturePreviewHooks();

// On pet-food hover: CharacterPreviewWidget shows a race body for item.id
// (not the player). CW_DB630 hook keeps scale/pose inside the hover panel.
void PollCreaturePreview(cube::Game* game);
