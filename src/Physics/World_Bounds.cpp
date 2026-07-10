#include "Physics/World_Bounds.h"
#include "Core/Vector2D.h"

void World_Bounds::resolve(Body& body) {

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