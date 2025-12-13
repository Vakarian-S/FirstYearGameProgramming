#include "Forces.h"

#include "../Body.h"
namespace forces
{
    Vec3 Forces::GetFrictionForce(const Body* body)
    {
        // Ff = coefficient * Fn
        if (VMath::mag(body->GetVelocity()) < 0.1f) return Vec3 { 0, 0, 0 };
        const float normal_force = body->GetMass() * 10.0f;
        constexpr float coefficient_of_friction = 0.9f;
        Vec3 force = coefficient_of_friction * normal_force * VMath::inverse(VMath::normalize(body->GetVelocity()));
        return force;
    }
} 


