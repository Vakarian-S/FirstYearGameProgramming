#ifndef BODY_H
#define BODY_H
#include <Matrix.h>
#include <Quaternion.h>
#include <Vector.h> /// This is in GameDev
using namespace MATH;

/// Just forward declair these classes so I can define a pointer to them
/// Used later in the course
class Mesh;
class Texture;

class Body
{
public:
    Body();
    ~Body();

private: /// Physics stuff
    Vec3 position_;
    Vec3 velocity_;
    Vec3 acceleration_;
    Quaternion orientation_; // When in 3D, we need a quaternion rather than just an angle
    float mass_ = 1.0f;
    float scale_legacy_ = 1.0f;

    Vec3 scale_ = Vec3(1.0f, 1.0f, 1.0f);
  
    
    float radius_ = 1.0f;
    Vec3 angular_velocity_; // rads/s
    Vec3 angular_acceleration_;
    Matrix3 rotational_inertia_;

private: /// Graphics stuff 
    Mesh* mesh_;
    Texture* texture_;

public:
    Vec3 circular_movement_center = Vec3(0.0f, 0.0f, 0.0f);
    float circular_radius = 0.05f;
    float circular_movement_angle = 0.0f;
    float circular_movement_speed = 0.05f;
    bool OnCreate();
    void OnDestroy();
    void Update(float deltaTime);
    void Render() const;
    void StraightLineConstraint(float slope, float y_intercept, float delta_time);

    /**
     * Sets the current acceleration to the given force.
     * @param force 
     */
    void ApplyForce(Vec3 force);

    /**
     * Adds a new force to the current acceleration.
     * @param force 
     */
    void AddForce(Vec3 force);

    // Getters
    Quaternion GetOrientation() { return orientation_; }
    Vec3 GetAcceleration() const { return acceleration_; }
    Vec3 GetAngularAcceleration() { return angular_acceleration_; }
    Vec3 GetAngularVelocity() { return angular_velocity_; }
    Vec3 GetPosition() const { return position_; }
    Vec3 GetVelocity() const { return velocity_; }
    float GetMass() const { return mass_; }
    float GetRadius() const { return radius_; }
    Vec3 GetScale() const { return scale_; }

    // Setters
    void SetAcceleration(const Vec3& accel) { acceleration_ = accel; }
    void SetAngularAcceleration(const Vec3& value) { angular_acceleration_ = value; }
    void SetAngularVelocity(const Vec3& value) { angular_velocity_ = value; }
    void SetMass(const float value) { mass_ = value; }
    void SetOrientation(const Quaternion& value) { orientation_ = value; }
    void SetPosition(const Vec3& value) { position_ = value; }
    void SetRadius(const float value) { radius_ = value; }
    void SetScale(const Vec3& value) { scale_ = value; }
    void SetVelocity(const Vec3& value) { velocity_ = value; }


    void CircularMotionUpdate(float delta_time);


    /**
     * Updates angular acceleration using torque and rotational inertia
     * @param torque 
     */
    void ApplyTorque(Vec3& torque);

    /**
     *  Updates angular velocity using rotational equations of motion
     * @param delta_time 
     */
    void UpdateAngularVelocity(float delta_time);
    void LinearVelocityToAngularVelocity();

    /**
     * Updates orientation quaternion using the angular velocity
     * @param delta_time 
     */
    void UpdateOrientation(float delta_time);

    /**
	 * Update position using the equations of motion. It's handy
	 * later on with constraints to have these as separate methods
     * @param delta_time 
     */
    void UpdatePosition(float delta_time);


    /**
     * Update velocity using the equations of motion. It's handy
     * later on with constraints to have these as separate methods
     * @param delta_time 
     */

    void UpdateVelocity(float delta_time);
    void UpdateVelocity(Vec3 normal_plane);
    /**
     * Build a model matrix to send to the GPU
     * @return 
     */
    Matrix4 GetModelMatrix() const;

    void rod_constraint(float delta_time, Vec3 anchor_point, float rod_length);
};

#endif
