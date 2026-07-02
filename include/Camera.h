#pragma once
#include "SFML/Graphics.hpp"
#include "Vector2D.h"

struct Camera {
	float scale = 50.0f;

	sf::Vector2f worldToScreen(const Vector2D v) const {
		return { v.x * scale , v.y * scale };
	}

	Vector2D screenToWorld(const sf::Vector2f v) const {
		return { v.x / scale , v.y / scale };
	}
};

//написать zoom камеры