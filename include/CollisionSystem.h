#pragma once
#include "Body.h"

//struct Contact { //на будущее 
//	Body* a;
//	Body* b;
//
//	Vector2D normal;
//	float penetration;
//};

struct CollisionSystem {

	void Circle_to_Circle(Body& a, Body& b) {
		//вычислить дельту, найти расстояние, проверить разность расстояния и суммы радиусов
		//если расстояние меньше суммы радиусов то пересечение
		//исправление - раздвинуть тела в разные стороны корректировать velocity position-prevPosition 
		Vector2D delta = b.position - a.position;  //получен вектор от А до В
		float distance = delta.length();

		float radiusSum = a.radius + b.radius;

		if (distance >= radiusSum) return;

		if (distance < 0.0001f) {
			delta = { 1.0f , 0.f };
			distance = 1.f;
		}
		
		float penetration = radiusSum - distance;
		Vector2D normal = delta.normalized();

		float invMassA = 1.f / a.mass;
		float invMassB = 1.f / b.mass;

		float totalInvMass = invMassA + invMassB;
		if (totalInvMass == 0.f) return;

		float moveA = penetration * (invMassA / totalInvMass);
		float moveB = penetration * (invMassB / totalInvMass);

		a.position -= normal * moveA;
		b.position += normal * moveB;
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

		if (distance < 0.0001f) return;

		Vector2D normal = delta / distance;
		Vector2D tangent(-normal.y, normal.x);

		Vector2D vA = a.position - a.previousPosition;
		Vector2D vB = b.position - b.previousPosition;

		Vector2D relativeVelocity = vB - vA;

		float velocityAlongTangent = relativeVelocity.dot(tangent); //скорость вдоль касательной

		float invMassA = 1.0f / a.mass;
		float invMassB = 1.0f / b.mass;
		float totalInvMass = invMassA + invMassB;

		if (totalInvMass == 0.0f) return;

		//

		float velocityAlongNormal = relativeVelocity.dot(normal);

		if (velocityAlongNormal > 0.0f) return;

		float e = std::min(a.restitution, b.restitution);
		float j = -(1.0f + e) * velocityAlongNormal;
		j /= totalInvMass;

		float jt = -velocityAlongTangent;
		jt /= totalInvMass;
		
		float mu = std::sqrt(a.friction * b.friction);

		jt = std::clamp(jt, -mu * j, mu * j);

		//jt - касательный импульс
		//mu - коэф трения
		//j - нормальный импульс

		Vector2D frictionImpulse = tangent * jt;

		Vector2D newVa = vA - frictionImpulse * invMassA;
		Vector2D newVb = vB + frictionImpulse * invMassB;

		a.previousPosition = a.position - newVa;
		b.previousPosition = b.position - newVb;
	}

};