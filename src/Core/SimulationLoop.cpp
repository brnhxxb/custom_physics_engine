#include "Core/SimulationLoop.h"
#include "Core/Settings.h"

SimulationLoop::SimulationLoop(
    Physics& physics,
    World_Bounds& world,
    CollisionSystem& collision,
    BroadPhase& broadPhase)
    : m_physics(physics),
    m_world(world),
    m_collision(collision),
    m_broadPhase(broadPhase) {
}

void SimulationLoop::Update(std::vector<Body>& bodies, float frameDt) {
    m_accumulator += std::min(frameDt, Settings::MaxFrameDt);

    Contact contact;
    while (m_accumulator >= Settings::FixedDt) {
        for (int i = 0; i < Settings::SubSteps; i++) {
            float subDt = Settings::FixedDt / static_cast<float>(Settings::SubSteps);

            for (Body& body : bodies) m_physics.integrate(body, subDt);
            for (Body& body : bodies) m_world.resolve(body);

            auto pairs = m_broadPhase.FindPairs(bodies);
            for (auto& pair : pairs) {
                if (contact.Generate(*pair.a, *pair.b)) {
                    m_collision.PositionalCorrection(contact);
                    m_collision.Resolve(contact);
                    m_collision.ResolveFriction(contact);
                }
            }
        }
        m_accumulator -= Settings::FixedDt;
    }
}