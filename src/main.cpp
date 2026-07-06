#include <iostream>
#include <SFML/Graphics.hpp>

#include "Vector2D.h"
#include "Body.h"
#include "Physics.h"
#include "World_Bounds.h"
#include "CollisionSystem.h"
#include "Camera.h"

std::ostream& operator << (std::ostream& os, const Vector2D& v) {
    os << v.x << ", " << v.y;
    return os;
}

int main() {
    Physics physics;
    Camera camera;
    CollisionSystem collision;
    sf::Clock clock;

    const float fixedDt = 1.f / 60.f; //шаг 1/60 сек
    const int subSteps = 6;
    const float subDt = fixedDt / static_cast<float>(subSteps);
    float accumulator = 0.f;

    Vector2D worldSize = { 800.f / camera.scale, 600.f / camera.scale };
    World_Bounds world{ 0.f, worldSize.x, 0.f, worldSize.y };

    Body sphere{
        //{1.0f, 2.0f},
        //{1.0f, 2.0f},
        {1.0f, 2.0f},
        {0.95, 1.95f},
        {0,0 },
        5.0f,
        0.1f,
        0.5f,
        0.99f
    };

    Body sphere1{
        //{1.15f, 2.0f}, //pos
        //{1.15f, 2.0f}, //prevPos
        {1.15f, 2.0f},
        {1.15f, 2.0f},
        {0,0 },
        1.0f,
        0.1f,
        0.5f,
        0.99f
    };

    //test
    //sphere.position = { 1.0f, 2.0f };
    //sphere.previousPosition = { 0.95f, 2.0f };

    //sphere1.position = { 1.15f, 2.0f };
    //sphere1.previousPosition = { 1.15f, 2.0f };

    sf::CircleShape sphereShape(sphere.radius * camera.scale);
    sphereShape.setOrigin({ sphere.radius * camera.scale , sphere.radius * camera.scale });
    sphereShape.setFillColor(sf::Color::Green);

    sf::CircleShape sphereShape1(sphere.radius * camera.scale);
    sphereShape1.setOrigin({ sphere1.radius * camera.scale , sphere1.radius * camera.scale });
    sphereShape1.setFillColor(sf::Color::Red);

    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "SFML");
    window.setFramerateLimit(144);

    while (window.isOpen()) {
        float frameDt = clock.restart().asSeconds();
        frameDt = std::min(frameDt, 0.25f);
        accumulator += frameDt;

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) { window.close(); }

            if (const auto* scroll = event->getIf<sf::Event::MouseWheelScrolled>()) {
                float zoomFactor = (scroll->delta > 0) ? 1.1f : (1.f / 1.1f);
                sf::Vector2f mousePos(static_cast<float>(scroll -> position.x),
                    static_cast<float>(scroll -> position.y));
                camera.zoomAt(mousePos , zoomFactor);
            }
        }


        //фиксированный шаг, может отработать 0, 1 или несколько раз за кадр
        while (accumulator >= fixedDt) {
            for (int i = 0; i < subSteps; i++) {
                physics.integrate(sphere, subDt);
                physics.integrate(sphere1, subDt);

                world.resolve(sphere);
                world.resolve(sphere1);
                
                collision.Circle_to_Circle(sphere, sphere1); //раздвинуть
                collision.Resolve(sphere, sphere1); //раскинуть
                collision.ResolveFriction(sphere, sphere1); //затормозить
            }
            accumulator -= fixedDt;
        }

        //рендеринг
        sf::Vector2f screenPos = camera.worldToScreen(sphere.position); //теперь надо переводить координаты
        sf::Vector2f screenPos1 = camera.worldToScreen(sphere1.position);
        sphereShape.setPosition(screenPos); //смена координат
        sphereShape1.setPosition(screenPos1);

        //отрисовка
        window.clear(); //очистка предыдущего кадра
        window.draw(sphereShape);
        window.draw(sphereShape1);
        window.display();
    }

    return 0;
}
