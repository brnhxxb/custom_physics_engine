#pragma once
#include <vector>
#include "Physics/Body.h"
#include "Physics/Physics.h"
#include "Physics/World_Bounds.h"
#include "Physics/CollisionSystem.h"
#include "Physics/BroadPhase.h"

class SimulationLoop {
public:
    SimulationLoop(Physics& physics, World_Bounds& world, CollisionSystem& collision, BroadPhase& broadPhase);

    void Update(std::vector<Body>& bodies, float frameDt);

private:
    Physics& m_physics;
    World_Bounds& m_world;
    CollisionSystem& m_collision;
    BroadPhase& m_broadPhase;
    float m_accumulator = 0.f;
};