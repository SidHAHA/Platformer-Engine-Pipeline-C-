# ifndef VECTOR_H
# define VECTOR_H

# include <math.h>

class Vector2
{
public:
    float x, y;
    
    Vector2() : x(0.0f), y(0.0f) {}
    Vector2(float _x, float _y) {
        x = _x;
        y = _y;
    }

    const Vector2 direction() const {
        return Vector2(x / magnitude(), y / magnitude());
    }

    const float magnitude() const {
        return sqrt(x*x + y*y);
    }

    static float dot(Vector2 vec1, Vector2 vec2)
    {
        return vec1.x * vec2.x + vec1.y * vec2.y;
    }


    // operator overloads

    Vector2 operator+(const Vector2& other) const
    {
        return Vector2(x + other.x, y + other.y);
    }
    Vector2 operator-(const Vector2& other) const
    {
        return Vector2(x - other.x, y - other.y);
    }
    Vector2 operator*(const float& scalar) const
    {
        return Vector2(x * scalar, y * scalar);
    }
    Vector2 operator+=(const Vector2& incr)
    {
        x += incr.x;
        y += incr.y;

        return *this;
    }
    Vector2 operator-=(const Vector2& decr)
    {
        x -= decr.x;
        y -= decr.y;

        return *this;
    }
    bool operator==(const Vector2& other)
    {
        return x == other.x && y == other.y;
    }
    bool operator!=(const Vector2& other)
    {
        return x != other.x || y != other.y;
    }
};

# endif