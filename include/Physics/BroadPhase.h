#pragma once
#include <vector>
#include "Physics/Body.h"

struct PotentialPair {
	Body* a;
	Body* b;
};

struct BroadPhase {
	std::vector<PotentialPair> FindPairs(std::vector<Body*>& bodies);

private:
	bool Overlap(const AABB& a, const AABB& b);
};