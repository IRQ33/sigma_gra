//
// Created by irq3 on 8.12.2026.
//


#pragma once
#include <vector>
#include "chunk.hpp"
#include "glm/vec2.hpp"
#include <print>
#include <unordered_set>

#include "../objects/player/player.hpp"

struct Camera;

static std::unordered_set<TILES> cannotGo = {
    TILES::WATER1, TILES::WATER2, TILES::UNKNOWN
};

class World {
    float x,y;
    glm::vec2 lastPos{1e9f, 1e9f};

public:
    std::vector<Chunk> chunks{};
    std::vector<std::unique_ptr<game_object>> enemies;

    World(float dx, float dy):x{dx},y{dy} {
        generateMore({dx,dy});
        std::println("init");
    }
    void update(float delta, SDL_Renderer *renderer, Camera &camera, Player& player);
    void generateMore(glm::vec2 pos);
    Chunk* getChunkPos(glm::vec2 pos);
    TILES getTile(glm::vec2 pos) const;


    [[nodiscard]] game_object* get_closest(glm::vec2 pos, float radius) const;
    [[nodiscard]] bool canGo(glm::vec2 pos, glm::vec2 size);
    void moveEntity(const std::unique_ptr<game_object> &obj, Chunk& currentChunk, Chunk& nextChunk);

    static constexpr int RENDER_DISTANCE=2;
};


