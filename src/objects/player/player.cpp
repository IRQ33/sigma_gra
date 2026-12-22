//
// Created by irq3 on 9.12.2026.
//

#include "player.hpp"
#include "../../game.hpp"
#include "glm/detail/func_geometric.inl"
#include "../../utils/math_utils.hpp"
#include "../IHittable.hpp"


void Player::render(SDL_Renderer *renderer, const Camera &camera) const{
    basic_render(renderer,camera);
}

void Player::getInput() {
    const bool* keys= SDL_GetKeyboardState(nullptr);
    velocity = {0.0f, 0.0f};
    if (*menu) {
        return;
    }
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
        moved = true;
    }
    if (world.canGo({pos.x,valueY},{width,height})) {
        pos.y = valueY;
        moved = true;
    }

    if (direction.y<0) {
        animationKey=1;
    }else if (direction.x>0) {
        this->animationKey = 2;
    }else {
        this->animationKey=0;

    }

    camera.pos = pos + glm::vec2(width, height) / 2.0f - camera.size / 2.0f;
    if (wantAttack) {
        attack();
        wantAttack = false;
    }
    if (moved) {
        lookFor(world);
        moved = false;
    }

    if (checked!=nullptr) {
        if (std::abs(getDistant(this->pos,checked->pos))>RANGE) {
            checked->checked= false;
            checked = nullptr;
        }
    }
}

void Player::attack() {
    auto time = SDL_GetTicksNS();
    if ((time-lastTimeAttack)/SDL_NS_PER_MS<ATTACK_TIME) {
        return;
    }
    if (checked!=nullptr) {

        dynamic_cast<IHittable*>(checked)->hit();
        lastTimeAttack = time;
    }
}

void Player::lookFor(World &world) {
    auto chunk = world.getChunkPos(this->pos);
    if (chunk==nullptr) {
        return;
    }
    game_object* closest = nullptr;
    float closestDistance = RANGE;


    for (const auto &obj : std::views::concat(chunk->objects,world.enemies)) {
        auto distant = normalize(toObject(this->pos,obj->pos));
        float dot = direction.x*distant.x+direction.y*distant.y;
        if (dot>=std::cos(angle)) {
            float distance = std::abs(getDistant(this->pos,obj->pos));
            if (distance<=closestDistance) {
                if (dynamic_cast<IHittable*>(obj.get())) {
                    closestDistance = distance;
                    closest = obj.get();
                }
            }
        }
    }
    if (closest!=nullptr) {
        if (checked!=nullptr) {
            checked->checked=false;
        }
        closest->checked = true;
        checked = closest;
    }
}

void Player::addItem(std::vector<ItemStack> item_stacks) {
    for (ItemStack& s : item_stacks) {
        addItem(s);
    }
}

void Player::addItem(ItemStack &item_stack) {
    std::println("Your inventory!");
    for (ItemStack& s : inventory) {
        std::println("You have {} wood ",s.amount);
    }
    std::println("End inventory");
    int amount = item_stack.amount;
    for (ItemStack& itemS : inventory) {
        if (itemS.item_!=nullptr && itemS.item_->name==item_stack.item_->name) {
            int space = itemS.item_->stacking-itemS.amount;
            int add=std::min(space,amount);
            amount-=add;
            itemS.amount+=add;
        }
    }
    while (amount>0) {
        int pos =  freePosInventory(item_stack.item_);
        int add = std::min(amount,item_stack.item_->stacking);
        if (pos!=-1) {
            auto item = inventory[pos];
            inventory[pos] = ItemStack{.item_ = item_stack.item_,.amount = add+item.amount};
            amount-=add;
        }else {
            std::println("No place for out items!");
            //TODO:drop it somewhow later
            break;
        }
    }


}

int Player::freePosInventory() const {
    for (int i=0;i<sizeof(inventory)/sizeof(ItemStack);i++) {
        if (inventory[i].item_==nullptr) {
            return i;
        }
    }
    return -1;
}
int Player::freePosInventory(item* item) const {
    for (int i=0;i<sizeof(inventory)/sizeof(ItemStack);i++) {
        if (inventory[i].item_==nullptr) {
            return i;
        }
        if (inventory[i].item_->name==item->name &&
            inventory[i].amount<inventory[i].item_->stacking) {
            return i;
        }
    }
    return -1;
}

void Player::init() {
    this->textures.push_back(TEXTURES::TEXTURE::PLAYER_L);
    this->textures.push_back(TEXTURES::TEXTURE::PLAYER_B);
    this->textures.push_back(TEXTURES::TEXTURE::PLAYER_R);
    this->animationKey = 0;
}


std::vector<ItemStack> Player::getDrop() {
    std::vector<ItemStack> eq;
    for (ItemStack& itemS : inventory) {
        eq.push_back(itemS);
    }
    return eq;
}

