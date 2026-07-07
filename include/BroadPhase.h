#pragma once
#include <vector>
#include "Body.h"

struct PotentialPair {
	Body* a;
	Body* b;
};

struct BroadPhase {
	std::vector<PotentialPair> FindPairs(std::vector<Body>& bodies) {
		std::vector<PotentialPair> pairs;

		for (size_t i = 0; i < bodies.size(); i++) {
			for (size_t j = i + 1; j < bodies.size(); j++) {
				if (Overlap(bodies[i].GetAABB(), bodies[j].GetAABB())) {
					pairs.push_back	({
						&bodies[i],
						&bodies[j]
					});
				}
			}
		}
		return pairs;
	}

private:
	bool Overlap(const AABB& a, const AABB& b) {
		if (a.max.x < b.min.x) return false;
		if (a.min.x > b.max.x) return false;

		if (a.max.y < b.min.y) return false;
		if (a.min.y > b.max.y) return false;

		return true;
	}
};