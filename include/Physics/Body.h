#pragma once
#include "Core/Vector2D.h"
#include "AABB.h"
struct Body {
    Vector2D position;
    Vector2D previousPosition;

    Vector2D force; //сила

    float mass;
    float radius;

    float restitution = 0.5f;
    float damping;

    float friction = 0.4f;

    AABB GetAABB() const
    {
        return
        {
            {
                position.x - radius,
                position.y - radius
            },

            {
                position.x + radius,
                position.y + radius
            }
        };
    }
};