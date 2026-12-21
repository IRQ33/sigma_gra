//
// Created by irq3 on 21.12.2026.
//

#include "zombie.hpp"
#include "../../items/ItemDictionary.cpp"
#include "../../world/world.hpp"
#include "../player/player.hpp"

void zombie::render(SDL_Renderer *renderer, const Camera &camera) const {
    basic_render(renderer,camera);
}

std::vector<ItemStack> zombie::getDrop() {
    std::vector<ItemStack> stacks;
    stacks.push_back(ItemStack(ItemDictionary::item_dictionary().getItem("Random something")));
    return stacks;
}
void update(Player& p, World& world) {

}