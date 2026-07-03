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

    const float fixedDt = 1.f / 60.f; //шаг 1/60 сек
    const int subSteps = 6;
    const float subDt = fixedDt / static_cast<float>(subSteps);
    float accumulator = 0.f;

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


        // физика — фиксированный шаг, может отработать 0, 1 или несколько раз за кадр
        while (accumulator >= fixedDt) {
            for (int i = 0; i < subSteps; i++) {
                physics.integrate(sphere, subDt);
                world.resolve(sphere);
            }
            accumulator -= fixedDt;
        }

        //рендеринг
        sf::Vector2f screenPos = camera.worldToScreen(sphere.position); //теперь надо переводить координаты
        sphereShape.setPosition({ screenPos.x , screenPos.y }); //смена координат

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