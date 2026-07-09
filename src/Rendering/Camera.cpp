#include "Rendering/Camera.h"
#include <algorithm>

//static_assert(sizeof(Camera) > 0);
//Camera testcamera;

sf::Vector2f Camera::worldToScreen(const Vector2D& v) const {
		return { v.x * scale , v.y * scale };
}

Vector2D Camera::screenToWorld(const sf::Vector2f& v) const {
	return { v.x / scale , v.y / scale };
}

//zoom	
void Camera::zoomAt(const sf::Vector2f& screenPos, float zoomFactor) {

	Vector2D worldBefore = Camera::screenToWorld(screenPos);
	scale *= zoomFactor;
	scale = std::clamp(scale, 5.f, 250.f); //пределы увеличения

	Vector2D worldAfter = screenToWorld(screenPos);

	offset = offset + (worldBefore - worldAfter);
}

