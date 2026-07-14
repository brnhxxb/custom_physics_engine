//знает о физике 
#include <iostream>

#include "Core/Settings.h"

#include "Physics/World/World.h"

#include "Physics/Collision/CollisionDetection.h"
#include "Physics/Collision/Contact/Contact.h"

PhysicsWorld::PhysicsWorld(const World_Bounds& bounds) : m_bounds(bounds) {}

void PhysicsWorld::AddBody(Body* body) { 
	m_bodies.push_back(body); }

void PhysicsWorld::Step(float dt)
{
    float subDt = dt / Settings::SubSteps;

    for (int i = 0; i < Settings::SubSteps; i++)
    {
        Integrate(subDt);

        for (Body* body : m_bodies)
        {
            m_bounds.resolve(*body);
        }

        SolveCollisions();
    }
}

void PhysicsWorld::Integrate(float dt) {
	for (Body* body : m_bodies) { m_physics.integrate(*body, dt); }
}

void PhysicsWorld::SolveCollisions()
{
    auto pairs = m_broadphase.FindPairs(m_bodies);

    constexpr int PositionIterations = 8;
    constexpr int VelocityIterations = 8;

    // позиционная коррекция
    for (int i = 0; i < PositionIterations; i++)
    {
        for (auto& pair : pairs)
        {
            Contact contact;

            if (CollisionDetection::GenerateContact(
                *pair.a,
                *pair.b,
                contact))
            {
                m_solver.PositionalCorrection(contact);
            }
        }
    }

    // импульсы
    for (int i = 0; i < VelocityIterations; i++)
    {
        for (auto& pair : pairs)
        {
            Contact contact;

            if (CollisionDetection::GenerateContact(
                *pair.a,
                *pair.b,
                contact))
            {
                m_solver.Resolve(contact);
                m_solver.ResolveFriction(contact);
            }
        }
    }
}