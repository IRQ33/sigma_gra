//
// Created by irq3 on 7.12.2026.
//
#pragma once

#include <string>
#include <map>

#include "SDL3/SDL_render.h"
#include "utils/textureUtils.hpp"

namespace TEXTURES {
    enum TEXTURE {
        PLAYER_B, PLAYER_L,PLAYER_R,
        GRASS1,GRASS2, WATER1, WATER2, SAND1,SAND2,NOTHING,
        TREE_PART1,TREE_PART2, ZOMBIE1,
        CHEST,
        WOOD, FISH, CRISPS
    };
}

class Texture_atlas {
    struct Point {
        int x{};
        int y{};
    };


    std::string path_;
    SDL_Texture* texture_;
    std::map<TEXTURES::TEXTURE, Point> textures =
    {
        {TEXTURES::TEXTURE::PLAYER_L,{0,0}},
        {TEXTURES::TEXTURE::PLAYER_R,{1,0}},
        {TEXTURES::TEXTURE::PLAYER_B,{2,0}},
        {TEXTURES::TEXTURE::GRASS1, {0,1}},
        {TEXTURES::TEXTURE::GRASS2, {1,1}},
        {TEXTURES::TEXTURE::WATER1, {2,1}},
        {TEXTURES::TEXTURE::WATER2, {3,1}},
        {TEXTURES::TEXTURE::SAND1, {4,1}},
        {TEXTURES::TEXTURE::SAND2, {5,1}},
        {TEXTURES::TEXTURE::NOTHING, {6,1}},
        {TEXTURES::TEXTURE::TREE_PART1, {0,2}},
        {TEXTURES::TEXTURE::TREE_PART2, {1,2}},
        {TEXTURES::TEXTURE::ZOMBIE1,{2,2}},
        {TEXTURES::TEXTURE::CHEST, {0,3}},
        {TEXTURES::TEXTURE::WOOD, {0,4}},
        {TEXTURES::TEXTURE::FISH, {1,4}},
        {TEXTURES::TEXTURE::CRISPS, {2,4}},

    };
public:
    std::map<TEXTURES::TEXTURE,SDL_FRect> textures_;

    constexpr static int SIZE = 16;
    static Texture_atlas& atlas() {
        static Texture_atlas inst;
        return inst;
    }
    void load(const std::string& path, SDL_Renderer* renderer) {
       this->texture_ =  loadTexture(path,renderer);
        for (auto const &[texture,point] : textures) {
            textures_[texture] = getRect(texture);
        }
    }

    SDL_FRect getRect(const TEXTURES::TEXTURE& texture) {
        if (!textures.contains(texture)) {
            throw std::runtime_error("No texture: " + texture);
        }
        Point point = textures.at(texture);
        SDL_FRect rect ={static_cast<float>(point.x*SIZE),static_cast<float>(point.y*SIZE),SIZE,SIZE};
        return rect;
    }

    SDL_Texture* getTexture() {
        return texture_;
    }
};