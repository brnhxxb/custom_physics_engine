cmake_minimum_required(VERSION 3.15)
project(Balancer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include) #для .h файлов

find_package(SFML CONFIG REQUIRED COMPONENTS Graphics Window System)

add_executable(balancer
    "src/main.cpp"
 "include/Camera.h" "include/CollisionSystem.h"   "include/BroadPhase.h" "include/TestSpawn.h"  "include/Shape.h" "include/Circle.h" )

target_link_libraries(balancer PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)