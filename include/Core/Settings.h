#pragma once

namespace Settings {
    constexpr float FixedDt = 1.f / 60.f;
    constexpr int SubSteps = 6; //
    constexpr float MaxFrameDt = 0.25f;

    constexpr int WindowWidth = 800;
    constexpr int WindowHeight = 600;
    constexpr int FramerateLimit = 144;

    constexpr float DefaultCameraScale = 50.f;
    constexpr float MinCameraScale = 5.f;
    constexpr float MaxCameraScale = 250.f;
}