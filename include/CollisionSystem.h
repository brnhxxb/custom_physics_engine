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

		float radiusSum = this->a->BoundingRadius() + this->b->BoundingRadius();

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

	void PositionalCorrection(Contact& contact) {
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

	void Resolve(Contact& contact) {
		float totalInvMass = contact.invMassA + contact.invMassB;
		if (totalInvMass == 0.f) return; //гасится импульс за счет одинаковой массы

		Vector2D relativeVelocity = contact.vB - contact.vA;

		float velocityAlongNormal = relativeVelocity.dot(contact.normal);
		if (velocityAlongNormal > 0.0f) return;

		float j = ( - (1 + contact.restitution) * velocityAlongNormal) / totalInvMass;

		Vector2D impulse = contact.normal * j;

		Vector2D newVA = contact.vA - impulse * contact.invMassA;
		Vector2D newVB = contact.vB + impulse * contact.invMassB;

		contact.a->previousPosition = contact.a->position - newVA;
		contact.b->previousPosition = contact.b->position - newVB;
	}


	void ResolveFriction(Contact& contact) {
		Vector2D tangent(-contact.normal.y , contact.normal.x);

		Vector2D relativeVelocity = contact.vB - contact.vA;

		if (relativeVelocity.length() < 0.01f) return;

		float velocityAlongTangent = relativeVelocity.dot(tangent); //скорость вдоль касательной
		
		float totalInvMass = contact.invMassA + contact.invMassB;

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

		Vector2D newVa = contact.vA - frictionImpulse * contact.invMassA;
		Vector2D newVb = contact.vB + frictionImpulse * contact.invMassB;

		contact.a->previousPosition = contact.a->position - newVa;
		contact.b->previousPosition = contact.b->position - newVb;
	}

};