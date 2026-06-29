#pragma once
#include <vector>
#include "PointMass.h"
#include "DistanceConstraint.h"

class PendulumSystem {
public:
    Vector2D gravity = {0.f, 981.f};
    int constraintIterations = 8;

    std::vector<PointMass> points;
    std::vector<DistanceConstraint> constraints;

    size_t addPoint(Vector2D pos, float mass) {
        points.push_back(PointMass(pos, mass));
        return points.size() - 1; // возвращаем индекс, а не ссылку
    }

    void addConstraint(size_t indexA, size_t indexB, float stiffness = 1.0f) {
        float restLen = (points[indexB].position - points[indexA].position).length();
        constraints.emplace_back(indexA, indexB, restLen, stiffness);
    }

    void update(float dt) {
        for (auto& p : points) {
            if (!p.isPinned())
                p.acceleration += gravity;
        }
        for (auto& p : points) p.integrate(dt, 0.999f); // или сделай поле класса

        for (int i = 0; i < constraintIterations; ++i) {
            for (auto& c : constraints) c.satisfy(points);
        }
    }
};