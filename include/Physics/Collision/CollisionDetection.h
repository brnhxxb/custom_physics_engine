#pragma once

struct Body;
struct Contact;

class CollisionDetection {
    public:
        static bool GenerateContact (
            Body& a,
            Body& b,
            Contact& contact
        );
};