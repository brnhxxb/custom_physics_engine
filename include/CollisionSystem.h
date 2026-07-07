#pragma once
#include "Body.h"
#include <algorithm>

struct Contact { //на будущее 
	Body* a = nullptr;
	Body* b = nullptr;

	Vector2D normal;
	float penetration = 0.0f;

	float invMassA = 0.0f;
	float invMassB = 0.0f;

	Vector2D vA;
	Vector2D vB;

	float restitution = 0.0f;
	float friction = 0.0f;

	bool Generate(Body& bodyA, Body& bodyB) {
		Reset();

		a = &bodyA;
		b = &bodyB;

		Vector2D delta = b->position - a->position;
		float distance = delta.length();

		float radiusSum = a->radius + b->radius;

		if (distance >= radiusSum) return false;

		if (distance < 0.0001f) {
			delta = { 1.0f , 0.0f };
			distance = 1.0f;
		}

		normal = delta / distance;

		const float slop = 0.001f;
		const float percent = 0.8f;

		penetration = std::max(radiusSum - distance - slop, 0.0f);
		penetration *= percent;

		invMassA = 1.0f / a->mass;
		invMassB = 1.0f / b->mass;

		vA = a->position - a->previousPosition;
		vB = b->position - b->previousPosition;

		restitution = std::min(a->restitution, b->restitution);
		friction = std::sqrt(a->friction * b->friction);

		return true;
	}

	void Reset() {
		a = nullptr;
		b = nullptr;

		normal = { 0,0 };
		penetration = 0;

		invMassA = 0;
		invMassB = 0;

		vA = { 0,0 };
		vB = { 0,0 };

		restitution = 0;
		friction = 0;
	}
};

struct CollisionSystem {

	void Circle_to_Circle(Contact& contact) {
		//вычислить дельту, найти расстояние, проверить разность расстояния и суммы радиусов
		//если расстояние меньше суммы радиусов то пересечение
		//исправление - раздвинуть тела в разные стороны корректировать velocity position-prevPosition 

		float totalInvMass = contact.invMassA + contact.invMassB;
		if (totalInvMass == 0.f) return;

		float moveA = contact.penetration * (contact.invMassA / totalInvMass);
		float moveB = contact.penetration * (contact.invMassB / totalInvMass);

		contact.a->position -= contact.normal * moveA;
		contact.b->position += contact.normal * moveB;

		Vector2D shiftA = contact.normal * moveA;
		Vector2D shiftB = contact.normal * moveB;

		contact.a->position -= shiftA;
		contact.a->previousPosition -= shiftA;

		contact.b->position += shiftB;
		contact.b->previousPosition += shiftB;
	}

	void Resolve(Body& a, Body& b) {
		Vector2D normal = b.position - a.position;
		float distant = normal.length();
		float radiusSum = a.radius + b.radius;

		if (distant >= radiusSum) return;
		if (distant < 0.0001f) {
			return;
		}

		normal = normal / distant;

		Vector2D va = a.position - a.previousPosition;
		Vector2D vb = b.position - b.previousPosition;

		Vector2D relativeVelocity = vb - va;

		float velocityAlongNormal = relativeVelocity.x * normal.x + relativeVelocity.y * normal.y;
		if (velocityAlongNormal > 0) return;
		
		float e = std::min(a.restitution, b.restitution);

		float invMassA = 1.f / a.mass;
		float invMassB = 1.f / b.mass;
		float totalInvMass = invMassA + invMassB;

		if (totalInvMass == 0.f) return; //гасится импульс за счет одинаковой массы

		float j = -(1 + e) * velocityAlongNormal / totalInvMass;
		Vector2D impulse = normal * j;

		Vector2D newVa = va - impulse * invMassA;
		Vector2D newVb = vb + impulse * invMassB;

		a.previousPosition = a.position - newVa;
		b.previousPosition = b.position - newVb;
	}

	void ResolveFriction(Body& a, Body& b) {
		Vector2D delta = b.position - a.position;
		float distance = delta.length();

		float radiusSum = a.radius + b.radius;
		if (distance >= radiusSum) return;

		if (distance < 0.0001f) return;

		Vector2D normal = delta / distance;
		Vector2D tangent(-normal.y, normal.x);

		Vector2D vA = a.position - a.previousPosition;
		Vector2D vB = b.position - b.previousPosition;

		Vector2D relativeVelocity = vB - vA;

		if (relativeVelocity.length() < 0.01f) return;

		float velocityAlongTangent = relativeVelocity.dot(tangent); //скорость вдоль касательной

		float invMassA = 1.0f / a.mass;
		float invMassB = 1.0f / b.mass;
		float totalInvMass = invMassA + invMassB;

		if (totalInvMass == 0.0f) return;

		float velocityAlongNormal = relativeVelocity.dot(normal);

		float e = std::min(a.restitution, b.restitution);
		float j = -(1.0f + e) * velocityAlongNormal;
		j /= totalInvMass;

		float normalImpulseMagnitude = std::abs(j);

		float jt = -velocityAlongTangent;
		jt /= totalInvMass;
		
		float mu = std::sqrt(a.friction * b.friction);

		jt = std::clamp(jt, -mu * normalImpulseMagnitude, mu * normalImpulseMagnitude);

		Vector2D frictionImpulse = tangent * jt;

		Vector2D newVa = vA - frictionImpulse * invMassA;
		Vector2D newVb = vB + frictionImpulse * invMassB;

		a.previousPosition = a.position - newVa;
		b.previousPosition = b.position - newVb;
	}

};