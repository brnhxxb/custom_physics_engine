#include <iostream>
#include <SFML/Graphics.hpp>

#include "Vector2D.h"
#include "Body.h"
#include "Physics.h"
#include "World_Bounds.h"
#include "PendulumSystem.h"

int main() {
    Physics physics;
    SleepSystem sleep;

    World_Bounds world { 0.f, 800.f, 0.f, 600.f };

    // --- твой старый свободно падающий шарик (не трогаем) ---
    Body sphere { {240, 0}, {0, 0}, {0, 0}, 1.0f, 10.f };

    sf::CircleShape shape(10.f);
    shape.setOrigin({10.f, 10.f});
    shape.setFillColor(sf::Color::Green);

    // --- маятник ---
    PendulumSystem pendulum;

    size_t anchorIdx = pendulum.addPoint({400.f, 100.f}, 1.0f);
    pendulum.points[anchorIdx].pin(); // якорь зафиксирован — "висит в воздухе"

    size_t bobIdx = pendulum.addPoint({550.f, 100.f}, 5.0f); // грузик, смещён в сторону для старта с углом
    pendulum.addConstraint(anchorIdx, bobIdx, 1.0f); // жёсткий стержень

    sf::CircleShape bobShape(15.f);
    bobShape.setOrigin({15.f, 15.f});
    bobShape.setFillColor(sf::Color::Red);

    sf::Clock clock;
    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML");
    sf::Color background = sf::Color::Black;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.02f) dt = 0.02f;

        physics.integrate(sphere, dt);
        world.resolve(sphere);
        sleep.update(sphere, dt);

        pendulum.update(dt);

        shape.setPosition({sphere.position.x, sphere.position.y});
        bobShape.setPosition({pendulum.points[bobIdx].position.x, pendulum.points[bobIdx].position.y});

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) { window.close(); }
        }

        window.clear(background);
        window.draw(shape);

        // рисуем стержень как линию от якоря до грузика
        sf::Vertex rod[] = {
            sf::Vertex{{pendulum.points[anchorIdx].position.x, pendulum.points[anchorIdx].position.y}, sf::Color::White},
            sf::Vertex{{pendulum.points[bobIdx].position.x, pendulum.points[bobIdx].position.y}, sf::Color::White}
        };
        window.draw(rod, 2, sf::PrimitiveType::Lines);

        window.draw(bobShape);
        window.display();
    }

    return 0;
}