#pragma once
#include "Body.h"

class Physics {
public:
    Vector2D gravity = { 0.f, 9.81f };

    void integrate(Body& body, float dt);
};
