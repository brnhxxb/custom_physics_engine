#pragma once
#include "Body.h"

class Physics {
public:
    Vector2D gravity = {0.f, 9.81f};

    void integrate(Body& body, float dt) {

        body.force += gravity * body.mass;
        Vector2D acceleration = body.force / body.mass; //вычисляем ускорение
        body.velocity += acceleration * dt; //обновляем скорость 
        body.position += body.velocity * dt; //меняем позицию

        body.force = { 0,0 }; //зануляем силы
    }

};
