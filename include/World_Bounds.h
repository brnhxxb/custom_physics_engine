#pragma once
#include "Vector2D.h"
#include "Body.h"

struct World_Bounds {
    float left;
    float right;
    float top;
    float bottom;

    void resolve(Body& body) {

        if (body.position.x > right - body.radius) {
            body.position.x = right - body.radius;
            Vector2D velocity = body.position - body.previousPosition;

            velocity.x *= -body.restitution;

            body.previousPosition = body.position - velocity;
        }

        if (body.position.x < left + body.radius) {
            body.position.x = left + body.radius;
            Vector2D velocity = body.position - body.previousPosition;

            velocity.x *= -body.restitution;

            body.previousPosition = body.position - velocity;
        }

        if (body.position.y > bottom - body.radius) {
            body.position.y = bottom - body.radius;
            Vector2D velocity = body.position - body.previousPosition;

            velocity.y *= -body.restitution;

            body.previousPosition = body.position - velocity;
        }

        if (body.position.y < top + body.radius) {
            body.position.y = top + body.radius;
            Vector2D velocity = body.position - body.previousPosition;

            velocity.y *= -body.restitution;

            body.previousPosition = body.position - velocity;
        }
    }
};