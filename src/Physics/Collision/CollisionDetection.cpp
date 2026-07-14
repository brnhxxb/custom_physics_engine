#include "Physics/Collision/CollisionDetection.h"

#include "Physics/Body.h"
#include "Physics/Collision/Contact/Contact.h"
#include "Physics/Collision/Algorithms/Circle_to_Circle.h"

bool CollisionDetection::GenerateContact(
    Body& a,
    Body& b,
    Contact& contact
) {
    ShapeType typeA = a.shape->GetType();
    ShapeType typeB = b.shape->GetType();

    if (typeA == ShapeType::Circle &&  //и так с каждым вариантом (чет дохуя)
        typeB == ShapeType::Circle) 
        {
            return Generate_Circle_to_Circle(a , b , contact);
        }
    return false;
}
//добавить ифку для ShapeType::Box