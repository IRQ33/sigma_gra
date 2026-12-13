//
// Created by irq3 on 7.12.2026.
//

#pragma once

#include <vector>
#include "../Texture_atlas.hpp"
#include "glm/vec2.hpp"

struct Camera;

class game_object {
public:
    game_object(glm::vec2 pos):pos(pos) {

    }
    float width{32.f};
    float height{32.f};
    virtual ~game_object() = default;
    int health;

    int animationKey{};
    std::vector<TEXTURES::TEXTURE> textures;

    glm::vec2 pos;

    virtual void render(SDL_Renderer* renderer, const Camera &camera) const=0;
    void basic_render(SDL_Renderer* renderer, const Camera &camera) const;
    bool isDead() const;

};


