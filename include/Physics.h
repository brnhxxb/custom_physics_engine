#pragma once
#include "Body.h"
#include "Sleep.h"

class Physics {
public:
    Vector2D gravity = {0.f, 9.81f};
    SleepSystem sleep;

    void integrate(Body& body, float dt) {
        if (body.isSleeping) return;
        body.velocity += gravity * dt;
        body.position += body.velocity * dt;
    }
};