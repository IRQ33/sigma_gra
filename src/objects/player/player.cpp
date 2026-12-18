//
// Created by irq3 on 9.12.2026.
//

#include "player.hpp"
#include "../../game.hpp"
#include "glm/detail/func_geometric.inl"
#include "../../utils/math_utils.hpp"


void Player::render(SDL_Renderer *renderer, const Camera &camera) const{
    basic_render(renderer,camera);
}

void Player::getInput() {
    const bool* keys= SDL_GetKeyboardState(nullptr);
    velocity = {0.0f, 0.0f};

    if (keys[SDL_SCANCODE_W]) {
        velocity.y -= 1.0f;
        this->direction = {0,-1};
    }
    if (keys[SDL_SCANCODE_S]) {
        velocity.y += 1.0f;
        this->direction = {0,1};
    }
    if (keys[SDL_SCANCODE_A]) {
        velocity.x -= 1.0f;
        this->direction={-1,0};
    }
    if (keys[SDL_SCANCODE_D]) {
        velocity.x += 1.0f;
        this->direction={1,0};
    }
    if (keys[SDL_SCANCODE_E]) {
        this->wantAttack = true;
    }

    if (glm::length(velocity) > 0.0f)
        velocity = glm::normalize(velocity);
}

void Player::update(float delta, Camera& camera, World& world) {
    getInput();
    float moveX;
    float moveY;
    if (!*test) {
        moveX = velocity.x*SPEED*delta;
        moveY = velocity.y*SPEED*delta;
    }else {
        moveX = velocity.x*TEST_SPEED*delta;
        moveY = velocity.y*TEST_SPEED*delta;
    }
    float valueX =  pos.x+moveX;
    float valueY = pos.y+moveY;

    if (world.canGo({valueX,pos.y},{width,height})) {
        pos.x=valueX;
    }
    if (world.canGo({pos.x,valueY},{width,height})) {
        pos.y = valueY;
    }

     if (direction.x>0) {
        this->animationKey = 2;
    }else if (direction.y<0){
        animationKey=1;
    }else {
        this->animationKey=0;

    }

    camera.pos = pos + glm::vec2(width, height) / 2.0f - camera.size / 2.0f;
    if (wantAttack) {
        attack(world);
        wantAttack = false;
    }
}

//TODO: doesnt work
void Player::attack(World &world) {
    auto time = SDL_GetTicksNS();
    if ((time-lastTimeAttack)/SDL_NS_PER_MS<ATTACK_TIME) {
        return;
    }
    auto chunk = world.getChunkPos(this->pos);
    if (chunk==nullptr) {
        return;
    }
    IHittable* closest = nullptr;
    float closestDistance = RANGE;

    for (const auto &obj : chunk->objects) {

        auto distant = normalize(toObject(this->pos,obj->pos));
        float dot = direction.x*distant.x+direction.y*distant.y;
        if (dot>=std::cos(angle)) {
            float distance = getDistant(this->pos,obj->pos);
            if (distance<=closestDistance) {
                if (auto* hittable = dynamic_cast<IHittable*>(obj.get())) {
                    closestDistance = distance;
                    closest = hittable;
                }
            }
        }
    }
    if (closest!=nullptr) {
        closest->hit();
        lastTimeAttack = time;
    }

}


void Player::init() {
    this->textures.push_back(TEXTURES::TEXTURE::PLAYER_L);
    this->textures.push_back(TEXTURES::TEXTURE::PLAYER_B);
    this->textures.push_back(TEXTURES::TEXTURE::PLAYER_R);
    this->animationKey = 0;
}



