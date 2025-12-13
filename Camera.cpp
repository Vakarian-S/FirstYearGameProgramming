#include "Camera.h"

#include <glew.h>
#include <SDL.h>
#include <MMath.h>

Camera::Camera()
{
    projection = MMath::perspective(45.0f, (16.0f / 9.0f), 0.5f, 10000.0f);
    orientation = Quaternion(1.0f, Vec3(0.0f, 0.0f, 0.0f));
    position = Vec3(0.0f, 0.0f, -25.0f);
    view = MMath::toMatrix4(orientation) * MMath::translate(position);
}

void Camera::SetView(const Quaternion& orientation_, const Vec3& position_)
{
    orientation = orientation_;
    position = position_;
}

void Camera::OnDestroy() const
{
    if (skybox_)
    {
        skybox_->OnDestroy();
        delete skybox_;
    }
}

Camera::~Camera() = default;

bool Camera::OnCreate()
{
    skybox_ = new SkyBox("textures/StarSkyboxPosx.png",
                         "textures/StarSkyboxPosy.png",
                         "textures/StarSkyboxPosz.png",
                         "textures/StarSkyboxNegx.png",
                         "textures/StarSkyboxNegy.png",
                         "textures/StarSkyboxNegz.png");

    if (skybox_->OnCreate() == false)
    {
        return false;
    }
    return true;
}

bool Camera::OnCreate(const std::vector<std::string>& skybox_textures)
{
    skybox_ = new SkyBox(
        skybox_textures[0].c_str(),
        skybox_textures[1].c_str(),
        skybox_textures[2].c_str(),
        skybox_textures[3].c_str(),
        skybox_textures[4].c_str(),
        skybox_textures[5].c_str()
    );

    if (skybox_->OnCreate() == false)
    {
        return false;
    }
    return true;
}

void Camera::HandleEvents(const SDL_Event& sdlEvent)
{
    trackball.HandleEvents(sdlEvent);
    orientation = trackball.getQuat();
}

/// Our PASS tutor didn't like the name Render since it can't render itself. 
/// I hope this meets with his approval
void Camera::RenderSkyBox() const
{
    if (skybox_ == nullptr) return;
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glUseProgram(skybox_->GetShader()->GetProgram());
    glUniform4fv(skybox_->GetShader()->GetUniformID("ambient_constant"), 1, skybox_->GetAmbient());
    glUniformMatrix4fv(skybox_->GetShader()->GetUniformID("projectionMatrix"), 1, GL_FALSE, projection);
    glUniformMatrix4fv(skybox_->GetShader()->GetUniformID("viewMatrix"), 1, GL_FALSE, MMath::toMatrix4(orientation));
    /// Here I has turned on the shader and set the matricies. The shader will remain in this state
    /// until I turn off the shader. In Skybox::Render, I will bind the textures, because that is where
    /// they are, then draw the cube.  
    skybox_->Render();
    glEnable(GL_DEPTH_TEST);
    glUseProgram(0);
}
