#pragma once
#include "Core/Vector2D.h"
#include "Physics/Body.h"

struct World_Bounds {
    float left;
    float right;
    float top;
    float bottom;

    void resolve(Body& body);
};