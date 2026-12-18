//
// Created by irq3 on 12.12.2026.
//

#include "tree.hpp"
#include "../game.hpp"

void tree::render(SDL_Renderer *renderer, const Camera &camera) const {
    draw(renderer,camera);
}

void tree::draw(SDL_Renderer* renderer, const Camera &camera) const {
    auto pos_camera = camera.toRenderer();
    SDL_FRect f_rect1 = {this->pos.x-pos_camera.x,
        this->pos.y-pos_camera.y,this->width,this->height/2};
    SDL_FRect f_rect2 = {this->pos.x-pos_camera.x,
        this->pos.y-pos_camera.y+this->height/2,this->width,this->height/2};
    const auto srcSet1 = Texture_atlas::atlas().getRect(TEXTURES::TREE_PART1);
    const auto srcSet2 = Texture_atlas::atlas().getRect(TEXTURES::TREE_PART2);
    SDL_RenderTexture(renderer,Texture_atlas::atlas().getTexture(),&srcSet1,&f_rect1);
    SDL_RenderTexture(renderer,Texture_atlas::atlas().getTexture(),&srcSet2,&f_rect2);
}
void tree::hit() {
    this->health-=5;
}


