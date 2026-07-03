#pragma once
#include "SFML/Graphics.hpp"
#include "Vector2D.h"

struct Camera {
	float scale = 50.0f;
	Vector2D offset = { 0.f , 0.f };

	sf::Vector2f worldToScreen(const Vector2D v) const {
		return { v.x * scale , v.y * scale };
	}

	Vector2D screenToWorld(const sf::Vector2f v) const {
		return { v.x / scale , v.y / scale };
	}

	//zoom
	void zoomAt(const sf::Vector2f& screenPos, float zoomFactor) {
		Vector2D worldBefore = screenToWorld(screenPos);
		scale *= zoomFactor;
		scale = std::clamp(scale, 5.f, 250.f); //пределы увеличения 
		Vector2D worldAfter = screenToWorld(screenPos);
		offset = offset + (worldBefore - worldAfter);
	}

};

//написать zoom камеры