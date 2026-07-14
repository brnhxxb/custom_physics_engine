#pragma once

#include "Core/Vector2D.h"

#include "array"

struct Projection {
	float min;
	float max;
};

Projection project(const std::array<Vector2D, 4>& vertices, 
	const Vector2D& axis)