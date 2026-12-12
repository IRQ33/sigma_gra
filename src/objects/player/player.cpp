//
// Created by irq3 on 9.12.2026.
//

#include "player.hpp"
#include "../../game.hpp"
#include "glm/detail/func_geometric.inl"


void Player::draw(SDL_Renderer *renderer, const Camera &camera) const {
    render(renderer,camera);
}

void Player::getInput() {
    const bool* keys= SDL_GetKeyboardState(nullptr);
    velocity = {0.0f, 0.0f};
    if (keys[SDL_SCANCODE_W]) velocity.y -= 1.0f;
    if (keys[SDL_SCANCODE_S]) velocity.y += 1.0f;
    if (keys[SDL_SCANCODE_A]) velocity.x -= 1.0f;
    if (keys[SDL_SCANCODE_D]) velocity.x += 1.0f;

    if (glm::length(velocity) > 0.0f)
        velocity = glm::normalize(velocity);
}

void Player::update(float delta, Camera& camera) {
    getInput();
    pos.x+=velocity.x*SPEED*delta;
    pos.y+=velocity.y*SPEED*delta;
    camera.pos = pos + glm::vec2(width, height) / 2.0f - camera.size / 2.0f;
}

void Player::init() {
    this->textures.push_back(TEXTURES::TEXTURE::PLAYER_L);
    this->textures.push_back(TEXTURES::TEXTURE::PLAYER_B);
    this->textures.push_back(TEXTURES::TEXTURE::PLAYER_R);
    this->animationKey = 0;
}



