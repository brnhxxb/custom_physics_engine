#include "Rendering/Renderer.h"

void Renderer::Draw(
    sf::RenderWindow& window, 
    const std::vector<Body>& bodies,
    std::vector<sf::CircleShape>& shapes, 
    const Camera& camera ) {
        for (size_t i = 0; i < bodies.size(); i++) {
            shapes[i].setPosition(camera.worldToScreen(bodies[i].position));
        }   

    window.clear();

    for (auto& shape : shapes) window.draw(shape);

    window.display();
}

void Renderer::UpdateFpsCounter(sf::RenderWindow& window, const std::vector<Body>& bodies) {
    m_frameCount++;

    if (m_fpsClock.getElapsedTime().asSeconds() >= 0.5f) {
        float fps = m_frameCount / m_fpsClock.getElapsedTime().asSeconds();

        window.setTitle("SFML | FPS : " + std::to_string(static_cast<int>(fps))
            + " | Bodies : " + std::to_string(bodies.size()));

        m_frameCount = 0;

        m_fpsClock.restart();
    }
}