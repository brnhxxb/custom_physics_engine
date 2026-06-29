#pragma once
#include "Vector2D.h"
struct Body {
    Vector2D position;
    Vector2D velocity; //скорость 
    Vector2D force; //сила
    float mass;
    //ускорение высчитывается в каждой физике отдельно

    float radius;

    bool isSleeping = false; //пытаюсь решить проблему с растущей скоростью на границах
    float sleepTimer = 0.f; 

    void clampVelocity(float threshold) {
        if (std::abs(velocity.x) < threshold) velocity.x = 0;
        if (std::abs(velocity.y) < threshold) velocity.y = 0;
    }
};