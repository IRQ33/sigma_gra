//
// Created by irq3 on 6.12.2026.
//

#pragma once
#include <cmath>
#include <optional>
#include <string>
#include <SDL3/SDL.h>
#include <RmlUi/Core.h>


#include "RmlUi_Platform_SDL.h"
#include "RmlUi_Renderer_SDL.h"
#include "objects/game_object.hpp"
#include "objects/player/player.hpp"
#include "world/world.hpp"

namespace Rml {
    class ElementDocument;
}

struct Camera {
    glm::vec2 pos;
    glm::vec2 size;
    float zoom = 1.0f;

    glm::vec2 worldToScreen(glm::vec2 w) const {
        return (w - pos) * zoom;
    }
    glm::vec2 toRenderer() const {
        return {std::round(pos.x),std::round(pos.y)};
    }
};

struct PlayerData {
    int health;
    int level;
};

class game {
    bool debug = true;
    bool menu = false;
    bool inventory = false;
    Uint64 lastTime;
    constexpr static std::string NAME = "GAME";
    constexpr static int WIDTH = 1920;
    constexpr static int HEIGHT = 1080;
    SDL_Window*window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    SDL_Event event_;
    SDL_Texture* texture_ = nullptr;
    bool running{};
    void update(float delta);
    void draw(float delta);
    std::optional<World> world_;
    Camera camera_{glm::vec2{0,0},glm::vec2{WIDTH,HEIGHT}};
    Player player_ {{0,0},&debug,&menu};
    SystemInterface_SDL system_interface;
    std::unique_ptr<RenderInterface_SDL> render_interface;
    Rml::Context*                        rml_context_ = nullptr;
    Rml::ElementDocument*                menu_doc_    = nullptr;
    Rml::ElementDocument* inventoryUi = nullptr;
    Rml::DataModelHandle dataUi;
    Rml::DataModelHandle dataInventory;

    void initUi();
public:

    void run();
};


