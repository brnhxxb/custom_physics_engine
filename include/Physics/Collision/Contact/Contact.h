#pragma once

#include "Core/Vector2D.h"

struct Body;

struct Contact { //только хрвнит данные столкновения
    Body* a;
    Body* b;

    Vector2D normal;
    Vector2D point;

    float penetration;

    float restitution;
    float friction;
};