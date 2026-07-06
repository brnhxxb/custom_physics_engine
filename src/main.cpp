#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>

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

    std::vector<Body> bodies;

    bodies.push_back({
            {1.0f, 2.0f},
            {0.95f, 2.0f},
            {0, 0},
            5.f,
            0.1f,
            0.5f,
            0.99f,
            0.4f
    });
    
    bodies.push_back({
            {1.15f , 2.0f},
            {1.15f, 2.0f},
            {0,0},
            1.f,
            0.1f,
            0.5f,
            0.99f,
            0.4f
    });

    bodies.push_back({
        {3.5f, 3.5f},
        {3.5f , 3.5f},
        {0,0},
        1.f,
        0.1f,
        0.5f,
        0.99f,
        0.4f
    });

    std::vector<sf::CircleShape> shapes;
    std::vector<sf::Color> colors = { sf::Color::Green, sf::Color::Red, sf::Color::Yellow };

    for (size_t i = 0; i < bodies.size(); i++) {
        sf::CircleShape shape(bodies[i].radius * camera.scale);

        shape.setOrigin({
            bodies[i].radius * camera.scale,
            bodies[i].radius * camera.scale
            });

        shape.setFillColor(i < colors.size() ? colors[i] : sf::Color::White);
        shapes.push_back(shape);
    }

    sf::CircleShape sphereShape0(bodies[0].radius * camera.scale);
    sphereShape0.setOrigin({ bodies[0].radius * camera.scale , bodies[0].radius * camera.scale});
    sphereShape0.setFillColor(sf::Color::Green);

    sf::CircleShape sphereShape1(bodies[1].radius * camera.scale);
    sphereShape1.setOrigin({ bodies[1].radius * camera.scale , bodies[1].radius * camera.scale});
    sphereShape1.setFillColor(sf::Color::Red);

    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "SFML");
    window.setFramerateLimit(144);

    while (window.isOpen()) 
    {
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

                for (Body& body : bodies) physics.integrate(body, subDt);

                for (Body& body : bodies) world.resolve(body);
               
                for (size_t i = 0; i < bodies.size(); i++) {
                    for (size_t j = i + 1; j < bodies.size(); j++) 
                        collision.Circle_to_Circle(bodies[i], bodies[j]); //раздвинуть
                }
                
                for (size_t i = 0; i < bodies.size(); i++) {
                    for (size_t j = i + 1; j < bodies.size(); j++) {
                        collision.Resolve(bodies[i], bodies[j]); //раскинуть
                        collision.ResolveFriction(bodies[i], bodies[j]); //затормозить
                    }     
                } 
            }
            accumulator -= fixedDt;
        }

        //рендерингн
        for (size_t i = 0; i < bodies.size(); i++) {
            shapes[i].setPosition(
                camera.worldToScreen(bodies[i].position)
                );
        }
        ////аналог:
        //sf::Vector2f screenPos0 = camera.worldToScreen(bodies[0].position);
        //sphereShape0.setPosition(screenPos0);
        //sf::Vector2f screenPos1 = camera.worldToScreen(bodies[1].position);
        //sphereShape1.setPosition(screenPos1);
       
        window.clear(); //очистка предыдущего кадра
        
        //отрисовка
        for (auto& shape : shapes) {
            window.draw(shape);
        }
        window.display();
    }

    return 0;
}
