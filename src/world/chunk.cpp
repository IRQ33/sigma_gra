//
// Created by irq3 on 8.12.2026.
//

#include "chunk.hpp"

#include "../game.hpp"
#include "../Texture_atlas.hpp"
#include "../utils/PerlinNoise.hpp"

SDL_FRect& getTexture(TILES tiles) {
    TEXTURES::TEXTURE texture_;
    switch (tiles) {
        case TILES::GRASS1:
            texture_ = TEXTURES::TEXTURE::GRASS1;
        break;
        case TILES::GRASS2:
            texture_ = TEXTURES::TEXTURE::GRASS2;
            break;
        case TILES::SAND1:
            texture_ = TEXTURES::TEXTURE::SAND1;
            break;
        case TILES::SAND2:
            texture_ = TEXTURES::TEXTURE::SAND2;
            break;
        case TILES::WATER1:
            texture_ = TEXTURES::TEXTURE::WATER1;
            break;
        case TILES::WATER2:
            texture_ = TEXTURES::TEXTURE::WATER2;
            break;
    }

    return Texture_atlas::atlas().textures_[texture_];
}

void Chunk::render(SDL_Renderer *renderer, Camera& camera) const {
    auto pos = camera.toRenderer();
    for (int dx = 0; dx < SIZE; dx++) {
        for (int dy = 0; dy < SIZE; dy++) {
            SDL_FRect dst{
                x + dx * TILE_SIZE - pos.x,
                y + dy * TILE_SIZE - pos.y,
                TILE_SIZE, TILE_SIZE
            };
            SDL_RenderTexture(renderer, Texture_atlas::atlas().getTexture(),
                              &getTexture(tiles_[dx][dy]), &dst);
        }
    }
}

void Chunk::generate() {
    const int baseX = static_cast<int>(x)/TILE_SIZE;
    const int baseY = static_cast<int>(y)/TILE_SIZE;
    for (int dx=0;dx<SIZE;dx++) {
        for (int dy=0;dy<SIZE;dy++) {
            this->tiles_[dx][dy] = generateTile(dx+baseX,dy+baseY);
        }
    }
}
void Chunk::generate(std::string s) {
    for (int dx=0;dx<SIZE;dx++) {
        for (int dy=0;dy<SIZE;dy++) {
            this->tiles_[dx][dy] = generateTile(dx+this->x,dy+this->y);
        }
    }
}

TILES Chunk::generateTile(float dx, float dy) {
    float n = noise.octave2D_01(dx * 0.05f, dy * 0.05f, 4);
    if (n < 0.35f) return WATER1;
    if (n < 0.42f) return SAND1;
    return GRASS1;
}

bool Chunk::hasSameCords(const Chunk &chunk) const {
    return this->x==chunk.x && this->y==chunk.y;
}


