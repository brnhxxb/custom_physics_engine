#include "Physics/Collision/Solver/CollisionSolver.h"
#include "Physics/Collision/Contact/Contact.h"

#include "Core/Vector2D.h"

#include "Physics/Body.h"

#include <algorithm>

/*
Physics
Detection
Contact
Solving
*/
void CollisionSystem::PositionalCorrection(Contact& contact) {
	float invMassA = 1.0f / contact.a->mass;
	float invMassB = 1.0f / contact.b->mass;

	float totalInvMass = invMassA + invMassB;
	if (totalInvMass == 0.f) return;

	constexpr float slop = 0.001f;
	constexpr float percent = 0.8f;

	const float correctionDepth =
        std::max(contact.penetration - slop, 0.0f)
        * percent;

	if (correctionDepth <= 0.0f) return;

	const Vector2D correction = contact.normal * (correctionDepth / totalInvMass);
	
	const Vector2D shiftA = correction * invMassA;
    const Vector2D shiftB = correction * invMassB;

    contact.a->position -= shiftA;
    contact.a->previousPosition -= shiftA;

    contact.b->position += shiftB;
    contact.b->previousPosition += shiftB;
}

void CollisionSystem::Resolve(Contact& contact) {
	float totalInvMass = ( 1.0f/contact.a->mass) + ( 1.0f/contact.b->mass );
	if (totalInvMass == 0.f) return; //гасится импульс за счет одинаковой массы

	Vector2D vA = contact.a->position - contact.a->previousPosition;
	Vector2D vB = contact.b->position - contact.b->previousPosition;

	Vector2D relativeVelocity = vB - vA;

	float velocityAlongNormal = relativeVelocity.dot(contact.normal);
	if (velocityAlongNormal > 0.0f) return;

	float j = (-(1 + contact.restitution) * velocityAlongNormal) / totalInvMass;

	Vector2D impulse = contact.normal * j;

	Vector2D newVA = vA - impulse * (1.0f / contact.a->mass);
	Vector2D newVB = vB + impulse * (1.0f / contact.b->mass);

	contact.a->previousPosition = contact.a->position - newVA;
	contact.b->previousPosition = contact.b->position - newVB;
}

void CollisionSystem::ResolveFriction(Contact& contact) {
	Vector2D tangent(-contact.normal.y, contact.normal.x);

	Vector2D vA = contact.a->position - contact.a->previousPosition;
	Vector2D vB = contact.b->position - contact.b->previousPosition;

	Vector2D relativeVelocity = vB - vA;

	if (relativeVelocity.length() < 0.01f) return;

	float velocityAlongTangent = relativeVelocity.dot(tangent); //скорость вдоль касательной

	float totalInvMass = ( 1.0f/contact.a->mass) + ( 1.0f/contact.b->mass );

	if (totalInvMass == 0.0f) return;

	float velocityAlongNormal = relativeVelocity.dot(contact.normal);

	float j = -(1.0f + contact.restitution) * velocityAlongNormal;
	j /= totalInvMass;

	float normalImpulseMagnitude = std::abs(j);

	float jt = -velocityAlongTangent;
	jt /= totalInvMass;

	jt = std::clamp(
		jt,
		-contact.friction * normalImpulseMagnitude,
		contact.friction * normalImpulseMagnitude);

	Vector2D frictionImpulse = tangent * jt;

	Vector2D newVa = vA - frictionImpulse * (1.0f / contact.a->mass );
	Vector2D newVb = vB + frictionImpulse * (1.0f / contact.b->mass );

	contact.a->previousPosition = contact.a->position - newVa;
	contact.b->previousPosition = contact.b->position - newVb;
}