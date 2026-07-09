#include <memory>
#include <vector>
#include <cmath>
#include <cstdlib>

#include "Tests/TestSpawn.h"
#include "Shapes/Circle.h"
#include "Core/Vector2D.h"
#include "Physics/Body.h"
#include "Rendering/Camera.h"

inline sf::Color HSVtoRGB(float h, float s, float v) {
    h = std::fmod(h, 360.f);
    if (h < 0) h += 360.f;

    float c = v * s;
    float x = c * (1 - std::abs(std::fmod(h / 60.f, 2.f) - 1));
    float m = v - c;
    float r = 0, g = 0, b = 0;

    if (h < 60) { r = c; g = x; b = 0; }
    else if (h < 120) { r = x; g = c; b = 0; }
    else if (h < 180) { r = 0; g = c; b = x; }
    else if (h < 240) { r = 0; g = x; b = c; }
    else if (h < 300) { r = x; g = 0; b = c; }
    else { r = c; g = 0; b = x; }

    return sf::Color(
        static_cast<std::uint8_t>((r + m) * 255),
        static_cast<std::uint8_t>((g + m) * 255),
        static_cast<std::uint8_t>((b + m) * 255)
    );
}

inline void SpawnGridOfBodies(
    std::vector<Body>& bodies,
    std::vector<sf::CircleShape>& shapes,
    Camera& camera,
    int count,
    float radius,
    float startX,
    float startY,
    int columns,
    float mass,
    float restitution,
    float damping,
    float friction)
{
    //spacing чуть больше диаметра, чтобы тела не пересекались на старте чтобы не разлетелись
    const float spacing = radius * 3.0f;

    for (int i = 0; i < count; i++)
    {
        int col = i % columns;
        int row = i / columns;

        float x = startX + col * spacing;
        float y = startY + row * spacing;

        // небольшой случайный разброс, чтобы куча не выглядела идеально мёртвой
        float jitterX = (static_cast<float>(rand() % 100) / 100.f - 0.5f) * 0.02f;
        float jitterY = (static_cast<float>(rand() % 100) / 100.f - 0.5f) * 0.02f;

        Vector2D pos = { x + jitterX, y + jitterY };

        Body body{
            pos, pos, {0.f , 0.f}, mass, restitution, damping, friction,
            std::make_unique<Circle>(radius) //ТУТ УКАЗАНО КАКИЕ ОБЬЕКТЫ СОЗДАЮТСЯ
        };

        bodies.push_back(std::move(body));

        float scaledRadius = bodies.back().shape->BoundingRadius() * camera.scale;
        sf::CircleShape shape(scaledRadius);
        shape.setOrigin({
                scaledRadius,
                scaledRadius
        });

        float hue = (360.f / static_cast<float>(count)) * static_cast<float>(i);
        shape.setFillColor(HSVtoRGB(hue, 0.8f, 1.0f));

        shapes.push_back(shape);
    }
}

void SpawnTwoBodyCollisionTest(std::vector<Body>& bodies, std::vector<sf::CircleShape>& shapes, Camera& camera) {
    //два тела летят навстречу друг другу с разной массой
}

void SpawnRestitutionTest(std::vector<Body>& bodies, std::vector<sf::CircleShape>& shapes, Camera& camera) {
    //тело падает и отскакивает от пола с заданным restitution
}

void SpawnFrictionTest(std::vector<Body>& bodies, std::vector<sf::CircleShape>& shapes, Camera& camera) {
    //тело скользит по горизонтали с заданным friction
}

std::vector<std::pair<std::string, SceneFunc>> GetTestScenes() {
    return {
        {"Grid stress test (250 bodies)", [](auto& b, auto& s, auto& c) { SpawnGridOfBodies(b, s, c, 250); }},
        {"Two-body collision",            SpawnTwoBodyCollisionTest},
        {"Restitution test",              SpawnRestitutionTest},
        {"Friction test",                 SpawnFrictionTest},
    };
}
