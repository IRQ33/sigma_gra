//
// Created by irq3 on 8.12.2026.
//

#include "chunk.hpp"

#include "../game.hpp"
#include "../TextureAtlas.hpp"
#include "../utils/PerlinNoise.hpp"
#include "../objects/tree.hpp"
#include <random>
#include <vector>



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
        case TILES::UNKNOWN:
            texture_ = TEXTURES::TEXTURE::NOTHING;
            break;
    }

    return TextureAtlas::atlas().textures_[texture_];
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
            SDL_RenderTexture(renderer, TextureAtlas::atlas().getTexture(),
                              &getTexture(tiles_[dx][dy]), &dst);
        }
    }
}
void Chunk::render_objects(SDL_Renderer *renderer, Camera &camera, Player& player)  {
    std::erase_if(objects,[&player](const auto& obj) {
        if (obj->health<=0) {
            player.addItem(obj->getDrop());
            if (obj.get()==player.checked) {
                player.checked = nullptr;
            }
            return true;
        }
        return false;
    });

    for (const auto& obj : objects) {
        obj->render(renderer,camera);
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

TILES Chunk::generateTile(float dx, float dy) {
    float n = noise.value().noise2D(dx * 0.15f, dy * 0.15f);
    float biome = noise.value().noise2D(dx * 0.04f, dy * 0.04f);

    float trees = noise.value().noise2D_01(dx*0.3,dy*0.3);
    TILES tile;

    if (n < -0.25f) {
        tile = WATER1;
    }else if (n < -0.15f) {
        tile = SAND2;
    }else if (biome < -0.3f) {
        tile = GRASS1;
    }else if (biome < 0.3f) {
        tile = GRASS2;
    }else {
        tile = WATER2;
    }

    if (tile==GRASS1 || tile==GRASS2) {
        //static std::uniform_int_distribution dist(0, 4);
        //if (dist(mt)==2) {
        if (trees<0.32f){
            objects.push_back(std::make_unique<tree>(glm::vec2{dx*TILE_SIZE, (dy+1)*TILE_SIZE-tree::HEIGHT}));         }
    }

    return tile;
}

bool Chunk::hasSameCords(const Chunk &chunk) const {
    return this->x==chunk.x && this->y==chunk.y;
}

TILES Chunk::getTile(const glm::vec2 pos) const {
    auto newPos = toTiles(glm::vec2{pos.x-this->x,pos.y-this->y});
    return tiles_[static_cast<int>(newPos.x)][static_cast<int>(newPos.y)];

}
glm::vec2 Chunk::toTiles(const glm::vec2 pos) {
    return glm::vec2{std::floor(pos.x/Chunk::TILE_SIZE),
                    std::floor(pos.y/Chunk::TILE_SIZE)};
}
void Chunk::changeTest(glm::vec2 pos) {
    auto newPos = toTiles(glm::vec2{pos.x-this->x,pos.y-this->y});
    tiles_[static_cast<int>(newPos.x)][static_cast<int>(newPos.y)] = UNKNOWN;
}



