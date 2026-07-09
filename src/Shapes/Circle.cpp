#include "Shapes/Circle.h"
#include "Shapes/Shape.h"

Circle::Circle(float r) : radius(r) {}

float Circle::BoundingRadius() const { return radius; }

ShapeType Circle::GetType() const { return ShapeType::Circle; }

AABB Circle::GetAABB(const Vector2D& position) const {
	return {
		{position.x - radius, position.y - radius},
		{position.x + radius, position.y + radius}
	};
}
