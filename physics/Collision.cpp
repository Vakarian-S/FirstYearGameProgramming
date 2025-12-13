#include "Collision.h"

#include <VMath.h>

#include "../Body.h"

namespace collision
{
    bool Collision::SphereSphereCollisionDetected(const Body* body1, const Body* body2)
    {
        const float center_distance = VMath::distance(body1->GetPosition(), body2->GetPosition());
        const float radii_sum = body1->GetRadius() + body2->GetRadius();
        return center_distance < radii_sum;
    }

    void Collision::SphereSphereCollisionResponse(Body* body1, Body* body2)
    {
        const Vec3 collision_normal = VMath::normalize(body2->GetPosition() - body1->GetPosition());
        const Vec3 velocity_delta = body1->GetVelocity() - body2->GetVelocity();
        const float relative_velocity = VMath::dot(velocity_delta, collision_normal);
        if (relative_velocity < VERY_SMALL) return;
        constexpr float restitution = 0.7f;
        const float impulse =
            (-(1 + restitution) * relative_velocity)
            / ((1.0f / body1->GetMass()) + (1.0f / body2->GetMass()));
        (body1->GetVelocity() + impulse * collision_normal / body1->GetMass()).print();
        (body2->GetVelocity() - impulse * collision_normal / body2->GetMass()).print();
        body1->SetVelocity(body1->GetVelocity() + impulse * collision_normal / body1->GetMass());
        body2->SetVelocity(body2->GetVelocity() - impulse * collision_normal / body2->GetMass());
    }

    bool Collision::SphereWallCollisionDetected(
        const Body* sphere,
        const Vec3& wall_point,
        const Vec3& wall_normal
    )
    {
        const Vec3 wall_to_sphere = sphere->GetPosition() - wall_point;
        const float distance = VMath::dot(wall_to_sphere, VMath::normalize(wall_normal));
        return std::abs(distance) <= sphere->GetRadius();
    }


    Vec3 Collision::SphereWallCollisionResponse(
        Body* body1,
        const Vec3& wall_normal,
        const Vec3& wall_point
    )
    {
        const Vec3 normal = VMath::normalize(wall_normal);
        const Vec3 projection = VMath::dot(-body1->GetVelocity(), normal) * normal;
        Vec3 final_velocity = body1->GetVelocity() + 2 * projection;

        const Vec3 wall_to_sphere = body1->GetPosition() - wall_point;
        const float current_distance = VMath::dot(wall_to_sphere, normal);

        if (const float penetration_depth = body1->GetRadius() - std::abs(current_distance); penetration_depth > 0)
        {
            const Vec3 new_position = body1->GetPosition() + penetration_depth * normal;
            body1->SetPosition(new_position);
        }

        return final_velocity;
    }
}
