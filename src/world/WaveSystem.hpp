//
// Created by irq3 on 22.12.2026.
//

#pragma once

#include "glm/glm.hpp"

class World;
class Player;
class Camera;

class WaveSystem {
    World* world_;
    Player* player_;
    static constexpr int range=200;
    bool isInWave = false;
public:
    WaveSystem(World* world, Player* player):world_(world),player_(player) {

    }
    int wave = 1;
    void generateEnemy(Camera& camera);
    [[nodiscard]] bool canIGenerate() const;
    glm::vec2 randomPos(Camera& camera);


};


