//
// Created by irq3 on 7.12.2026.
//

#pragma once

#include <vector>
#include "../TextureAtlas.hpp"
#include "../items/item.hpp"
#include "glm/vec2.hpp"
#include <random>

struct Camera;
class World;


struct NodeBase {
    glm::vec2 pos;
    int parentIndex{0};
    float h{};
    float g{};
    [[nodiscard]] float getF() const {
        return g+h;
    }
};


class GameObject {
public:
    GameObject(glm::vec2 pos):pos(pos) {

    }
    std::vector<NodeBase> searchWay(NodeBase startNode, NodeBase goalNode, World& world);

    float width{32.f};
    float height{32.f};
    virtual ~GameObject() = default;
    int health;
    bool checked = false;
    int animationKey{};
    std::vector<TEXTURES::TEXTURE> textures;
    bool dead;
    glm::vec2 pos;

    virtual void render(SDL_Renderer* renderer, const Camera &camera) const=0;
    void basic_render(SDL_Renderer* renderer, const Camera &camera) const;
    bool isDead() const;
    virtual std::vector<ItemStack> getDrop() = 0;

};


