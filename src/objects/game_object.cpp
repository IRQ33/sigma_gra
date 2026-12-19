//
// Created by irq3 on 7.12.2026.
//

#include "game_object.hpp"
#include "../game.hpp"

void game_object::basic_render(SDL_Renderer* renderer, const Camera &camera) const {
    auto pos_camera = camera.toRenderer();
    SDL_FRect f_rect = {this->pos.x-pos_camera.x,
        this->pos.y-pos_camera.y,this->width,this->height};
    const auto srcSet = Texture_atlas::atlas().getRect(textures.at(animationKey));
    SDL_RenderTexture(renderer,Texture_atlas::atlas().getTexture(),&srcSet,&f_rect);


}
bool game_object::isDead() const {
    return health<=0;
}
