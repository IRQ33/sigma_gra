//
// Created by irq3 on 6.12.2026.
//

#include "game.hpp"
#include "SDL3/SDL.h"
#include "utils/textureUtils.hpp"
#include "Texture_atlas.hpp"
#include "world/chunk.hpp"
#include <print>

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

    while (running) {
        Uint64 currentTime = SDL_GetTicksNS();
        float delta = static_cast<float>(currentTime-lastTime)/SDL_NS_PER_SECOND;
        lastTime = currentTime;
        if (delta > 0.1) {
            delta = 0.1;
        }

        update(delta);
        draw(delta);
    }
    SDL_DestroyWindow(window_);
    SDL_DestroyRenderer(renderer_);
    SDL_Quit();
}

void game::update(float delta) {
    while (SDL_PollEvent(&event_)) {

        if (event_.type == SDL_EVENT_QUIT) {
            running = false;
        }
        if (event_.type == SDL_EVENT_KEY_DOWN) {
        }
    }
    player_.update(delta,camera_,world_.value());
    world_.value().generateMore(player_.pos);
}

void game::draw(float delta) {
    SDL_SetRenderDrawColor(renderer_,100,50,30,SDL_ALPHA_OPAQUE_FLOAT);
    SDL_RenderClear(renderer_);

    world_.value().update(delta,renderer_,camera_);
    player_.render(renderer_,camera_);
    SDL_SetRenderDrawColor(renderer_, 255, 255, 255, 255);
    if (debug) {
        SDL_RenderDebugTextFormat(renderer_, 24.0f, 24.0f, "Chunks: %llu",(unsigned long long) world_.value().chunks.size());
        SDL_RenderDebugTextFormat(renderer_, 24.0f, 48.0f, "Velocity: %llu : %llu",(unsigned long long) player_.velocity.x, (unsigned long long) player_.velocity.y);
    }
    SDL_RenderPresent(renderer_);

}
