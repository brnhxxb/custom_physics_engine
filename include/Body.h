//#pragma once
//#include <memory>
//#include "Vector2D.h"
//#include "AABB.h"
//#include "Shape.h"
////#include "Circle.h"
//
//struct Body {
//    Vector2D position;
//    Vector2D previousPosition;
//
//    Vector2D force; //сила
//
//    float mass;
//
//    float restitution = 0.5f;
//    float damping;
//    float friction = 0.4f;
//
//    std::unique_ptr<Shape> shape; //вместо float radius;
//
//    AABB GetAABB() const { return shape->GetAABB(position); } //делегируем чтобы каждый обьект сам считал свою коллизию }
//    
//    //временный метод
//    float GetRadius() const {
//        if (shape->GetType() == ShapeType::Circle) return static_cast<Circle*>(shape.get())->radius;
//        return 0.f;
//    }
//};
////нужно отвязаться от радиуса и хранить указатель на форму обьекта


#pragma once

#include <memory>

#include "Vector2D.h"
#include "AABB.h"
#include "Shape.h"
struct Body {
    Vector2D position;
    Vector2D previousPosition;
    Vector2D force;
    float mass;
    float restitution = 0.5f;
    float damping;
    float friction = 0.4f;

    std::unique_ptr<Shape> shape;

    float BoundingRadius() const { return shape->BoundingRadius(); }

    AABB GetAABB() const { return shape->GetAABB(position); }
};