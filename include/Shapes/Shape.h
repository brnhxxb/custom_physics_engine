#pragma once
#include "../Core/Vector2D.h"
#include "AABB.h"

enum class ShapeType {
    Circle, //только это
    Box, //
    Polygon, //
    Capsule //
};

struct Shape {
    virtual ~Shape() = default;

    virtual ShapeType GetType() const = 0;

    virtual AABB GetAABB(const Vector2D& position) const = 0;

    virtual float BoundingRadius() const = 0;
};