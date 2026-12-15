#include "bait_tooltip.h"

#include <cstring>

#include "../../CWSDK/cwsdk.h"

namespace {

constexpr size_t kFarJmpSize = 14;
// Steam lists pet food as 21; older dumps used 20. Accept both until a session pins one.
constexpr char kPetFoodCategoryA = 20;
constexpr char kPetFoodCategoryB = 21;

using GenerateItemNameFn = std::wstring* (*)(cube::Speech* speech, std::wstring* out, cube::Item* item);

bool g_hookInstalled = false;
unsigned char g_originalBytes[kFarJmpSize] = {};
void* g_generateItemName = nullptr;

bool IsPetFood(const cube::Item* item) {
    if (!item) {
        return false;
    }
    return item->category == kPetFoodCategoryA || item->category == kPetFoodCategoryB;
}

bool AlreadyAnnotated(const std::wstring& label, const std::wstring& creatureName) {
    const std::wstring suffix = L" (" + creatureName + L")";
    return label.size() >= suffix.size()
        && label.compare(label.size() - suffix.size(), suffix.size(), suffix) == 0;
}

void PatchOriginalBytes() {
    DWORD oldProtect = 0;
    VirtualProtect(g_generateItemName, kFarJmpSize, PAGE_EXECUTE_READWRITE, &oldProtect);
    std::memcpy(g_generateItemName, g_originalBytes, kFarJmpSize);
    VirtualProtect(g_generateItemName, kFarJmpSize, oldProtect, &oldProtect);
}

std::wstring* HookedGenerateItemName(cube::Speech* speech, std::wstring* out, cube::Item* item) {
    // Temporarily restore the game bytes so we can call into the real body.
    PatchOriginalBytes();
    auto* result = reinterpret_cast<GenerateItemNameFn>(g_generateItemName)(speech, out, item);
    WriteFarJMP(g_generateItemName, reinterpret_cast<void*>(&HookedGenerateItemName));

    if (!speech || !out || !IsPetFood(item)) {
        return result;
    }

    std::wstring creatureName;
    speech->GetRaceName(&creatureName, item->id);
    if (creatureName.empty() || AlreadyAnnotated(*out, creatureName)) {
        return result;
    }

    out->append(L" (");
    out->append(creatureName);
    out->append(L")");
    return result;
}

} // namespace

void InstallBaitNameHook() {
    if (g_hookInstalled) {
        return;
    }

    g_generateItemName = CWOffset(0x1628B0);
    std::memcpy(g_originalBytes, g_generateItemName, kFarJmpSize);
    WriteFarJMP(g_generateItemName, reinterpret_cast<void*>(&HookedGenerateItemName));
    g_hookInstalled = true;
}
