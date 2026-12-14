# Cube-World-Bestiary-Mod

A mod for Cube World that will list which bait tames which pet.

**Target game:** Cube World Steam **1.0.0-1**. Any hardcoded address added later assumes that build.

The catalog is empty. Loading the mod does not change taming, pets, or items. Rows are added only after a creature race and an item id are both read in game.

## Installing

1. Install [Cube World Mod Launcher](https://github.com/ChrisMiuchiz/Cube-World-Mod-Launcher)
2. Build this repo (below), or take `BestiaryMod-v0.0.1.dll` from a release once one exists
3. Place the `.dll` in the `Mods` folder next to `cubeworld.exe`
4. Launch the game and accept mods

## Building

1. `git submodule update --init` so `CWSDK/` is present
2. Open this folder in Visual Studio (2019 or newer, with Clang/LLVM)
3. Configuration **`x64-Clang-Release`**
4. Build. The DLL is `out/build/x64-Clang-Release/BestiaryMod-v0.0.1.dll`

## What the code holds

- `BaitCatalog` looks up a creature race or an item. With no rows, every lookup misses.
- `BestiarySystem` is the tick where a later check will watch an item used on a creature.
- The equipped pet lives on `cube::Equipment::pet`. Summoning a pet is interaction type `CallPet`. The function that accepts a bait is not known yet.
