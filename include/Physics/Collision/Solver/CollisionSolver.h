#pragma once
#include "Core/Vector2D.h"
#include "Physics/Collision/Contact/Contact.h"
#include "Physics/Body.h"

struct CollisionSystem {
	void PositionalCorrection(Contact& contact);
	void Resolve(Contact& contact);
	void ResolveFriction(Contact& contact);
};