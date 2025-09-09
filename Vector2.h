#ifndef VEC2_H
#define VEC2_H
#include <iostream>

/*
    Explanation :

    so these operator overloaders are functions with fancy symbols and what they accept is
    lhs and rhs meaning the left hand operand and right hand operand
    ^^ some of them work like this

    go read cppreference.com on this they have good docs on it;
*/

struct Vec2
{
    float x, y;

    Vec2(float p_x, float p_y) : x(p_x), y(p_y) {};

    void operator+=(Vec2 &other) // <-- here other = rhs; since it is read like type.operator+=(type)
    {
        x += other.x;
        y += other.y;
    };
};

std::ostream &operator<<(std::ostream &p_ostream, Vec2 &other)
{
    p_ostream << " Vector2 ( " << other.x << ", " << other.y << ")\n";
    return p_ostream;
} // std::cout<<Position; - > Position.operator<<(ostream cout) {after all the modifications it returns what u need to put into the output buffer return cout;}
// cout cin are objects created by iostream header with alot of templated functions built in for io operations

#endif