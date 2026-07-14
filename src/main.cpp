#include <SFML/Graphics.hpp>
#include <iostream>

#include "Core/Settings.h"
#include "Core/SimulationLoop.h"

#include "Physics/Physics.h"
#include "Physics/World_Bounds.h"
#include "Physics/Collision/Solver/CollisionSolver.h"
#include "Physics/BroadPhase.h"
#include "Physics/World/World.h"

#include "Renderer/Camera.h"
#include "Renderer/Renderer.h"

#include "Tests/TestSpawn.h"

int main() {
    Camera camera;
    World_Bounds bounds{
        0.f, 
        Settings::WindowWidth / camera.scale,
        0.f, 
        Settings::WindowHeight / camera.scale 
    };

    PhysicsWorld Physics_world(bounds);
    SimulationLoop simulation(Physics_world);

    Renderer renderer;

    std::vector<Body> bodies;
    std::vector<sf::CircleShape> shapes;

    auto scenes = GetTestScenes();
    int currentScene = 0; // переключатель теста — 0 = грид на 250 тел
    scenes[currentScene].second(bodies, shapes, camera);

    sf::RenderWindow window(sf::VideoMode({ Settings::WindowWidth, Settings::WindowHeight }), "SFML");
    window.setFramerateLimit(Settings::FramerateLimit);

    for (Body& body : bodies) {
        Physics_world.AddBody(&body);
    }

    sf::Clock clock;

    while (window.isOpen()) {
        float frameDt = clock.restart().asSeconds();

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) { window.close(); }

            if (const auto* scroll = event->getIf<sf::Event::MouseWheelScrolled>()) {
                float zoomFactor = (scroll->delta > 0) ? 1.1f : (1.f / 1.1f);
                sf::Vector2f mousePos(static_cast<float>(scroll->position.x),
                    static_cast<float>(scroll->position.y));
                camera.zoomAt(mousePos, zoomFactor);
            }
        }

        simulation.Update(frameDt);
        renderer.Draw(window, bodies, shapes, camera);
        renderer.UpdateFpsCounter(window, bodies);
    }

    return 0;
}