//
// Created by irq3 on 21.12.2026.
//

#pragma once

#include "../game_object.hpp"
#include "glm/vec2.hpp"


class zombie : public game_object{
    int id;
    glm::vec2 pos;
public:
    zombie(glm::vec2 pos) : game_object(pos) {

    }

    void render(SDL_Renderer *renderer, const Camera &camera) const override;

    std::vector<ItemStack> getDrop() override;
};


