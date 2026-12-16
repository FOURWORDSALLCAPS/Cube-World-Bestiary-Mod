# Cube-World-Bestiary-Mod

A mod for Cube World that will list which bait tames which pet.

**Target game:** Cube World Steam **1.0.0-1**. Any hardcoded address added later assumes that build.

The catalog is empty, and loading the mod does not change which bait is accepted. Bait display names gain a same-line suffix with the creature that food is for, for example `Cotton Candy (Sheep)`, by hooking the game's item-name builder (pet food category `21`). Hovering a bait also shows a living creature preview next to the item. The dictionary keys in `item_identifier_map` are left alone. Rows are added to the catalog only after a creature race and an item id are both read in game.

![Vendor hover: Bubble Gum (Collie) with creature preview](media/vendor-collie-preview.jpg)

![Bait hover preview: Cotton Candy (Sheep)](media/bait-hover.png)
![Pancakes (Biter)](media/preview-pancakes-biter.png)
![Curry (Firebeetle)](media/preview-curry-firebeetle.png)
![Radicchio Salad (Earthcaterpillar)](media/preview-radicchio-earthcaterpillar.png)

## Installing

1. Install [Cube World Mod Launcher `1.0.0-1_7_3`](https://github.com/gijsgroenewegen/Cube-World-Mod-Launcher/releases/tag/1.0.0-1_7_3) (`CubeModLoader.fip` next to `cubeworld.exe`)
2. Build this repo (below), or take `BestiaryMod-v0.1.0.dll` from a [release](https://github.com/FOURWORDSALLCAPS/Cube-World-Bestiary-Mod/releases)
3. Place the `.dll` in the `Mods` folder next to `cubeworld.exe`
4. Launch the game and accept mods

## Building

1. `git submodule update --init` so `CWSDK/` is present
2. In Visual Studio use **Open Folder** on this repo root (the folder that contains `CMakeLists.txt` and `src/`), not on `CWSDK/`
3. Configuration **`x64-Clang-Release`** (`clang_cl_x64_x64`)
4. Build. The DLL is `out/build/x64-Clang-Release/BestiaryMod-v0.1.0.dll`

## What the code holds

- `BaitCatalog` looks up a creature race or an item. With no rows, every lookup misses.
- `BestiarySystem` installs a `GenerateItemName` hook so bait labels keep their normal name and gain a creature suffix, plus creature-preview hooks for bait hover.
- The equipped pet lives on `cube::Equipment::pet`. Summoning a pet is interaction type `CallPet`. The function that accepts a bait is not known yet.
