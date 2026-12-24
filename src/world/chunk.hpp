//
// Created by irq3 on 8.12.2026.
//

#pragma once

#include "SDL3/SDL.h"
#include <string>
#include <print>
#include <random>
#include <memory>
#include "../objects/GameObject.hpp"
#include "../utils/PerlinNoise.hpp"
#include <climits>
#include <utility>

struct Camera;

enum TILES {
    GRASS1,GRASS2,SAND1,SAND2,WATER1,WATER2,UNKNOWN
};


class Player;

class Chunk {
    std::optional<siv::PerlinNoise> noise;

    int toInt(std::string &s) {
        int a =0;
        for (char c : s) {
            a=(a+('a'-c))%INT_MAX;
        }
        return a;
    }

public:
    std::mt19937 mt{1928};

    float x{};
    float y{};
    std::string seed;
    SDL_FRect rect;
    std::vector<std::unique_ptr<GameObject>> objects;

    Chunk(float dx, float dy) : x{dx}, y{dy} {
        noise.emplace(4);
        generate();
        rect = {dx,dy,SIZE,SIZE};
        std::println("Created at X: {}, Y: {}",dx,dy);

    }

    Chunk(float dx, float dy, std::string  seed) : x{dx}, y{dy},seed(std::move(seed)) {
        noise.emplace(toInt(this->seed));
        rect = {dx,dy,SIZE,SIZE};
    }

    constexpr static int SIZE = 32;
    constexpr static int TILE_SIZE = 32;
    constexpr static int CHUNK_SIZE=SIZE*TILE_SIZE;

    void render(SDL_Renderer *renderer, Camera &camera) const;
    void render_objects(SDL_Renderer *renderer, Camera &camera, Player& player);
    [[nodiscard]] bool hasSameCords(const Chunk& chunk) const;
    [[nodiscard]] TILES getTile(glm::vec2 pos) const;
    [[nodiscard]] static glm::vec2 toTiles(glm::vec2 pos);
    void changeTest(glm::vec2 pos);
private:
    void generate();
     TILES generateTile(float dx, float dy);
    TILES tiles_[SIZE][SIZE] = {};

};
