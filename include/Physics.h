#pragma once
#include "Body.h"

class Physics {
public:
    Vector2D gravity = { 0.f, 9.81f };

    void integrate(Body& body, float dt) {

        body.force += gravity * body.mass;
        Vector2D acceleration = body.force / body.mass; //вычисляем ускорение

        Vector2D oldposition = body.position;
        body.position = 
            2 * body.position 
            - body.previousPosition 
            + acceleration * dt * dt; //формула движения по Верле
        body.previousPosition = oldposition;

        Vector2D velocity = body.position - body.previousPosition;

        velocity *= body.damping;

        body.previousPosition = body.position - velocity;

        body.force = { 0,0 }; //зануляем силы
    }
};
