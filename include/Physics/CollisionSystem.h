#pragma once
#include "Body.h"
#include "Core/Vector2D.h"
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

	bool Generate(Body& bodyA, Body& bodyB);

	void Reset();
};

struct CollisionSystem {
	void PositionalCorrection(Contact& contact);
	void Resolve(Contact& contact);
	void ResolveFriction(Contact& contact);
};