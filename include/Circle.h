#pragma once
#include "Shape.h"

struct Circle : public Shape {
	float radius;

	Circle(float r) : radius(r) {

	}

	float BoundingRadius() const override { return radius; }

	ShapeType GetType() const override { return ShapeType::Circle; }

	AABB GetAABB(const Vector2D& position) const override {
		return {
			{position.x - radius, position.y - radius},
			{position.x + radius, position.y + radius}
		};
	}
};