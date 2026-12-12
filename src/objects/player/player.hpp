//
// Created by irq3 on 9.12.2026.
//

#pragma once

#include "../game_object.hpp"
#include "glm/vec2.hpp"

struct Camera;

class Player : public game_object{
    glm::vec2 velocity;

public:
    Player(glm::vec2 pos_) {
        this->pos = pos_;
        init();
    }
    static constexpr int MAX_SPEED = 1000;
    static constexpr int SPEED=500;

    void update(float delta, Camera& camera);
    void draw(SDL_Renderer* renderer, const Camera &camera) const;
    void getInput();
    void init();
};
