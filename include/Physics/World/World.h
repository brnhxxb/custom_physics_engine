#pragma once

#include <vector>

#include "Physics/Physics.h"
#include "Physics/BroadPhase.h"
#include "Physics/Collision/Solver/CollisionSolver.h"
#include "Physics/World_Bounds.h"
#include "Physics/Body.h"

class PhysicsWorld
{
public:
    explicit PhysicsWorld(const World_Bounds& bounds);

    void AddBody(Body* body);
    void Step(float dt);

private:

    void Integrate(float dt);
    void SolveCollisions();

    std::vector<Body*> m_bodies;

    //m_ из мейна
    Physics m_physics;
    BroadPhase m_broadphase;
    CollisionSystem m_solver;
    World_Bounds m_bounds;
};