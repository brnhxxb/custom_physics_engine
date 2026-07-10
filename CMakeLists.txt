cmake_minimum_required(VERSION 3.15)
project(Balancer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include) #для .h файлов

find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System)

add_executable(balancer
    "src/main.cpp"

 "include/Physics/Body.h"

 "include/Physics/BroadPhase.h" 
 "include/Physics/CollisionSystem.h"
 "include/Physics/Physics.h"
 "include/Physics/World_Bounds.h"
 
 "src/Renderer/Camera.cpp"

 "include/TestSpawn.h"

 "src/Physics/BroadPhase.cpp"
 "src/Physics/CollisionSystem.cpp"
 "src/Physics/Physics.cpp"
 "src/Physics/World_Bounds.cpp"

 "src/Renderer/Camera.cpp"
)

target_link_libraries(balancer PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)