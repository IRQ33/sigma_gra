//
// Created by irq3 on 12.12.2026.
//

#include "tree.hpp"
#include "../game.hpp"
#include "../items/ItemDictionary.cpp"
#include "../utils/MathUtils.hpp"

void tree::render(SDL_Renderer *renderer, const Camera &camera) const {
    draw(renderer,camera);
}

void tree::draw(SDL_Renderer* renderer, const Camera &camera) const {
    auto pos_camera = camera.toRenderer();
    SDL_FRect f_rect1 = {this->pos.x-pos_camera.x,
        this->pos.y-pos_camera.y,this->width,this->height/2};
    SDL_FRect f_rect2 = {this->pos.x-pos_camera.x,
        this->pos.y-pos_camera.y+this->height/2,this->width,this->height/2};
    const auto srcSet1 = TextureAtlas::atlas().getRect(TEXTURES::TREE_PART1);
    const auto srcSet2 = TextureAtlas::atlas().getRect(TEXTURES::TREE_PART2);
    SDL_RenderTexture(renderer,TextureAtlas::atlas().getTexture(),&srcSet1,&f_rect1);
    SDL_RenderTexture(renderer,TextureAtlas::atlas().getTexture(),&srcSet2,&f_rect2);

    if (checked) {
        SDL_FRect outline = {this->pos.x - pos_camera.x,
            this->pos.y - pos_camera.y, this->width, this->height};

        Uint8 r, g, b, a;
        SDL_GetRenderDrawColor(renderer, &r, &g, &b, &a);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderRect(renderer, &outline);

        SDL_FRect inner = {outline.x + 1, outline.y + 1, outline.w - 2, outline.h - 2};
        SDL_RenderRect(renderer, &inner);

        SDL_SetRenderDrawColor(renderer, r, g, b, a);
    }
}
void tree::hit() {
    this->health-=5;
}

std::vector<ItemStack> tree::getDrop() {
    std::vector<ItemStack> stacks;
    int amount = getRandomCount(1,3);
    stacks.emplace_back(ItemDictionary::item_dictionary().getItem("Wood"),amount);
    std::println("We have {} wood!",amount);
    return stacks;
}


