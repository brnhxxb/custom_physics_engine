#pragma once
#include <vector>
#include "Physics/Body.h"
#include "Physics/World/World.h"

class SimulationLoop {
public:
    explicit SimulationLoop(PhysicsWorld& Physics_world);

    void Update(float frameDt);

private:
    PhysicsWorld& m_physicsWorld;
    float m_accumulator = 0.f;
};