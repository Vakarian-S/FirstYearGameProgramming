#pragma once
#include <Vector.h>

#include "../Body.h"

namespace forces
{
    class Forces
    {
        public:
        static Vec3 GetFrictionForce(const Body* body);
    };
}
