#pragma once
#include "Vector2D.h"

struct PointMass {
    Vector2D position;
    Vector2D prevPosition;
    Vector2D acceleration; // накопление сил
    float invMass; // 1/mass; 0 бесконечная масса - фиксированная точка-якорь 

    PointMass() = default;

    PointMass(Vector2D pos, float mass) 
        : position(pos), prevPosition(pos), acceleration( {0.f, 0.f} ),
          invMass(mass > 0.f ? 1.f / mass : 0.f) {}

    bool isPinned() const { return invMass == 0.f; }

    void pin() { invMass = 0.f; } // зафиксировать точку

    void applyForce(const Vector2D& force) {
        if (isPinned()) return;
        acceleration += force * invMass;
    }

    void integrate(float dt, float damping = 0.999f) {
        if (isPinned()) return;

        Vector2D velocityImplicit = (position - prevPosition) * damping;
        Vector2D newPosition = position + velocityImplicit + acceleration * (dt * dt);

        prevPosition = position;
        position = newPosition;

        acceleration = {0.f, 0.f};
    }

};