#include "Scene2g.h"

#include <glew.h>
#include <iostream>
#include <QMath.h>
#include <SDL.h>
#include "Scene1g.h"

#include "../Debug.h"
#include "../Mesh.h"
#include "../Shader.h"
#include "../Body.h"
#include <glm/glm.hpp>

#include "../Camera.h"
#include "../Light.h"

Scene2g::Scene2g() :
    camera_(nullptr),
    four_light_shader_(nullptr),
    skull_body_(nullptr),
    skull_mesh_(nullptr),
    skull_texture_(nullptr),
    skull_trackball_(nullptr),
    eye_bodies_{},
    eye_body_(nullptr),
    eye_mesh_(nullptr),
    eye_texture_(nullptr),
    base_body_(nullptr),
    base_mesh_(nullptr),
    base_texture_(nullptr),
    draw_in_wire_mode_(false)
{
    Debug::Info("Created Scene2g: ", __FILE__, __LINE__);
}

Scene2g::~Scene2g()
{
    Debug::Info("Deleted Scene2g: ", __FILE__, __LINE__);
}

void Scene2g::CreateSkullBody()
{
    skull_body_ = new Body();
    skull_body_->OnCreate();
    skull_body_->SetPosition(Vec3(0.0f, 0.0f, 5.0f));
    skull_body_->SetScale(Vec3(2.5f,2.5f,2.5f));
    skull_mesh_ = new Mesh("meshes/Skull.obj");
    skull_mesh_->OnCreate();
    skull_texture_ = new Texture();
    skull_texture_->LoadImage("textures/skull_texture.jpg");
}

void Scene2g::CreateSkullEyes()
{
    const Quaternion rotation = QMath::angleAxisRotation(-90.0f, Vec3(0.0f, 1.0f, 0.0f));
    eye_bodies_[0] = new Body();
    eye_bodies_[0]->OnCreate();
    eye_bodies_[0]->SetPosition(Vec3(0.5f, 0.2f, 1.0f));
    eye_bodies_[0]->SetScale(Vec3(0.3f,0.3f,0.3f));
    eye_bodies_[0]->SetOrientation(rotation * eye_bodies_[0]->GetOrientation());
    eye_bodies_[1] = new Body();
    eye_bodies_[1]->OnCreate();
    eye_bodies_[1]->SetPosition(Vec3(-0.5f, 0.2f, 1.0f));
    eye_bodies_[1]->SetScale(Vec3(0.3f,0.3f,0.3f));
    eye_bodies_[1]->SetOrientation(rotation * eye_bodies_[1]->GetOrientation());
    eye_mesh_ = new Mesh("meshes/Sphere.obj");
    eye_mesh_->OnCreate();
    eye_texture_ = new Texture();
    eye_texture_->LoadImage("textures/evilEyeInverted.jpg");
}

void Scene2g::CreateSkullBase()
{
    base_body_ = new Body();
    base_body_->OnCreate();
    base_body_->SetPosition(Vec3(0.0f, -2.5f, 0.0f));
    const Quaternion rotation_base = QMath::angleAxisRotation(45.0f, Vec3(1.0f, 0.0f, 0.0f));
    base_body_->SetOrientation(rotation_base * base_body_->GetOrientation());
    base_body_->SetScale(Vec3(3.0f,3.0f,3.0f));
    base_mesh_ = new Mesh("meshes/Tetrahedron.obj");
    base_mesh_->OnCreate();
    base_texture_ = new Texture();
    base_texture_->LoadImage("textures/board.png");
}

bool Scene2g::OnCreate()
{
    Debug::Info("Loading assets Scene2g: ", __FILE__, __LINE__);
    Debug::Info("Loading Skull: ", __FILE__, __LINE__);

    four_light_shader_ = new Shader("shaders/4LightVert.glsl", "shaders/4LightFrag.glsl");
    if (four_light_shader_->OnCreate() == false)
    {
        std::cout << "Shader failed ... we have a problem\n";
    }

    CreateSkullBody();
    CreateSkullEyes();
    CreateSkullBase();

    camera_ = new Camera();
    camera_->OnCreate();
    camera_->SetView(camera_->GetOrientation(), Vec3(0.0f, 0.0f, -50.0f));
    camera_->SetSkyboxAmbient(Vec4(0.9f, 0.3f, 0.3f, 0.0f));

    skull_trackball_ = new Trackball();

    return true;
}

void Scene2g::OnDestroy()
{
    Debug::Info("Deleting assets Scene0: ", __FILE__, __LINE__);
    if (camera_ != nullptr)
    {
        camera_->OnDestroy();
        delete camera_;
        camera_ = nullptr;
    }
    if (four_light_shader_ != nullptr)
    {
        four_light_shader_->OnDestroy();
        delete four_light_shader_;
        four_light_shader_ = nullptr;
    }

    if (skull_body_ != nullptr)
    {
        skull_body_->OnDestroy();
        delete skull_body_;
        skull_body_ = nullptr;
    }
    if (skull_mesh_ != nullptr)
    {
        skull_mesh_->OnDestroy();
        delete skull_mesh_;
        skull_mesh_ = nullptr;
    }
    if (skull_texture_ != nullptr)
    {
        delete skull_texture_;
        skull_texture_ = nullptr;
    }
    if (skull_trackball_ != nullptr)
    {
        delete skull_trackball_;
        skull_trackball_ = nullptr;
    }
    for (auto& eye_body : eye_bodies_)
    {
        if (eye_body != nullptr)
        {
            eye_body->OnDestroy();
            delete eye_body;
            eye_body = nullptr;
        }
    }
    if (eye_body_ != nullptr)
    {
        eye_body_->OnDestroy();
        delete eye_body_;
        eye_body_ = nullptr;
    }
    if (eye_mesh_ != nullptr)
    {
        eye_mesh_->OnDestroy();
        delete eye_mesh_;
        eye_mesh_ = nullptr;
    }
    if (eye_texture_ != nullptr)
    {
        delete eye_texture_;
        eye_texture_ = nullptr;
    }
    if (base_body_ != nullptr)
    {
        delete base_body_;
        base_body_ = nullptr;
    }
    if (base_mesh_ != nullptr)
    {
        delete base_mesh_;
        base_mesh_ = nullptr;
    }
    if (base_texture_ != nullptr)
    {
        delete base_texture_;
        base_texture_ = nullptr;
    }
}

void Scene2g::RotateEyesToMouse(float mouse_x, float mouse_y) const
{
    // Mouse Position -> Pixel Space -> Camera Space -> World Space
    Vec4 mouse_position_pixel_space(
        mouse_x,
        mouse_y,
        0.0f,
        1.0f);

    const Matrix4 ndc_to_pixel = MMath::viewportNDC(1280, 720);
    Vec4 mouse_position_ndc_space = MMath::inverse(ndc_to_pixel) * mouse_position_pixel_space;
    mouse_position_ndc_space.z = -1;
    mouse_position_ndc_space.x *= -1; // Invert Axis
    mouse_position_ndc_space.y *= -1; // Invert Axis

    Vec4 mouse_position_camera_space = MMath::inverse(camera_->GetProjectionMatrix()) *
        mouse_position_ndc_space;
    mouse_position_camera_space = VMath::perspectiveDivide(mouse_position_camera_space);

    const Vec4 mouse_position_world_space = MMath::inverse(camera_->GetViewMatrix()) * mouse_position_camera_space;
    const Vec3 object_position = skull_body_->GetPosition();
    Vec3 mouse_to_object = mouse_position_world_space - object_position;
    mouse_to_object = VMath::normalize(mouse_to_object);

    // Assuming Camera does not move
    Vec3 forward_vector(0.0f, 0.0f, -1.0f);

    // Get Axis Between mouse position and forward of the screen
    Vec3 rotation_axis = VMath::cross(forward_vector, mouse_to_object);
    // Putting the mouse at the origin might cause an oopsie as the cross product of two similar vectors will return 0;
    if (VMath::mag(rotation_axis) < VERY_SMALL) return;
    Vec3 normalized_rotation_axis = VMath::normalize(rotation_axis);
    float angle = acos(VMath::dot(VMath::normalize(forward_vector), mouse_to_object));
    Quaternion rotation_to_mouse = QMath::angleAxisRotation(angle * 5, normalized_rotation_axis);
    Quaternion base_model_rotation = QMath::angleAxisRotation(-90, Vec3(0, 1, 0));
    Quaternion negated_parent_rotation = QMath::inverse(skull_body_->GetOrientation());
    Quaternion final_rotation = rotation_to_mouse * negated_parent_rotation * base_model_rotation;

    eye_bodies_[0]->SetOrientation(final_rotation);
    eye_bodies_[1]->SetOrientation(final_rotation);

}

void Scene2g::HandleEvents(const SDL_Event& sdlEvent)
{
    skull_trackball_->HandleEvents(sdlEvent);
    switch (sdlEvent.type)
    {
    case SDL_KEYDOWN:
        switch (sdlEvent.key.keysym.scancode)
        {
        case SDL_SCANCODE_W:
            draw_in_wire_mode_ = !draw_in_wire_mode_;
            break;
        default: break;
        }
        break;

    case SDL_MOUSEMOTION:
        {
            RotateEyesToMouse(static_cast<float>(sdlEvent.motion.x), static_cast<float>(sdlEvent.motion.y));
            break;
        }

    case SDL_MOUSEBUTTONDOWN:
        break;

    case SDL_MOUSEBUTTONUP:
        break;

    default:
        break;
    }
}


void Scene2g::Update(const float deltaTime)
{
}

void Scene2g::Render() const
{
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (draw_in_wire_mode_)
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    
    camera_->RenderSkyBox();
    RenderSkull();
    RenderBase();
    RenderEyes();
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

void Scene2g::RenderBase() const
{
    glUseProgram(four_light_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, base_texture_->getTextureID());

    auto west_light = Light(
        Vec3(-10.0f, 0.0f, 0.0f),
        Vec4(0.0f, 0.0f, 0.0f, 0.0f),
        Vec4(0.4f, 0.0f, 0.9f, 0.0f),
        30.0f
    );

    auto east_light = Light(
        Vec3(10.0f, 20.0f, 0.0f),
        Vec4(0.13f, 0.06f, 0.28f, 0.0f),
        Vec4(0.53f, 0.36f, 0.88f, 0.0f),
        60.0f
    );

    auto bottom_light = Light(
        Vec3(0.0f, -30.0f, 1.0f),
        Vec4(0.0f, 0.0f, 0.00f, 0.0f),
        Vec4(0.4f, 0.f, .0f, 0.0f),
        3.0f
    );

    auto top_light = Light(
        Vec3(0.0f, -30.0f, 0.0f),
        Vec4(0.0f, 0.0f, 0.00f, 0.0f),
        Vec4(0.0f, 0.0f, 0.0f, 0.0f),
        1.0f
    );


    Vec3 light_positions[4] = {
        east_light.light_position,
        west_light.light_position,
        bottom_light.light_position,
        top_light.light_position,
    };
    Vec4 light_diffusions[4] = {
        east_light.light_diffusion,
        west_light.light_diffusion,
        bottom_light.light_diffusion,
        top_light.light_diffusion,
    };

    Vec4 light_speculars[4] = {
        east_light.light_specular,
        west_light.light_specular,
        bottom_light.light_specular,
        top_light.light_specular,
    };

    float light_specular_intensities[4] = {
        east_light.light_specular_intensity,
        west_light.light_specular_intensity,
        bottom_light.light_specular_intensity,
        top_light.light_specular_intensity,
    };

    skull_body_->SetOrientation(skull_trackball_->getQuat());
    glUniform3fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_positions[0]")), 4, *light_positions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_diffusions[0]")), 4, *light_diffusions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_speculars[0]")), 4, *light_speculars);
    glUniform1fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_specular_intensities[0]")), 4,
                 light_specular_intensities);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.0f, 0.0f, 0.0f, 0.0f));
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("projectionMatrix")), 1, GL_FALSE,
                       camera_->GetProjectionMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("viewMatrix")), 1, GL_FALSE,
                       camera_->GetViewMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("modelMatrix")), 1, GL_FALSE,
                       skull_body_->GetModelMatrix() * base_body_->GetModelMatrix());
    base_mesh_->Render(GL_TRIANGLES);
}

void Scene2g::RenderSkull() const
{
    glUseProgram(four_light_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, skull_texture_->getTextureID());


    auto west_light = Light(
        Vec3(-90.0f, 0.0f, 0.0f),
        Vec4(0.0f, 0.0f, 0.0f, 0.0f),
        Vec4(0.4f, 0.0f, 0.9f, 0.0f),
        60.0f
    );

    auto east_light = Light(
        Vec3(90.0f, 20.0f, 0.0f),
        Vec4(0.13f, 0.06f, 0.28f, 0.0f),
        Vec4(1.0f, 0.5f, 1.0f, 0.0f),
        60.0f
    );

    auto bottom_light = Light(
        Vec3(0.0f, -30.0f, 1.0f),
        Vec4(0.0f, 0.0f, 0.00f, 0.0f),
        Vec4(0.4f, 0.f, .0f, 0.0f),
        3.0f
    );

    auto top_light = Light(
        Vec3(0.0f, -30.0f, 0.0f),
        Vec4(0.0f, 0.0f, 0.00f, 0.0f),
        Vec4(0.0f, 0.0f, 0.0f, 0.0f),
        1.0f
    );


    Vec3 light_positions[4] = {
        east_light.light_position,
        west_light.light_position,
        bottom_light.light_position,
        top_light.light_position,
    };
    Vec4 light_diffusions[4] = {
        east_light.light_diffusion,
        west_light.light_diffusion,
        bottom_light.light_diffusion,
        top_light.light_diffusion,
    };

    Vec4 light_speculars[4] = {
        east_light.light_specular,
        west_light.light_specular,
        bottom_light.light_specular,
        top_light.light_specular,
    };

    float light_specular_intensities[4] = {
        east_light.light_specular_intensity,
        west_light.light_specular_intensity,
        bottom_light.light_specular_intensity,
        top_light.light_specular_intensity,
    };

    skull_body_->SetOrientation(skull_trackball_->getQuat());
    glUniform3fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_positions[0]")), 4, *light_positions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_diffusions[0]")), 4, *light_diffusions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_speculars[0]")), 4, *light_speculars);
    glUniform1fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_specular_intensities[0]")), 4,
                 light_specular_intensities);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.0f, 0.0f, 0.0f, 0.0f));
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("projectionMatrix")), 1, GL_FALSE,
                       camera_->GetProjectionMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("viewMatrix")), 1, GL_FALSE,
                       camera_->GetViewMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("modelMatrix")), 1, GL_FALSE,
                       skull_body_->GetModelMatrix());
    skull_mesh_->Render(GL_TRIANGLES);
}

void Scene2g::RenderEyes() const
{
    glUseProgram(four_light_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, eye_texture_->getTextureID());

    auto west_light = Light(
        Vec3(0.0f, 10.0f, 0.0f),
        Vec4(1.0f, 0.0f, 0.0f, 0.0f),
        Vec4(1.0f, 0.0f, 0.0f, 0.0f),
        50.0f
    );

    auto east_light = Light(
        Vec3(0.0f, 0.0f, 0.0f),
        Vec4(0.0f, 0.0f, 0.0f, 0.0f),
        Vec4(0.0f, 0.0f, 0.0f, 0.0f),
        0.0f
    );


    Vec3 light_positions[2] = {
        east_light.light_position,
        west_light.light_position,
    };
    Vec4 light_diffusions[4] = {
        east_light.light_diffusion,
        west_light.light_diffusion,
    };

    Vec4 light_speculars[4] = {
        east_light.light_specular,
        west_light.light_specular,
    };

    float light_specular_intensities[4] = {
        east_light.light_specular_intensity,
        west_light.light_specular_intensity,
    };


    glUniform3fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_positions[0]")), 2, *light_positions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_diffusions[0]")), 2, *light_diffusions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_speculars[0]")), 2, *light_speculars);
    glUniform1fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_specular_intensities[0]")), 2,
                 light_specular_intensities);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.0f, 0.0f, 0.0f, 0.0f));

    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("projectionMatrix")), 1, GL_FALSE,
                       camera_->GetProjectionMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("viewMatrix")), 1, GL_FALSE,
                       camera_->GetViewMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("modelMatrix")), 1, GL_FALSE,
                       skull_body_->GetModelMatrix() * eye_bodies_[0]->GetModelMatrix());
    eye_mesh_->Render(GL_TRIANGLES);

    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.0f, 0.0f, 0.0f, 0.0f));
    glUniform3fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_positions[0]")), 2, *light_positions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_diffusions[0]")), 2, *light_diffusions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_speculars[0]")), 2, *light_speculars);
    glUniform1fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_specular_intensities[0]")), 2,
                 light_specular_intensities);

    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("projectionMatrix")), 1, GL_FALSE,
                       camera_->GetProjectionMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("viewMatrix")), 1, GL_FALSE,
                       camera_->GetViewMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("modelMatrix")), 1, GL_FALSE,
                       skull_body_->GetModelMatrix() * eye_bodies_[1]->GetModelMatrix());
    eye_mesh_->Render(GL_TRIANGLES);
}
