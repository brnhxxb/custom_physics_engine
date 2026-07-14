#include "Physics/Collision/Geometry/Projection.h"
#include "Core/Vector2D.h"

Projection Project(
	const std::array<Vector2D, 4>& vertices,
	const Vector2D& axis
) {
	float min = vertices[0].dot(axis);
	float max = min;

	for (int i = 1; i < 4; i++) {
		float p = vertices[i].dot(axis);

		min = std::min(min, p);
		max = std::max(max, p);
	}

	return { min , max };
}