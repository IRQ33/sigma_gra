//
// Created by irq3 on 8.12.2026.
//


#pragma once
#include <vector>
#include "chunk.hpp"
#include "glm/vec2.hpp"
#include <print>

#include "../objects/player/player.hpp"

struct Camera;

class World {
    float x,y;
    glm::vec2 lastPos{1e9f, 1e9f};

    void generate();
public:
    std::vector<Chunk> chunks{};

    World(float dx, float dy):x{dx},y{dy} {
        generateMore({dx,dy});
        std::println("init");
    }
    void update(float delta, SDL_Renderer *renderer, Camera &camera) const;
    void draw(SDL_Renderer* r);
    void generateMore(glm::vec2 pos);

    static constexpr int RENDER_DISTANCE=2;
};


