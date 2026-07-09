#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "Physics/Body.h"
#include "Rendering/Camera.h"

class Renderer {
public:
    void Draw(sf::RenderWindow& window, const std::vector<Body>& bodies,
        std::vector<sf::CircleShape>& shapes, const Camera& camera);

    void UpdateFpsCounter(sf::RenderWindow& window, const std::vector<Body>& bodies);

private:
    sf::Clock m_fpsClock;
    int m_frameCount = 0;
};