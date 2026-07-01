#pragma once
#include "Vector2D.h"
#include "Body.h"

struct World_Bounds {
    float left;
    float right;
    float top;
    float bottom;

    float z = 0.98f;

    void resolve(Body& body) {
        if (body.position.x > right - body.radius) {
            body.position.x = right - body.radius;
            body.velocity.x = 0;
            body.velocity.y *= z;
        }

        if (body.position.x < left + body.radius) {
            body.position.x = left + body.radius;
            body.velocity.x = 0;
            body.velocity.y *= z;
        }

        if (body.position.y > bottom - body.radius) {
            body.position.y = bottom - body.radius;
            body.velocity.y = 0;
            body.velocity.x *= z;
        }

        if (body.position.y < top + body.radius) {
            body.position.y = top + body.radius;
            body.velocity.y = 0;
            body.velocity.x *= z;
        }
    }
};