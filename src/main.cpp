#include <iostream>
#include <SFML/Graphics.hpp>

#include "Vector2D.h"
#include "Body.h"
#include "Physics.h"
#include "World_Bounds.h"

int main() {
    Physics physics;

    sf::Clock clock;

    Body sphere{
        {100, 200},
        {0, 0},
        {0,0 },
        1.0f,
        10.0f
    };

    sf::CircleShape sphereShape(sphere.radius);
    sphereShape.setOrigin({ sphere.radius, sphere.radius });
    sphereShape.setFillColor(sf::Color::Green);

    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML");
    sf::Color background = sf::Color::Black;

    while (window.isOpen()) {

        float dt = clock.restart().asSeconds();

        physics.integrate(sphere, dt); //начать взаимодействие обьекта и кадра 


        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) { window.close(); }
        }
        
    }

    return 0;
}