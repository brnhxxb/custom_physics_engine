 #pragma once

#include <array>

 #include "Shape.h"
 #include "Shapes/AABB.h"

 struct Box : public Shape {
    float halfWidth;
    float halfHeight;

     Box(float width, float height);

     ShapeType GetType() const override;
     AABB GetAABB(const Vector2D& position, float rotation) const override;

     float BoundingRadius() const override;
//     float MomentOfInertia(float mass) const override;

     std::array<Vector2D, 4> Box::GetVertices(
         const Vector2D& position,
         float rotation
     ) const;
 };
