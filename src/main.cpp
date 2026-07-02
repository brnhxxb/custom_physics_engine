#include <iostream>
#include <SFML/Graphics.hpp>

#include "Vector2D.h"
#include "Body.h"
#include "Physics.h"
#include "World_Bounds.h"
#include "Camera.h"

std::ostream& operator << (std::ostream& os, const Vector2D& v) {
    os << v.x << ", " << v.y;
    return os;
}

int main() {
    Physics physics;
    Camera camera;
    sf::Clock clock;

    Vector2D worldSize = { 800.f / camera.scale, 600.f / camera.scale };
    World_Bounds world{ 0.f, worldSize.x, 0.f, worldSize.y };

    Body sphere{
        {1.0f, 2.0f},
        {1.0f, 2.0f},
        {0,0 },
        1.0f,
        0.1f
    };

    sf::CircleShape sphereShape(sphere.radius * camera.scale);
    sphereShape.setOrigin({ sphere.radius * camera.scale , sphere.radius * camera.scale });
    sphereShape.setFillColor(sf::Color::Green);

    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "SFML");
    sf::Color background = sf::Color::Black;

    window.setFramerateLimit(144);
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        dt = std::min(dt, 1.f / 30.f);

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) { window.close(); }
        }

        //симуляция
        physics.integrate(sphere, dt); //обработка физики
        world.resolve(sphere); //проверка столкновений

        //рендеринг
        sf::Vector2f screenPos = camera.worldToScreen(sphere.position); //теперь надо переводить координаты
        sphereShape.setPosition({ screenPos.x , screenPos.y }); //смена координат

        //std::cout << "V: " << (sphere.position - sphere.previousPosition) << ", " << sphere.position.y << "\n";
        //std::cout << "Pos: " << sphere.position.x << ", " << sphere.position.y;

        //отрисовка
        window.clear(); //очистка предыдущего кадра
        window.draw(sphereShape);
        window.display();
    }

    return 0;
}

/*
1. Получить dt
2. Обработать события
3. Обновить физику
integrate()
4. Проверить столкновения
world.resolve()
5. Перевести координаты
worldToScreen()
6. Нарисовать
*/