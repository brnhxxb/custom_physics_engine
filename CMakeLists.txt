cmake_minimum_required(VERSION 3.15)
project(Balancer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include) #для .h файлов

find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System)

add_executable(balancer
    "src/main.cpp"
 "include/Rendering/Camera.h" 
 "include/Physics/CollisionSystem.h"   
 "include/Physics/BroadPhase.h" 
 "include/Tests/TestSpawn.h"  
 "include/Shapes/Shape.h" 
 "include/Shapes/Circle.h"  
 "src/Rendering/Camera.cpp" "src/Physics/Physics.cpp" "src/Physics/World_Bounds.cpp" "src/Physics/BroadPhase.cpp" "src/Shapes/Circle.cpp"  "src/Physics/CollisionSystem.cpp" "src/Tests/TestSpawn.cpp" "include/Core/Settings.h" "include/Core/SimulationLoop.h" "src/Core/SimulationLoop.cpp" "include/Rendering/Renderer.h" "src/Rendering/Renderer.cpp")

target_link_libraries(balancer PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)