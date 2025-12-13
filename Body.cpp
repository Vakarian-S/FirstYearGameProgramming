#include "Body.h"
#include <QMath.h>

#include <MMath.h>

Body::Body(): position_{}, velocity_{}, acceleration_{}, mass_{1.0f}, mesh_{nullptr}, texture_{nullptr}
{
}

Body::~Body()
{
}

void Body::Update(float deltaTime)
{
    if (VMath::mag(velocity_) < 0.1f)
    {
        velocity_ = Vec3(0, 0, 0);
        if (VMath::mag(acceleration_) < 0.1f)
        {
            acceleration_ = Vec3(0, 0, 0);
            return;
        }
    }

    position_ += velocity_ * deltaTime + 0.5f * acceleration_ * deltaTime * deltaTime;
    velocity_ += acceleration_ * deltaTime;
}

void Body::ApplyForce(Vec3 force)
{
    acceleration_ = force / mass_;
}

void Body::AddForce(Vec3 force)
{
    acceleration_ += force / mass_;
}

void Body::ApplyTorque(Vec3& torque)
{
    angular_acceleration_ = MMath::inverse(rotational_inertia_) * torque;
}

void Body::UpdateAngularVelocity(float deltaTime)
{
    // ωf = ωi + αt
    if (angular_acceleration_ == nullptr) return;
    angular_velocity_ += angular_acceleration_ * deltaTime;
}

void Body::LinearVelocityToAngularVelocity()
{
    if (VMath::mag(velocity_) < VERY_SMALL)
    {
        angular_velocity_ = Vec3(0, 0, 0);
        return;
    }
    const float magnitude = VMath::mag(velocity_) / radius_; // Radius to 2.5f;
    const Vec3 direction = VMath::normalize(VMath::cross(
        Vec3(0.0f, 1.0f, 0.0f),
        velocity_
    ));
    angular_velocity_ = direction * magnitude;
}

void Body::UpdateOrientation(float delta_time)
{
    if (angular_velocity_ == nullptr || VMath::mag(angular_velocity_) < VERY_SMALL) return;

    const Vec3 axis = VMath::normalize(angular_velocity_);
    const float angle_radians = VMath::mag(angular_velocity_) * delta_time;

    if (angle_radians < VERY_SMALL) return;

    const float angle_degrees = angle_radians * RADIANS_TO_DEGREES;

    const Quaternion rotation = QMath::angleAxisRotation(angle_degrees, axis);
    orientation_ = rotation * orientation_;
}

void Body::UpdatePosition(float delta_time)
{
    position_.x += velocity_.x * delta_time + 0.5f * acceleration_.x * powf(delta_time, 2);
    position_.y += velocity_.y * delta_time + 0.5f * acceleration_.y * powf(delta_time, 2);
    position_.z += velocity_.z * delta_time + 0.5f * acceleration_.z * powf(delta_time, 2);
}

void Body::UpdateVelocity(float delta_time)
{
    velocity_.x += acceleration_.x * delta_time;
    velocity_.y += acceleration_.y * delta_time;
    velocity_.z += acceleration_.z * delta_time;
}

void Body::UpdateVelocity(Vec3 normal_plane)
{
    Vec3 radius_vector_direction = normal_plane * radius_;
    float radius_magnitude = radius_;
    Vec3 radius_vector = radius_vector_direction * radius_magnitude;
    velocity_ =
        VMath::cross(angular_velocity_, radius_vector);
}

Matrix4 Body::GetModelMatrix() const
{
    // Model matrix sets the scale, rotation, and position of the mesh
    const Matrix4 translation = MMath::translate(position_);
    const Matrix4 rotation = MMath::toMatrix4(orientation_);
    const Matrix4 scale = MMath::scale(scale_);
    return translation * rotation * scale;
}

void Body::rod_constraint(float delta_time, Vec3 anchor_point, float rod_length)
{
    const Vec3 rod_vector = anchor_point - position_;

    if (VMath::mag(rod_vector) < VERY_SMALL) return;

    const float position_constraint = VMath::mag(rod_vector) - rod_length;

    const float jacobian = VMath::dot(rod_vector, velocity_) / VMath::mag(rod_vector);

    constexpr float baumgarte_stabilization_parameter = 0.15f;

    const float bias = -(baumgarte_stabilization_parameter / delta_time) * position_constraint;

    const float lagrangian_multiplier = -mass_ * (jacobian + bias);

    const Vec3 jacobian_transposed = rod_vector / VMath::mag(rod_vector);
    Vec3 delta_velocity = jacobian_transposed * lagrangian_multiplier / mass_;

    velocity_ += delta_velocity;
}

bool Body::OnCreate()
{
    rotational_inertia_.loadIdentity();
    const float sphere_inertia = 2.0f * mass_ * radius_ * radius_ / 5.0f + mass_ * radius_ * radius_;
    rotational_inertia_ = MMath::scale(sphere_inertia, sphere_inertia, sphere_inertia);
    return true;
}

void Body::CircularMotionUpdate(const float delta_time)
{
    circular_movement_angle += circular_movement_speed * delta_time;
    position_.x = circular_movement_center.x + circular_radius * cos(circular_movement_angle);
    position_.y = circular_movement_center.y;
    position_.z = circular_movement_center.y + circular_radius * sin(circular_movement_angle);
}

void Body::OnDestroy()
{
}

void Body::Render() const
{
}

void Body::StraightLineConstraint(float slope, float y_intercept, float delta_time)
{
    float position_constraint = position_.y - slope * position_.x - y_intercept;
    float jv = velocity_.y - slope * velocity_.x; // Velocity Constraint
    float baumgarte_stabilization_parameter = 0.1f;
    float bias = baumgarte_stabilization_parameter * position_constraint / delta_time;
    float JJT = slope * slope + 1;
    float lagrangian_multiplier = (-jv - bias) / (1 / mass_ * JJT); // This is lambda
    Vec3 JT = Vec3(-slope, 1, 0); // Jacobian Transposed
    Vec3 change_in_velocity = 1 / mass_ * JT * lagrangian_multiplier;
    velocity_ += change_in_velocity * delta_time;
}
