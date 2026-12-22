//
// Created by irq3 on 8.12.2026.
//

#include "world.hpp"
#include "../game.hpp"
#include <cmath>
#include <print>

#include "../objects/enemies/zombie.hpp"
#include "glm/common.hpp"


glm::vec2 toChunk(glm::vec2 vec);
bool contains(std::vector<Chunk>& chunks_, float dx, float dy);
const Chunk* getChunk(glm::vec2 pos, const World* world);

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

void World::update(float delta, SDL_Renderer *renderer, Camera &camera, Player& player)  {
    for (const Chunk& c : chunks) {
        c.render(renderer,camera);
    }
    for (auto& c :chunks) {
        c.render_objects(renderer,camera,player);
    }

    for (auto& e : enemies) {
        e->render(renderer,camera);
        if (auto z = dynamic_cast<zombie*>(e.get())) {
            z->update(player,this,delta);
        }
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

game_object *World::get_closest(glm::vec2 pos, float radius) const {
    auto chunk = getChunk(pos,this);

    for (const auto &obj : chunk->objects) {
        if (std::abs(obj->pos.x-pos.x)<=radius && std::abs(obj->pos.y-pos.y)<=radius ) {
            return obj.get();
        }
    }
    return nullptr;
}


bool World::canGo(glm::vec2 pos, glm::vec2 size) {
    const glm::vec2 points[] = {
        {pos.x, pos.y},
        {pos.x + size.x-10, pos.y},
        {pos.x, pos.y +size.y-10},
        {pos.x + size.x-10, pos.y + size.y-10},
    };

    for (const auto& p : points) {
        auto chunk = getChunkPos(p);
        if (chunk == nullptr) continue;
        if (cannotGo.contains(chunk->getTile(p))) {
                return false;
        }
    }
    return true;
}

Chunk* World::getChunkPos(glm::vec2 pos) {
    const auto posVec = toChunk(pos)* static_cast<float>(Chunk::CHUNK_SIZE); ;

    for (auto& chunk : this->chunks) {
        if (chunk.x == posVec.x && chunk.y == posVec.y) {
            return &chunk;
        }
    }

    return nullptr;
}


//Deprecated and useless
void World::moveEntity(const std::unique_ptr<game_object> &obj, Chunk &currentChunk, Chunk &nextChunk) {
    for (int i =0; i<currentChunk.objects.size();i++) {
        if (auto& ptr = currentChunk.objects.at(i); obj==ptr) {
            nextChunk.objects.push_back(std::move(ptr));
            currentChunk.objects.erase(currentChunk.objects.begin()+i);

            const float x1 =currentChunk.x,y1=currentChunk.y;
            const float x2 = nextChunk.x, y2 = nextChunk.y;
            float dx = x2-x1;
            float dy = y2-y1;
            if (dy<0) {
                this->y = currentChunk.y+Chunk::CHUNK_SIZE;
            }else {
                this->y = currentChunk.y;
            }
            if (dx<0) {
                this->x = currentChunk.x+Chunk::CHUNK_SIZE;
            }else {
                this->x = currentChunk.x;
            }

            break;
        }
    }
}


const Chunk* getChunk(glm::vec2 pos, const World* world) {
    const auto posVec = toChunk(pos)* static_cast<float>(Chunk::CHUNK_SIZE); ;

    for (const auto& chunk : world->chunks) {
        if (chunk.x == posVec.x && chunk.y == posVec.y) {
            return &chunk;
        }
    }

    return nullptr;
}

TILES World::getTile(glm::vec2 pos) const {
    auto chunk = getChunk(pos,this);
    if (chunk==nullptr) {
        return TILES::UNKNOWN;
    }
    return chunk->getTile(pos);
}
