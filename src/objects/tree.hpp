//
// Created by irq3 on 12.12.2026.
//

#pragma once
#include "game_object.hpp"
#include "IHittable.hpp"

class tree : public game_object, public IHittable{
public:
    static constexpr int HEIGHT = 64;
    tree(glm::vec2 pos_) : game_object(pos_) {
        this->height= HEIGHT;
        this->pos = pos_;
        textures.push_back(TEXTURES::TEXTURE::TREE_PART1);
        textures.push_back(TEXTURES::TEXTURE::TREE_PART2);
        this->health = 10;
    }

    void render(SDL_Renderer *renderer, const Camera &camera) const override;
    void draw(SDL_Renderer* renderer, const Camera &camera) const;
    void hit() override;
    std::vector<ItemStack> getDrop() override;
};


