#include "creature_preview.h"

#include <cstring>

#include "../../CWSDK/cwsdk.h"

namespace {

constexpr char kPetFoodCategory = 21;
constexpr size_t kFarJmpSize = 14;
constexpr int kMaxCachedBodies = 48;

// Forced draw pose while our CharacterPreviewWidget is showing a body.
// Drawer ignores plasma widget scale; scale lives in CW_DB630's 6th arg.
constexpr float kDrawScale = 0.26f;
constexpr float kInPanelX = 0.35f;
constexpr float kInPanelY = 0.62f;
constexpr float kFallbackPanelW = 160.0f;
constexpr float kFallbackPanelH = 180.0f;

// High id band so preview bodies are unlikely to collide with world entities.
constexpr __int64 kPreviewCreatureIdBase = 0xB15F00000000LL;
// Passive animals — matches MegaMod EntityBehaviour::Passive.
constexpr char kPreviewHostility = 2;

using PreviewCtorFn = cube::CharacterPreviewWidget* (*)(
    cube::CharacterPreviewWidget* self,
    cube::Game* game,
    plasma::Node* node);

using CreatureDrawFn = void (*)(
    gfx::D3D11Renderer* renderer,
    cube::Creature::AnimationState* animation_state,
    float x,
    float y,
    std::int64_t a5,
    std::uint32_t scale_bits);

using DrawStringFn = float* (*)(
    cube::BaseWidget* self,
    FloatVector2* vec,
    std::wstring* text,
    float x,
    float y);

cube::CharacterPreviewWidget* g_preview = nullptr;
bool g_createFailed = false;
bool g_drawHookInstalled = false;

void* g_creatureDraw = nullptr;
unsigned char g_creatureDrawOriginal[kFarJmpSize] = {};

void* g_drawString = nullptr;
unsigned char g_drawStringOriginal[kFarJmpSize] = {};

bool g_forceDraw = false;
bool g_suppressChrome = false;
float g_forceX = 0.0f;
float g_forceY = 0.0f;
cube::Creature::AnimationState* g_forceAnim = nullptr;

// One offline body per race — regenerating on the same Creature leaves old sprites.
// Plain array (no std::map): some loaders dislike heap STL in static storage.
struct RaceBodySlot {
    int race;
    cube::Creature* body;
};
RaceBodySlot g_bodies[kMaxCachedBodies] = {};
int g_bodyCount = 0;

bool IsPetFood(const cube::Item* item) {
    return item && item->category == kPetFoodCategory;
}

// ctor leaves humanoid sprite slots; zero them so Generate does not layer races.
void ClearAnimSprites(cube::Creature* body) {
    auto& anim = body->animation_state;
    anim.face_sprite = 0;
    anim.hair_sprite = 0;
    anim.chest_sprite = 0;
    anim.unk_sprite = 0;
    anim.hands_sprite = 0;
    anim.wings_sprite = 0;
    anim.tail_sprite = 0;
    anim.feet_sprite = 0;
    anim.weapon_right_sprite = 0;
    anim.weapon_left_sprite = 0;
    anim.shoulder_sprite = 0;
    anim.neck_sprite = 0;
}

cube::Creature* FindCachedBody(int race) {
    for (int i = 0; i < g_bodyCount; ++i) {
        if (g_bodies[i].race == race && g_bodies[i].body
            && g_bodies[i].body->animation_state.creature) {
            return g_bodies[i].body;
        }
    }
    return nullptr;
}

void CacheBody(int race, cube::Creature* body) {
    if (g_bodyCount >= kMaxCachedBodies) {
        return;
    }
    g_bodies[g_bodyCount].race = race;
    g_bodies[g_bodyCount].body = body;
    ++g_bodyCount;
}

cube::Item* HoverFoodItem(cube::Game* game) {
    if (!game || !game->gui.preview_widget) {
        return nullptr;
    }
    cube::PreviewWidget* preview = game->gui.preview_widget;
    if (preview->node && preview->node->display && !preview->node->IsVisible()) {
        return nullptr;
    }
    cube::Item* item = preview->current_item ? preview->current_item : preview->target_item;
    return IsPetFood(item) ? item : nullptr;
}

void SetPreviewVisible(bool visible) {
    if (!g_preview || !g_preview->node || !g_preview->node->display) {
        return;
    }
    g_preview->node->SetVisibility(visible);
}

void PatchBytes(void* dst, const unsigned char* src, size_t size) {
    DWORD oldProtect = 0;
    VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    std::memcpy(dst, src, size);
    VirtualProtect(dst, size, oldProtect, &oldProtect);
}

void HookedCreatureDraw(
    gfx::D3D11Renderer* renderer,
    cube::Creature::AnimationState* animation_state,
    float x,
    float y,
    std::int64_t a5,
    std::uint32_t scale_bits) {
    if (g_forceDraw && animation_state && animation_state == g_forceAnim) {
        x = g_forceX;
        y = g_forceY;
        float scale = kDrawScale;
        std::memcpy(&scale_bits, &scale, sizeof(scale_bits));
    }

    PatchBytes(g_creatureDraw, g_creatureDrawOriginal, kFarJmpSize);
    reinterpret_cast<CreatureDrawFn>(g_creatureDraw)(renderer, animation_state, x, y, a5, scale_bits);
    WriteFarJMP(g_creatureDraw, reinterpret_cast<void*>(&HookedCreatureDraw));
}

// CharacterPreviewWidget::Draw paints LV / SPECIALIZATION via BaseWidget::DrawString after the mesh.
float* HookedDrawString(
    cube::BaseWidget* self,
    FloatVector2* vec,
    std::wstring* text,
    float x,
    float y) {
    if (g_suppressChrome && g_preview && self == static_cast<cube::BaseWidget*>(g_preview)) {
        return reinterpret_cast<float*>(vec);
    }

    PatchBytes(g_drawString, g_drawStringOriginal, kFarJmpSize);
    float* result = reinterpret_cast<DrawStringFn>(g_drawString)(self, vec, text, x, y);
    WriteFarJMP(g_drawString, reinterpret_cast<void*>(&HookedDrawString));
    return result;
}

bool EnsurePreviewWidget(cube::Game* game) {
    if (g_preview) {
        return true;
    }
    if (g_createFailed || !game || !game->gui.preview_widget || !game->gui.preview_widget->node) {
        g_createFailed = true;
        return false;
    }

    plasma::Node* templ = game->gui.blackwidget_node_0;
    plasma::Node* hostNode = game->gui.preview_widget->node;
    plasma::Node* parent = hostNode->parent;
    if (!parent) {
        parent = game->gui.interface_elements_node;
    }
    if (!templ || !parent) {
        g_createFailed = true;
        return false;
    }

    void* mem = ((void* (*)(size_t))CWOffset(0x392BAC))(sizeof(cube::CharacterPreviewWidget));
    if (!mem) {
        g_createFailed = true;
        return false;
    }

    plasma::Node* node = templ->CreateCopy(parent);
    if (!node) {
        ((void (*)(void*))CWOffset(0x392BE8))(mem);
        g_createFailed = true;
        return false;
    }

    auto* ctor = reinterpret_cast<PreviewCtorFn>(CWOffset(0x26EA60));
    g_preview = ctor(static_cast<cube::CharacterPreviewWidget*>(mem), game, node);
    if (!g_preview) {
        g_createFailed = true;
        return false;
    }

    SetPreviewVisible(false);
    return true;
}

// Offline preview body for bait item.id (== race). Not added to the world.
cube::Creature* EnsureRaceBody(cube::Game* game, int race) {
    if (cube::Creature* cached = FindCachedBody(race)) {
        return cached;
    }

    cube::Creature* body = cube::Creature::Create(kPreviewCreatureIdBase + race);
    if (!body) {
        return nullptr;
    }

    body->entity_data.race = static_cast<unsigned int>(race);
    body->entity_data.hostility_type = kPreviewHostility;
    body->entity_data.level = 1;
    std::memset(body->entity_data.name, 0, sizeof(body->entity_data.name));
    ClearAnimSprites(body);

    if (cube::Creature* player = game->GetPlayer()) {
        body->entity_data.position = player->entity_data.position;
        body->entity_data.current_region = player->entity_data.current_region;
    }

    // Builds AnimationState sprites for this race (same RVA CharacterStyle / factory use).
    game->host.world.GenerateCreatureAppearance(body, 0);
    body->animation_state.creature = body;
    CacheBody(race, body);
    return body;
}

void UpdateForcedDrawPose(cube::Game* game, cube::PreviewWidget* host) {
    FloatVector2 hostSize{};
    host->GetSize(&hostSize);
    float w = hostSize.x > 1.0f ? hostSize.x : kFallbackPanelW;
    float h = hostSize.y > 1.0f ? hostSize.y : kFallbackPanelH;

    float originX = static_cast<float>(game->width) * 0.55f;
    float originY = static_cast<float>(game->height) * 0.35f;
    if (host->d3d11_engine) {
        FloatVector2 rel{};
        host->GetRelativeMousePosition(&rel);
        const FloatVector2& mouse = host->d3d11_engine->mouse_position;
        originX = mouse.x - rel.x;
        originY = mouse.y - rel.y;
    }

    if (originX < -50.0f || originY < -50.0f
        || originX > static_cast<float>(game->width) + 50.0f
        || originY > static_cast<float>(game->height) + 50.0f) {
        originX = static_cast<float>(game->width) * 0.55f;
        originY = static_cast<float>(game->height) * 0.35f;
    }

    g_forceX = originX + w * kInPanelX;
    g_forceY = originY + h * kInPanelY;
}

} // namespace

void InstallCreaturePreviewHooks() {
    if (g_drawHookInstalled) {
        return;
    }
    g_creatureDraw = CWOffset(0xDB630);
    std::memcpy(g_creatureDrawOriginal, g_creatureDraw, kFarJmpSize);
    WriteFarJMP(g_creatureDraw, reinterpret_cast<void*>(&HookedCreatureDraw));

    g_drawString = CWOffset(0x269210);
    std::memcpy(g_drawStringOriginal, g_drawString, kFarJmpSize);
    WriteFarJMP(g_drawString, reinterpret_cast<void*>(&HookedDrawString));

    g_drawHookInstalled = true;
}

void PollCreaturePreview(cube::Game* game) {
    g_forceDraw = false;
    g_suppressChrome = false;
    g_forceAnim = nullptr;

    if (!game || !game->host.running) {
        SetPreviewVisible(false);
        return;
    }

    cube::Item* food = HoverFoodItem(game);
    if (!food) {
        SetPreviewVisible(false);
        if (g_preview) {
            g_preview->creature = nullptr;
        }
        return;
    }

    if (!EnsurePreviewWidget(game)) {
        return;
    }

    cube::Creature* body = EnsureRaceBody(game, food->id);
    if (!body || !body->animation_state.creature) {
        SetPreviewVisible(false);
        return;
    }

    g_preview->game = game;
    g_preview->creature = body;
    UpdateForcedDrawPose(game, game->gui.preview_widget);
    g_forceAnim = &body->animation_state;
    g_forceDraw = true;
    g_suppressChrome = true;
    SetPreviewVisible(true);
}
