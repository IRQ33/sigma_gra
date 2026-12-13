//
// Created by irq3 on 8.12.2026.
//

#include "world.hpp"
#include "../game.hpp"
#include <cmath>

#include "glm/common.hpp"

glm::vec2 toChunk(glm::vec2 vec);
bool contains(std::vector<Chunk>& chunks_, float dx, float dy);

// void World::generate() {
//     float baseX = (int)std::round(y)%Chunk::CHUNK_SIZE;
//     float baseY = (int)std::round(x)%Chunk::CHUNK_SIZE;
//     for (int i=-RENDER_DISTANCE;i<RENDER_DISTANCE;i++) {
//         for (int j=-RENDER_DISTANCE;j<RENDER_DISTANCE;j++) {
//             chunks.emplace_back(
//                 (this->x-baseX)+(i-RENDER_DISTANCE/2)*Chunk::CHUNK_SIZE,
//                 (this->y-baseY)+(j-RENDER_DISTANCE/2)*Chunk::CHUNK_SIZE);
//         }
//     }
// }

void World::generateMore(glm::vec2 pos) {
    glm::ivec2 newC = toChunk(pos);
    glm::ivec2 oldC = toChunk(lastPos);
    if (newC == oldC) return;


    for (int i =-RENDER_DISTANCE/2; i<=RENDER_DISTANCE/2;i++) {
        for (int j=-RENDER_DISTANCE/2; j<=RENDER_DISTANCE/2;j++) {

            auto dx = (newC.x+i)*Chunk::CHUNK_SIZE;
            auto dy = (newC.y+j)*Chunk::CHUNK_SIZE;

            if (!contains(chunks,dx,dy)) {
                chunks.emplace_back(dx,dy);
            }
        }
    }

    std::erase_if(chunks, [&](const Chunk& c) {
    glm::ivec2 cc = toChunk({c.x, c.y});
    glm::ivec2 d = glm::abs(cc - newC);
    return std::max(d.x, d.y) > RENDER_DISTANCE;
});
    lastPos = pos;
}

void World::update(float delta, SDL_Renderer *renderer, Camera &camera) const {
    for (const Chunk& c : chunks) {
        c.render(renderer,camera);
    }
    for (const Chunk& c :chunks) {
        c.render_objects(renderer,camera);
    }
}

glm::vec2 toChunk(glm::vec2 vec) {
    return glm::vec2{std::floor(vec.x/Chunk::CHUNK_SIZE),
                    std::floor(vec.y/Chunk::CHUNK_SIZE)};
}

bool contains(std::vector<Chunk>& chunks_, float dx, float dy) {
    for (Chunk& chunk_c : chunks_) {
        if (chunk_c.x==dx && chunk_c.y==dy) return true;
    }
    return false;
}