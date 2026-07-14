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

"include/Physics/World/World.h"

"include/Physics/Collision/CollisionDetection.h"
"include/Physics/Collision/Solver/CollisionSolver.h"
"include/Physics/Collision/Contact/Contact.h"
"include/Physics/Collision/Algorithms/Circle_to_Circle.h"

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

"src/Physics/World/World.cpp"

"src/Physics/Collision/CollisionDetection.cpp"
"src/Physics/Collision/Solver/CollisionSolver.cpp"
"src/Physics/Collision/Algorithms/Circle_to_Circle.cpp"

"src/Physics/Physics.cpp"  
"src/Physics/World_Bounds.cpp"

"src/Renderer/Camera.cpp"
"src/Renderer/Renderer.cpp"

"src/Shapes/Circle.cpp"
  
"src/Tests/TestSpawn.cpp"
 "include/Physics/Collision/Algorithms/Box_to_Box.h" "src/Physics/Collision/Algorithms/Box_to_Box.cpp" "include/Physics/Collision/Geometry/Projection.h" "src/Physics/Collision/Geometry/Projection.cpp" "include/Physics/Collision/Geometry/Axis.h" "include/Physics/Collision/Geometry/SAT.h" "src/Physics/Collision/Geometry/Axis.cpp")

target_link_libraries(balancer PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)