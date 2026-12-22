//
// Created by irq3 on 6.12.2026.
//

#include "game.hpp"
#include "SDL3/SDL.h"
#include "utils/textureUtils.hpp"
#include "Texture_atlas.hpp"
#include "world/chunk.hpp"
#include <print>
#include <RmlUi/Core.h>

#include "objects/enemies/zombie.hpp"
#include "rml/backends/RmlUi_Platform_SDL.h"
#include "rml/backends/RmlUi_Backend_SDL_SDLrenderer.cpp"
#include "RmlUi/Core/Core.h"
#include "RmlUi/Debugger/Debugger.h"

void game::run() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,"Error with initing: %s",SDL_GetError());
    }

    window_ = SDL_CreateWindow(game::NAME.c_str(), game::WIDTH,game::HEIGHT, SDL_WINDOW_RESIZABLE);
    if (window_ == nullptr) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Cannot create a window: %s", SDL_GetError());
        SDL_Quit();
        return;
    }

    renderer_ = SDL_CreateRenderer(window_,nullptr);
    SDL_SetRenderLogicalPresentation(
        renderer_, 1920, 1080,
        SDL_LOGICAL_PRESENTATION_STRETCH);

    if (renderer_ == nullptr) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Cannot create a renderer: %s", SDL_GetError());
        SDL_Quit();
        return;
    }

    Texture_atlas::atlas().load("assets/spritebatch.png",renderer_);
    this->texture_ = loadTexture("assets/file.png",renderer_);
    world_ = {200,200};
    running = true;
    lastTime = SDL_GetTicksNS();

    initUi();
    while (running) {
        Uint64 currentTime = SDL_GetTicksNS();
        float delta = static_cast<float>(currentTime-lastTime)/SDL_NS_PER_SECOND;
        lastTime = currentTime;
        if (delta > 0.1) {
            delta = 0.1;
        }

        update(delta);
        draw(delta);

        if (inventory) {
            menu = true;
        }
    }
    Rml::Shutdown();
    render_interface.reset();
    SDL_DestroyWindow(window_);
    SDL_DestroyRenderer(renderer_);
    SDL_Quit();
}

void game::initUi() {

    system_interface.SetWindow(window_);
    render_interface = std::make_unique<RenderInterface_SDL>(renderer_);

    Rml::SetSystemInterface(&system_interface);
    Rml::SetRenderInterface(render_interface.get());
    Rml::Initialise();

    int w = 0, h = 0;
    SDL_GetWindowSize(window_, &w, &h);
    rml_context_ = Rml::CreateContext("main", Rml::Vector2i(w, h));
    rml_context_->SetDensityIndependentPixelRatio(SDL_GetWindowDisplayScale(window_));

    Rml::Debugger::Initialise(rml_context_);
    Rml::LoadFontFace("assets/ui/Poppins.ttf");

    Rml::DataModelConstructor constructor = rml_context_->CreateDataModel("gameData");
    constructor.Bind("health", &player_.health);
    constructor.Bind("lvl", &player_.lvl);
    dataUi = constructor.GetModelHandle();
    inventoryUi = rml_context_->LoadDocument("assets/ui/inventory.rml");
    menu_doc_ = rml_context_->LoadDocument("assets/ui/ui.rml");
    if (menu_doc_) menu_doc_->Show();

}


void game::update(float delta) {
    while (SDL_PollEvent(&event_)) {

        if (event_.type == SDL_EVENT_QUIT) {
            running = false;
        }
        if (event_.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
        {
            const int mouse_button = RmlSDL::ConvertMouseButton(event_.button.button);
            if (mouse_button >= 0)
            {
                const int key_modifier_state = RmlSDL::GetKeyModifierState();
                rml_context_->ProcessMouseButtonDown(mouse_button, key_modifier_state);
            }
        }
        if (event_.type==SDL_EVENT_KEY_UP) {
            if (event_.key.scancode==SDL_SCANCODE_F8) {
                Rml::Debugger::SetVisible(!Rml::Debugger::IsVisible());
                menu = !menu;
            }
            if (event_.key.scancode==SDL_SCANCODE_I) {
                inventory = !inventory;
            }
            if (event_.key.scancode==SDL_SCANCODE_K) {
                if (!debug) return;
                auto zmb = zombie{{player_.pos.x-200,player_.pos.y-200}};
                world_->enemies.push_back(std::make_unique<zombie>(zmb));
            }
        }
        if (menu) {
            RmlSDL::InputEventHandler(rml_context_, window_, event_);
        }

    }
    player_.update(delta,camera_,world_.value());
    world_.value().generateMore(player_.pos);
}

void game::draw(float delta) {
    rml_context_->Update();
    SDL_SetRenderDrawColor(renderer_,100,50,30,SDL_ALPHA_OPAQUE_FLOAT);
    SDL_RenderClear(renderer_);


    world_.value().update(delta,renderer_,camera_,player_);
    player_.render(renderer_,camera_);
    SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);
    if (debug) {
        SDL_RenderDebugTextFormat(renderer_, 24.0f, 24.0f, "Chunks: %llu",(unsigned long long) world_.value().chunks.size());
        SDL_RenderDebugTextFormat(renderer_, 24.0f, 48.0f, "Velocity: %llu : %llu",(unsigned long long) player_.velocity.x, (unsigned long long) player_.velocity.y);
    }
    render_interface->BeginFrame();
    rml_context_->Render();
    render_interface->EndFrame();
    SDL_RenderPresent(renderer_);
    if (inventory && !inventoryUi->IsVisible()) {
        inventoryUi->Show();
    }
    if (!inventory && inventoryUi->IsVisible()) {
        inventoryUi->Hide();
        menu = false;
    }

}
