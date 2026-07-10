#include <iostream>
#include <SFML/Graphics.hpp>

#include "Core/Settings.h"
#include "Core/SimulationLoop.h"

#include "Physics/Physics.h"
#include "Physics/World_Bounds.h"
#include "Physics/CollisionSystem.h"
#include "Physics/BroadPhase.h"

#include "Rendering/Renderer.h"
#include "Rendering/Camera.h"

#include "Tests/TestSpawn.h"

std::ostream& operator << (std::ostream& os, const Vector2D& v) {
    os << v.x << ", " << v.y;
    return os;
}

int main() {
    Physics physics;
    Camera camera;
    CollisionSystem collision;
    BroadPhase broadPhase;
    
    World_Bounds world{ 0.f, Settings::WindowWidth / camera.scale, 0.f, Settings::WindowHeight / camera.scale };

    SimulationLoop simulation(physics, world, collision, broadPhase);
    Renderer renderer;

    std::vector<Body> bodies;
    std::vector<sf::CircleShape> shapes;

    auto scenes = GetTestScenes();
    int currentScene = 0; //переключатель нужного теста
    scenes[currentScene].second(bodies , shapes , camera);

    sf::RenderWindow window(sf::VideoMode({Settings::WindowWidth , Settings::WindowHeight}), "SFML");
    window.setFramerateLimit(Settings::FramerateLimit);

    sf::Clock clock;

    while (window.isOpen()) 
    {
        float frameDt = clock.restart().asSeconds();

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) { window.close(); }

            if (const auto* scroll = event->getIf<sf::Event::MouseWheelScrolled>()) {
                float zoomFactor = (scroll->delta > 0) ? 1.1f : (1.f / 1.1f);
                sf::Vector2f mousePos(static_cast<float>(scroll -> position.x),
                    static_cast<float>(scroll -> position.y));
                camera.zoomAt(mousePos , zoomFactor);
            }
        }

        simulation.Update(bodies, frameDt);
        renderer.Draw(window, bodies, shapes, camera);
        renderer.UpdateFpsCounter(window, bodies);
    }
    std::cout << "Bodies count: " << bodies.size() << "\n";
    for (int i = 0; i < 5 && i < bodies.size(); i++) {
        std::cout << "Body " << i
            << " | mass=" << bodies[i].mass
            << " | restitution=" << bodies[i].restitution
            << " | damping=" << bodies[i].damping
            << " | friction=" << bodies[i].friction
            << " | radius=" << bodies[i].BoundingRadius()
            << " | pos=(" << bodies[i].position.x << "," << bodies[i].position.y << ")"
            << "\n";
    }
    return 0;
}
