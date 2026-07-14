#pragma once

#include <memory>

#include "Core/Vector2D.h"
#include "Shapes/AABB.h"
#include "Shapes/Shape.h"

struct Body {
    Vector2D position;
    Vector2D previousPosition;
    Vector2D force;
    float mass;
    float restitution = 0.5f;
    float damping;
    float friction = 0.4f;

    float rotation = 0.f; //угол поворота 

    std::unique_ptr<Shape> shape;

    float BoundingRadius() const { return shape->BoundingRadius(); }

    AABB GetAABB() const { return shape->GetAABB(position); }
};