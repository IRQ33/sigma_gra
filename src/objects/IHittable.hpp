//
// Created by irq3 on 18.12.2026.
//

#pragma once

class IHittable {
public:
    virtual ~IHittable() = default;

    virtual void hit() = 0;
};
