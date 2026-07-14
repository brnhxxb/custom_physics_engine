#include "Physics/Collision/Geometry/Axis.h"

#include "Core/Vector2D.h"

Vector2D GetAxis(const Vector2D& a,
    const Vector2D& b) {

    Vector2D edge = b - a;

    Vector2D axis(
        -edge.y,
        edge.x
    );

    return axis.normalized();
}