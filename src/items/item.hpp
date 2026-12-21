//
// Created by irq3 on 18.12.2026.
//

#pragma once

#include <string>
#include <SDL3/SDL.h>

#include "../Texture_atlas.hpp"
#include "glm/vec2.hpp"


class item {

    TEXTURES::TEXTURE texture;

public:
    int stacking{100};
    std::string name;
    int damage{5};
    bool eatable{false};
    item(std::string name_, TEXTURES::TEXTURE texture_): name{std::move(name_)}, texture(texture_) {

    }

    item& setDamage(const int damage_) {
        this->damage = damage_;
        return *this;
    }

    item& setStacking(const int stack_) {
        this->stacking = stack_;
        return *this;
    }
    item& setEatable(const bool eatable_) {
        this->eatable = eatable_;
        return *this;
    }

    void render(SDL_Renderer* renderer, glm::vec2 pos);
};

struct ItemStack {
    item* item_{nullptr};
    int amount{0};
};