#pragma once
#include "Vector2D.h"
#include "Body.h"

struct World_Bounds {
    float left;
    float right;
    float top;
    float bottom;

    float restitution = 0.0f; //сила отскока
    float sleepThreshold = 0.05f; //порог отстановки 

    void resolve(Body& body) {
        if (body.isSleeping) return; // спящее тело не трогаем вообще

        const float sleepClamp = 0.05f;

        if (body.position.x < left + body.radius) {
            body.position.x = left + body.radius;
            if (body.velocity.x < 0)
                body.velocity.x = -body.velocity.x * restitution;
            if (std::abs(body.velocity.x) < sleepClamp) body.velocity.x = 0;
        }
        
        if (body.position.x > right - body.radius) {
            body.position.x = right - body.radius;
            if (body.velocity.x > 0)
                body.velocity.x = -body.velocity.x * restitution;
            if (std::abs(body.velocity.x) < sleepClamp) body.velocity.x = 0;
        }

        if (body.position.y < top + body.radius) {
            body.position.y = top + body.radius;
            if (body.velocity.y < 0)
                body.velocity.y = -body.velocity.y * restitution;
            if (std::abs(body.velocity.y) < sleepClamp) body.velocity.y = 0;
        }

        if (body.position.y > bottom - body.radius) {
            body.position.y = bottom - body.radius;
            if (body.velocity.y > 0)
                body.velocity.y = -body.velocity.y * restitution;
            if (std::abs(body.velocity.y) < sleepClamp) body.velocity.y = 0;
        }
    }
};