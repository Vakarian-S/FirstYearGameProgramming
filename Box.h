#pragma once
#include <Vector.h>

class Box
{
public:
    MATH::Vec3 position;
    float width, height, depth;

    Box();
    Box(MATH::Vec3 position, float width, float height, float depth): position(position), width(width), height(height), depth(depth) {}
};
