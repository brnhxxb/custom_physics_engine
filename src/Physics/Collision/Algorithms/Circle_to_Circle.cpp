#include "Physics/Collision/Algorithms/Circle_to_Circle.h"

#include "Physics/Body.h"
#include "Physics/Collision/Contact/Contact.h"

#include <algorithm>

//пока старая реализация

bool Generate_Circle_to_Circle(
    Body& a,
    Body& b,
    Contact& contact
) {
    Vector2D delta = b.position - a.position;
    float distance = delta.length();

    float radiusSum = a.BoundingRadius() + b.BoundingRadius();

    if (distance >= radiusSum) return false;

    if (distance < 0.00001f) {
        delta = { 1.f , 0.f };
        distance = 1.f;
    }

    contact.a = &a;
    contact.b = &b;

    contact.normal = delta / distance;

    // Реальная геометрическая глубина проникновения
    contact.penetration = radiusSum - distance;
    
    contact.restitution = std::min(a.restitution , b.restitution);

    contact.friction = std::sqrt(a.friction * b.friction);

    return true;
}