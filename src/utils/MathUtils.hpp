//
// Created by irq3 on 16.12.2026.
//
#pragma once

#include <cmath>

#include "glm/vec2.hpp"
#include "glm/detail/func_packing_simd.inl"
#include <random>

inline float getAngle(const glm::vec2 pos){
    return std::atan2(pos.y,pos.x)* (180.0/M_PI);
}

inline float getDistant(const glm::vec2 pos1, const glm::vec2 pos2) {
    return std::sqrt(std::pow(pos2.x-pos1.x,2)+std::pow(pos2.y-pos1.y,2));
}
inline glm::vec2 toObject(const glm::vec2 pos1, const glm::vec2 pos2) {
    return {pos2.x-pos1.x,pos2.y-pos1.y};
}


inline std::random_device dev;
inline std::mt19937 rng(dev());
inline int getRandomCount(int min, int max) {
    std::uniform_int_distribution<std::mt19937::result_type> dist(min,max);
    return dist(rng);
}