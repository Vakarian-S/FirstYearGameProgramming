#pragma once
/// The camera still doesn't exist mathamatically but there is utility in placeing the
/// view and projections matricies in class. Might as well call it a camera.
#include <Vector.h>
#include <Matrix.h>
#include <Quaternion.h>

#include "SkyBox.h"
#include "Trackball.h"
using namespace MATH;

union SDL_Event;

class Camera
{
private:
    Quaternion orientation;
    Vec3 position;
    Matrix4 projection;
    Matrix4 view;
    Trackball trackball;
    SkyBox* skybox_;
    Vec3 camera_target_;

public:
    Camera();
    ~Camera();
    bool OnCreate();
    bool OnCreate(const std::vector<std::string>& skybox_textures);
    void OnDestroy() const;
    void RenderSkyBox() const;
    void HandleEvents(const SDL_Event& sdlEvent);

    /// Some getters and setters
    Matrix4 GetViewMatrix() const
    {
        const auto center_point = Vec3(0.0f, 0.0f, 0.0f);
        Vec3 translated_position = center_point - camera_target_;

        return MMath::translate(position) *
            MMath::toMatrix4(orientation) *
            MMath::translate(translated_position);
    }

    Matrix4 GetProjectionMatrix() const
    {
        return projection;
    }

    Quaternion GetOrientation() const { return orientation; }
    void SetOrientation(Quaternion orientation_) { orientation = orientation_; }

    void SetCameraTarget(const Vec3& target_pos) { camera_target_ = target_pos; }
    Vec3 GetCameraTarget() const { return camera_target_; }

    void SetPosition (const Vec3& position_) { position = position_; }
    Vec3 GetPosition() const { return position; }

    void SetTrackballConstraints (bool x_constraint, bool y_constraint, bool z_constraint)
    {
        trackball.SetTrackballOnX(x_constraint);
        trackball.SetTrackballOnY(y_constraint);
        trackball.SetTrackballOnZ(z_constraint);
    }

    void SetView(const Quaternion& orientation_, const Vec3& position_);

    void SetSkyboxAmbient(const Vec4& ambient) const { skybox_->SetAmbient(ambient); }

    SkyBox GetSkybox() const { return *skybox_; }
};
