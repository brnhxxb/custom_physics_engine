#pragma once
#include "Core/Vector2D.h"
#include "Body.h"

class Physics {
public:
    Vector2D gravity = { 0.f, 9.81f };

    void integrate(Body& body, float dt);
};
