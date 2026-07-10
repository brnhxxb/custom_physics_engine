#pragma once
#include "SFML/Graphics.hpp"
#include "Core/Vector2D.h"

struct Camera {
	float scale = 50.0f;
	Vector2D offset = { 0.f , 0.f };

	sf::Vector2f worldToScreen(const Vector2D v) const;

	Vector2D screenToWorld(const sf::Vector2f v) const;

	//zoom
	void zoomAt(const sf::Vector2f& screenPos, float zoomFactor);
};
//написать zoom камеры