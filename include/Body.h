#pragma once
#include "Vector2D.h"
struct Body {
    Vector2D position;
    Vector2D previousPosition;

    Vector2D force; //сила

    float mass;
    float radius;

    float restitution = 0.5f;
    float damping;

    float friction = 0.4f;
};