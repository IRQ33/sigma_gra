//
// Created by irq3 on 16.12.2026.
//
#pragma once

#include <cmath>

#include "glm/vec2.hpp"
#include "glm/detail/func_packing_simd.inl"

inline float getAngle(const glm::vec2 pos){
    return std::atan2(pos.y,pos.x)* (180.0/M_PI);
}

inline float getDistant(const glm::vec2 pos1, const glm::vec2 pos2) {
    return std::sqrt(std::pow(pos2.x-pos1.x,2)+std::pow(pos2.y-pos1.y,2));
}
inline glm::vec2 toObject(const glm::vec2 pos1, const glm::vec2 pos2) {
    return {pos2.x-pos1.x,pos2.y-pos1.y};
}