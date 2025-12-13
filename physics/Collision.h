#pragma once
#include <Vector.h>

class Body;

namespace collision
{
    class Collision
    {
    public:
        /**
     * Check if two spheres collided and return true or false,
     * Assumes both bodies are spheres
     * @param body1 first sphere
     * @param body2 second sphere
     * @return boolean indicating if bodies have collided
     */
        static bool SphereSphereCollisionDetected(const Body* body1, const Body* body2);

        /**
         * Calculates the response between 2 spheres after they have collided
         * @param body1 first sphere
         * @param body2 second sphere
         */
        static void SphereSphereCollisionResponse(Body* body1, Body* body2);
        static bool SphereWallCollisionDetected(const Body* sphere, const MATH::Vec3& wall_point, const MATH::Vec3& wall_normal);
        static MATH::Vec3 SphereWallCollisionResponse(Body* body1, const MATH::Vec3& wall_normal, const MATH::Vec3& wall_point);
    };
}
