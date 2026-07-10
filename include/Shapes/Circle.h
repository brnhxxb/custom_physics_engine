#pragma once
#include "Shape.h"

struct Circle : public Shape {
	float radius;

	Circle(float r);

	float BoundingRadius() const override;

	ShapeType GetType() const override;

	AABB GetAABB(const Vector2D& position) const override;
};