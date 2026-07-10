cmake_minimum_required(VERSION 3.15)
project(Balancer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include) #для .h файлов

find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System)

add_executable(balancer
    "src/main.cpp"

#include
"include/Core/Settings.h"
"include/Core/SimulationLoop.h"
"include/Core/Vector2D.h"

"include/Physics/Body.h"
"include/Physics/BroadPhase.h"
"include/Physics/CollisionSystem.h"
"include/Physics/Physics.h"
"include/Physics/World_Bounds.h"

"include/Renderer/Camera.h"
"include/Renderer/Renderer.h"
 
"include/Shapes/AABB.h"
"include/Shapes/Circle.h"
"include/Shapes/Shape.h"

"include/Tests/TestSpawn.h" 
 
#src
"src/Core/SimulationLoop.cpp"
  
"src/Physics/BroadPhase.cpp"
"src/Physics/CollisionSystem.cpp" 
"src/Physics/Physics.cpp"  
"src/Physics/World_Bounds.cpp"
 
 
"src/Renderer/Camera.cpp"
"src/Renderer/Renderer.cpp"

"src/Shapes/Circle.cpp"
  
"src/Tests/TestSpawn.cpp"
)

target_link_libraries(balancer PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)