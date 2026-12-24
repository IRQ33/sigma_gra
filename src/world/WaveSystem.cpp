//
// Created by irq3 on 22.12.2026.
//

#include "WaveSystem.hpp"

#include "world.hpp"
#include "../game.hpp"
#include "../utils/MathUtils.hpp"


void update(Camera& camera) {
    
}

void WaveSystem::generateEnemy(Camera& camera) {
    glm::vec2 nextPos;
    nextPos = randomPos(camera);
    //looking for better spot
    int i=0;
    while (cannotGo.contains(world_->getTile(nextPos))) {
        nextPos = randomPos(camera);
        i++;
        if (i>100) {
            throw std::runtime_error("Cannot find good position for make an enemy");
        }
    }
}

glm::vec2 WaveSystem::randomPos(Camera& camera) {
    int minX = camera.pos.x+10;
    int minY = camera.pos.y+10;

    int maxX = minX+camera.size.x;
    int maxY  = minY+camera.size.y;
    auto cords = glm::vec2{0,0};
    int randomX = getRandomCount(-range,range);
    int randomY = getRandomCount(-range,range);
    if (randomX<0) {
        cords.x=minX-std::abs(randomX);
    }else {
        cords.x = maxX+randomX;
    }

    if (randomY<0) {
        cords.y=minY-std::abs(randomY);
    }else {
        cords.x = maxY+randomY;
    }
    return cords;
}

// All entities in the world in the list enemies, are controlled by WaveSystem
bool WaveSystem::canIGenerate() const {
    return world_->enemies.empty();

}
