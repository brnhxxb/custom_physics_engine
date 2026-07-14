//не должен знать о физике 
//вызывает только world.Step(dt)
#include <vector>

#include "Core/Settings.h"
#include "Core/SimulationLoop.h"

#include "Physics/World/World.h"

SimulationLoop::SimulationLoop(PhysicsWorld& Physics_world) : m_physicsWorld(Physics_world) {}

void SimulationLoop::Update(float frameDt) {
    m_accumulator += std::min(frameDt, Settings::MaxFrameDt);

    while (m_accumulator >= Settings::FixedDt) {
        m_physicsWorld.Step(Settings::FixedDt);
        m_accumulator -= Settings::FixedDt;
    }
}