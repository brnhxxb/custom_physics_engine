#pragma once
#include <cmath>

struct Vector2D {
    float x;
    float y;

    //конструктор
    Vector2D() : x(0), y(0) {}
    Vector2D(float x, float y) : x(x), y(y) {} //параметрический конструктор

    inline Vector2D operator + (const Vector2D& v) const { return { x + v.x, y + v.y }; }

    inline Vector2D operator - (const Vector2D& v) const { return { x - v.x, y - v.y }; }

    inline Vector2D operator * (float k) const { return { x * k, y * k }; }

    inline Vector2D operator / (float k) const { return { x / k, y / k }; }

    inline Vector2D& operator = (const Vector2D& other) {
        x = other.x;
        y = other.y;
        return *this;
    }

    inline Vector2D& operator += (const Vector2D& v) {
        x += v.x;
        y += v.y;
        return *this; //вернуть ссылку на обьект
    }

    inline Vector2D& operator -= (const Vector2D& v) {
        x -= v.x;
        y -= v.y;
        return *this;
    }

    inline Vector2D& operator *= (float k) {
        x *= k;
        y *= k;
        return *this;
    }

    float length() const { return std::sqrt(x * x + y * y); }

    inline Vector2D normalized() const {
        float len = length();
        if (len == 0) return { 0, 0 };
        return { x / len, y / len };
    }

    float dot (const Vector2D& other) const { return x * other.x + y * other.y; }
};
inline Vector2D operator*(float k, const Vector2D& v) { return { v.x * k, v.y * k }; }

