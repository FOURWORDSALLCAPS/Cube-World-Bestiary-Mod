# Changelog

## [0.1.0] - 2026-12-16
- Toolchain: CWSDK **7.3** ([gijsgroenewegen/CWSDK](https://github.com/gijsgroenewegen/CWSDK) `@4709b77`) and Mod Launcher **`1.0.0-1_7_3`** (replace older `CubeModLoader.fip`)
- Pet-food name suffix only for category `21` (category `20` is the pet cage item)
- Creature Item double-draw rolled back: `20` is always the cage mesh; Draw-time Translate shrunk the Pets panel
- Living bait previews: race body for food `item.id` in hover panel (`GenerateCreatureAppearance` + `CW_DB630` scale/xy hook)

## [0.0.1] - 2026-12-15
- Adding mod
- Pet food labels show which creature they tame (`Cotton Candy (Sheep)`), via a `GenerateItemName` hook at RVA `0x1628B0` and `GetRaceName` at `0x164760`
- Accepts pet-food category `20` or `21` until one is pinned on 1.0.0-1
- Empty `BaitCatalog` until a race and item id are both confirmed in a session
