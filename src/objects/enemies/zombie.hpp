//
// Created by irq3 on 21.12.2026.
//

#pragma once

#include "../game_object.hpp"
#include "../IHittable.hpp"
#include "glm/vec2.hpp"

class Player;

class zombie : public game_object, IHittable{
    int id;
    Player* p;
    static constexpr int SPEED=80;
    static constexpr int RANGE =80;
    std::vector<NodeBase> path;
    std::size_t nextStep = 0;
    float repathTimer = 0.f;
public:
    zombie(glm::vec2 pos) : game_object(pos) {
        textures.push_back(TEXTURES::TEXTURE::ZOMBIE1);
        this->pos = pos;
        this->animationKey=0;
        this->height = 32;
        this->width = 32;
    }

    void render(SDL_Renderer *renderer, const Camera &camera) const override;
    void update(Player& p, World* world, float dt);
    void hit() override;
    void goToPlayer();
    std::vector<ItemStack> getDrop() override;

};


