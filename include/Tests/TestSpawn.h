#pragma once

#include <memory>

#include <vector>
#include <cmath>
#include <cstdlib>
#include <functional>

#include <SFML/Graphics.hpp>

#include "../Core/Vector2D.h"
#include "../Physics/Body.h"
#include "../Rendering/Camera.h"

//сценарий
using SceneFunc = std::function<void(std::vector<Body>&, std::vector<sf::CircleShape>&, Camera&)>;

sf::Color HSVtoRGB(float h, float s, float v);

void SpawnGridOfBodies(
    std::vector<Body>& bodies,
    std::vector<sf::CircleShape>& shapes,
    Camera& camera,
    int count,
    float radius = 0.1f,
    float startX = 1.0f,
    float startY = 1.0f,
    int columns = 10,
    float mass = 1.0f,
    float restitution = 0.5f,
    float damping = 0.99f,
    float friction = 0.4f);

void SpawnTwoBodyCollisionTest(std::vector<Body>& bodies, std::vector<sf::CircleShape>& shapes, Camera& camera);
void SpawnRestitutionTest(std::vector<Body>& bodies, std::vector<sf::CircleShape>& shapes, Camera& camera);
void SpawnFrictionTest(std::vector<Body>& bodies, std::vector<sf::CircleShape>& shapes, Camera& camera);

std::vector<std::pair<std::string, SceneFunc>> GetTestScenes();