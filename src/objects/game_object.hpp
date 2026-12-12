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
    float width{32.f};
    float height{32.f};
    virtual ~game_object() = default;

    int animationKey{};
    std::vector<TEXTURES::TEXTURE> textures;

    glm::vec2 pos;

    void render(SDL_Renderer* renderer, const Camera &camera) const;
};


