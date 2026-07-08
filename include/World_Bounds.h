#pragma once
#include "Vector2D.h"
#include "Body.h"

struct World_Bounds {
    float left;
    float right;
    float top;
    float bottom;

    void resolve(Body& body) {

        float radius = body.BoundingRadius();

        if (body.position.x > right - radius) {
            body.position.x = right - radius;
            Vector2D velocity = body.position - body.previousPosition;

            velocity.x *= -body.restitution;

            body.previousPosition = body.position - velocity;
        }

        if (body.position.x < left + radius) {
            body.position.x = left + radius;
            Vector2D velocity = body.position - body.previousPosition;

            velocity.x *= -body.restitution;

            body.previousPosition = body.position - velocity;
        }

        if (body.position.y > bottom - radius) {
            body.position.y = bottom - radius;
            Vector2D velocity = body.position - body.previousPosition;

            velocity.y *= -body.restitution;

            body.previousPosition = body.position - velocity;
        }

        if (body.position.y < top + radius) {
            body.position.y = top + radius;
            Vector2D velocity = body.position - body.previousPosition;

            velocity.y *= -body.restitution;

            body.previousPosition = body.position - velocity;
        }
    }
};