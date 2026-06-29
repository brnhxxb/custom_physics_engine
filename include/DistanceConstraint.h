#pragma once
#include "PointMass.h"
#include <vector>

struct DistanceConstraint {
    size_t a;
    size_t b;
    float restLength;
    float stiffness;

    DistanceConstraint(size_t indexA, size_t indexB, float restLen, float stiffness_ = 1.0f)
        : a(indexA), b(indexB), restLength(restLen), stiffness(stiffness_) {}

    void satisfy(std::vector<PointMass>& points) {
        PointMass& pa = points[a];
        PointMass& pb = points[b];

        Vector2D delta = pb.position - pa.position;
        float currentLength = delta.length();
        if (currentLength == 0.f) return;

        float diff = (currentLength - restLength) / currentLength;
        float invMassSum = pa.invMass + pb.invMass;
        if (invMassSum == 0.f) return;

        Vector2D correction = delta * diff * stiffness;

        pa.position += correction * (pa.invMass / invMassSum);
        pb.position -= correction * (pb.invMass / invMassSum);
    }
};