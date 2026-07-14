#include <algorithm>

#include "Shapes/Box.h"
#include "Shapes/Shape.h"

Box::Box(float width, float height) : halfWidth(width), halfHeight(height) {}

ShapeType Box::GetType() const { return ShapeType::Box; }

float Box::BoundingRadius() const {
	return std::sqrt(halfWidth * halfWidth  //отдаем радиус описанной окружности 
		+ halfHeight * halfHeight);
}

AABB Box::GetAABB(const Vector2D& position, float rotation) const {
	Vector2D corners[4] = {
		{ -halfWidth, -halfHeight },
		{ halfWidth,  -halfHeight },
		{ halfWidth,   halfHeight },
		{ -halfWidth,  halfHeight }
	};

	float cosA = std::cos(rotation);
	float sinA = std::sin(rotation);

	Vector2D minPoint{ 1e9f,   1e9f };
	Vector2D maxPoint{ -1e9f, -1e9f };

	for (auto& c : corners) { //поворот точки матрица вращения 
		float worldX = position.x + c.x * cosA - c.y * sinA;
		float worldY = position.y + c.x * sinA + c.y * cosA;

		minPoint.x = std::min(minPoint.x, worldX);
		minPoint.y = std::min(minPoint.y, worldY);
		maxPoint.x = std::max(maxPoint.x, worldX);
		maxPoint.y = std::max(maxPoint.y, worldY);

	}
	return { minPoint, maxPoint };
}

float Box::MomentOfInertia(float mass) const {
	float w = halfWidth * 2.f;
	float h = halfHeight * 2.f;
	return mass * (w * w + h * h) / 12.f;
}

std::array<Vector2D, 4> Box::GetVertices(
	const Vector2D& position,
	float rotation
) const {
	std::array<Vector2D, 4> verticles;

	Vector2D local[4] = 
	{
		{ -halfWidth, -halfHeight },
		{ halfWidth,  -halfHeight },
		{ halfWidth,   halfHeight },
		{ -halfWidth,  halfHeight }
	};

	float cosA = std::cos(rotation);
	float sinA = std::sin(rotation);

	for (int i = 0; i < 4; i++)
	{
		vertices[i].x =
			position.x
			+ local[i].x * cosA
			- local[i].y * sinA;

		vertices[i].y =
			position.y
			+ local[i].x * sinA
			+ local[i].y * cosA;
	}

	return verticles;
}