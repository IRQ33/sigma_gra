//
// Created by irq3 on 21.12.2026.
//

#include "zombie.hpp"
#include "../../items/ItemDictionary.cpp"
#include "../../world/world.hpp"
#include "glm/common.hpp"
#include <glm/geometric.hpp>

#include "../../game.hpp"

void zombie::render(SDL_Renderer *renderer, const Camera &camera) const {
    basic_render(renderer,camera);
    if (checked) { // not checked!
        std::println("We are checked!");
    }
}

std::vector<ItemStack> zombie::getDrop() {
    std::vector<ItemStack> stacks;
    stacks.push_back(ItemStack(ItemDictionary::item_dictionary().getItem("Random something")));
    return stacks;
}
void zombie::update(Player& p, World* world, float dt) {
    repathTimer-=dt;

    if (nextStep>=path.size()) {
        if (repathTimer>0.f) return;
        path = searchWay(NodeBase{pos,-1}, NodeBase{p.pos,-1},*world);
        nextStep = 0;
        repathTimer = 0.5f;
        if (path.empty()) return;
    }
    auto target = path[nextStep].pos;
    auto delta = target-this->pos;

    const float dist = glm::length(delta);
    const float step = SPEED * dt;

    if (dist <= step) {
        pos = target;
        ++nextStep;
        if (repathTimer <= 0.f) {
            path.clear();
            nextStep = 0;
        }
    } else {
        pos += delta / dist * step;
    }

}

void zombie::hit() {

}

void zombie::goToPlayer() {

}
