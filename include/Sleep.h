#pragma once
#include "Body.h"

struct SleepSystem {
    float sleepThreshold = 0.05f;
    float sleepTime = 0.5f;

    void update(Body& body, float dt)
    {
        if (body.isSleeping) return; //ничего не делаем

        float v2 = body.velocity.x * body.velocity.x +
                   body.velocity.y * body.velocity.y;

        if (v2 < sleepThreshold * sleepThreshold) {
            body.sleepTimer += dt;
            if (body.sleepTimer > sleepTime) {
                body.isSleeping = true;
                body.velocity = {0, 0};
            }
        }
        else {
            body.sleepTimer = 0.f;
        }
    }
};