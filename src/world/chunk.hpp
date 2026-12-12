//
// Created by irq3 on 8.12.2026.
//

#pragma once

#include "SDL3/SDL.h"
#include <string>
#include <print>
#include "../utils/PerlinNoise.hpp"

struct Camera;

enum TILES {
    GRASS1,GRASS2,SAND1,SAND2,WATER1,WATER2
};

static   siv::PerlinNoise noise{2};

class Chunk {

public:
    float x{};
    float y{};
    std::string seed;
    SDL_FRect rect;
    Chunk(float dx, float dy) : x{dx}, y{dy} {
        generate();
        rect = {dx,dy,SIZE,SIZE};
        std::println("Created at X: {}, Y: {}",dx,dy);

    }
    Chunk(float dx, float dy, const std::string& seed) : x{dx}, y{dy},seed(seed) {
        generate(seed);
        rect = {dx,dy,SIZE,SIZE};
    }

    constexpr static int SIZE = 32;
    constexpr static int TILE_SIZE = 32;
    constexpr static int CHUNK_SIZE=SIZE*TILE_SIZE;

    void render(SDL_Renderer *renderer, Camera &camera) const;

    [[nodiscard]] bool hasSameCords(const Chunk& chunk) const;
private:
    void generate();
    void generate(std::string s);
    static TILES generateTile(float dx, float dy);
    TILES tiles_[SIZE][SIZE] = {};

};
