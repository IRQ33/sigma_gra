//
// Created by irq3 on 9.12.2026.
//

#pragma once

#include <math.h>

#include "../game_object.hpp"
#include "glm/vec2.hpp"
#include "../../items/ItemDictionary.cpp"

struct Camera;
class World;

class Player : public game_object{
public:
    glm::vec2 velocity{};
    int health = 100;
    int hitAttack = 10;
    bool* test;
    bool* menu = nullptr;
    game_object* target{};
    World* world{};
    bool wantAttack;
    glm::vec2 direction;
    uint64_t lastTimeAttack;
    bool moved = false;
    int lvl=0;
    Player(const glm::vec2 pos_, bool* test, bool* menu) : game_object(pos_),menu(menu){
        this->pos = pos_;
        this->test = test;
        this->height = 32;
        this->width = 32;
        init();
        inventory[0] = ItemStack{ItemDictionary::item_dictionary().getItem("Wood"),99};
    }

    static constexpr int TEST_SPEED=500;
    static constexpr int SPEED=100;
    static constexpr int RANGE=100;
    static constexpr int ATTACK_TIME=500;
    static constexpr float angle = 45.f *(M_PI/180.0f);
    game_object* checked = nullptr;
    ItemStack inventory[16];


    void update(float delta, Camera& camera, World& world);

    void render(SDL_Renderer *renderer, const Camera &camera) const override;
    void getInput();
    void init();
    void attack();
    void addItem(ItemStack& item_stack);
    void addItem(std::vector<ItemStack> item_stacks);
    int freePosInventory() const;
    int freePosInventory(item* item) const;
    void lookFor(World& world);
    std::vector<ItemStack> getDrop() override;
};
