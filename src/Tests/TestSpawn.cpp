#include "Tests/TestSpawn.h"
#include "Shapes/Circle.h"

#include <memory>
#include <cmath>
#include <cstdlib>

sf::Color HSVtoRGB(float h, float s, float v) {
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

void SpawnGridOfBodies(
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
    const float spacing = radius * 3.0f;

    for (int i = 0; i < count; i++)
    {
        int col = i % columns;
        int row = i / columns;

        float x = startX + col * spacing;
        float y = startY + row * spacing;

        float jitterX = (static_cast<float>(rand() % 100) / 100.f - 0.5f) * 0.02f;
        float jitterY = (static_cast<float>(rand() % 100) / 100.f - 0.5f) * 0.02f;

        Vector2D pos = { x + jitterX, y + jitterY };

        // Body body{
        //     pos, pos, {0.f, 0.f}, mass, restitution, damping, friction,
        //     std::make_unique<Circle>(radius)
        // };
        Body body;

        body.position = pos;
        body.previousPosition = pos;

        body.mass = mass;

        body.restitution = restitution;
        body.damping = damping;
        body.friction = friction;

        body.shape = std::make_unique<Circle>(radius);

        bodies.push_back(std::move(body));

        float scaledRadius = bodies.back().shape->BoundingRadius() * camera.scale;
        sf::CircleShape shape(scaledRadius);
        shape.setOrigin({ scaledRadius, scaledRadius });

        float hue = (360.f / static_cast<float>(count)) * static_cast<float>(i);
        shape.setFillColor(HSVtoRGB(hue, 0.8f, 1.0f));

        shapes.push_back(shape);
    }
}

void SpawnTwoBodyCollisionTest(std::vector<Body>& bodies, std::vector<sf::CircleShape>& shapes, Camera& camera) {
    //
}

void SpawnRestitutionTest(std::vector<Body>& bodies, std::vector<sf::CircleShape>& shapes, Camera& camera) {
    //
}

void SpawnFrictionTest(std::vector<Body>& bodies, std::vector<sf::CircleShape>& shapes, Camera& camera) {
    //
}

std::vector<std::pair<std::string, SceneFunc>> GetTestScenes() {
    return {
        {"Grid stress test (250 bodies)", [](auto& b, auto& s, auto& c) { SpawnGridOfBodies(b, s, c, 250); }},
        {"Two-body collision",            SpawnTwoBodyCollisionTest},
        {"Restitution test",              SpawnRestitutionTest},
        {"Friction test",                 SpawnFrictionTest},
    };
}