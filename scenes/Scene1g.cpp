#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene1g.h"
#include <MMath.h>
#include <QMath.h>

#include "../Debug.h"
#include "../Mesh.h"
#include "../Shader.h"
#include "../Body.h"
#include "../Light.h"
#include <glm/glm.hpp>

#include "../Camera.h"

Scene1g::Scene1g() : sphere{nullptr}, shader{nullptr}, mesh{nullptr},
                     drawInWireMode{false}
{
    Debug::Info("Created Scene0: ", __FILE__, __LINE__);
}

Scene1g::~Scene1g()
{
    Debug::Info("Deleted Scene0: ", __FILE__, __LINE__);
}

bool Scene1g::OnCreate()
{
    Debug::Info("Loading assets Scene0: ", __FILE__, __LINE__);
    sphere = new Body();
    sphere->OnCreate();
    sphere->SetScale(Vec3(1.2f,1.2f,1.2f));

    mesh = new Mesh("meshes/CoronaVirus.obj");
    mesh->OnCreate();

    texture = new Texture();
    texture->LoadImage("textures/evilEye.jpg");

    shader = new Shader("shaders/eyeCoronaVert.glsl", "shaders/eyeCoronaFrag.glsl");
    if (shader->OnCreate() == false)
    {
        std::cout << "Shader failed ... we have a problem\n";
    }

    flying_orb_shader_ = new Shader("shaders/eyeCoronaVert.glsl", "shaders/eyeCoronaFrag.glsl");
    if (flying_orb_shader_->OnCreate() == false)
    {
        std::cout << "Shader failed ... we have a problem\n";
    }


    flying_orb_ = new Body();
    flying_orb_->OnCreate();
    flying_orb_->SetPosition(Vec3(1.5f, 0.0f, 0.0f));
    flying_orb_->circular_radius = 2.0f;
    flying_orb_->circular_movement_speed = 2.0f;
    Quaternion rotation = QMath::angleAxisRotation(-90.0f, Vec3(0.0f, 1.0f, 0.0f));
    flying_orb_->SetOrientation(rotation * flying_orb_->GetOrientation());
    flying_orb_->SetScale(Vec3(0.2f,0.2f,0.2f));

    flying_orb_mesh_ = new Mesh("meshes/Sphere.obj");
    flying_orb_mesh_->OnCreate();

    camera_ = new Camera();
    camera_->OnCreate();

    projectionMatrix = MMath::perspective(45.0f, (16.0f / 9.0f), 0.5f, 100.0f);
    viewMatrix = MMath::lookAt(Vec3(0.0f, 0.0f, 5.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    return true;
}

void Scene1g::OnDestroy()
{
    Debug::Info("Deleting assets Scene0: ", __FILE__, __LINE__);
    sphere->OnDestroy();
    delete sphere;

    mesh->OnDestroy();
    delete mesh;

    shader->OnDestroy();
    delete shader;
}

void Scene1g::HandleEvents(const SDL_Event& sdlEvent)
{
    switch (sdlEvent.type)
    {
    case SDL_KEYDOWN:
        switch (sdlEvent.key.keysym.scancode)
        {
        case SDL_SCANCODE_W:
            drawInWireMode = !drawInWireMode;
            break;
        }
        break;

    case SDL_MOUSEMOTION:
        break;

    case SDL_MOUSEBUTTONDOWN:
        break;

    case SDL_MOUSEBUTTONUP:
        break;

    default:
        break;
    }
}

void Scene1g::Update(const float deltaTime)
{
    Quaternion rotation = QMath::angleAxisRotation(1.0f, Vec3(0.0f, 1.0f, 0.0f));
    sphere->SetOrientation(rotation * sphere->GetOrientation());
    if (sphere->GetPosition().y > 1.4f)
    {
        sphere->SetPosition(
            Vec3(
                sphere->GetPosition().x,
                1.4f,
                sphere->GetPosition().z
            )
        );

        lightDirection = -1;
    }
    else if (sphere->GetPosition().y < -1.5f)
    {
        sphere->SetPosition(
            Vec3(
                sphere->GetPosition().x,
                -1.5f,
                sphere->GetPosition().z
            )
        );
        lightDirection = 1;
    }
    else
    {
        sphere->SetPosition(
            Vec3(
                sphere->GetPosition().x,
                sphere->GetPosition().y + (deltaTime * lightDirection * 0.5f),
                sphere->GetPosition().z
            )
        );
    }
    sphere->Update(deltaTime);
    flying_orb_->circular_movement_center = sphere->GetPosition();
    flying_orb_->CircularMotionUpdate(deltaTime);
    Quaternion rotation_orb = QMath::angleAxisRotation(3.0f, Vec3(0.0f, 1.0f, 0.0f));
    flying_orb_->SetOrientation(rotation_orb * flying_orb_->GetOrientation());

}

void Scene1g::Render() const
{
    glEnable(GL_DEPTH_TEST);
    /// Set the background color then clear the screen
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (drawInWireMode)
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else
    {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    auto west_light = Light(
        Vec3(-90.0f, 0.0f, 0.0f),
        Vec4(0.031f, 0.29f, 0.38f, 0.0f),
        Vec4(0.131f, 0.39f, 0.48f, 0.0f),
        10.0f
    );

    auto east_light = Light(
        Vec3(90.0f, 0.0f, 0.0f),
        Vec4(0.73f, 0.26f, 0.18f, 0.0f),
        Vec4(0.83f, 0.36f, 0.28f, 0.0f),
        20.0f
    );

    auto up_light = Light(
        Vec3(0.0f, 90.0f, -5.0f),
        Vec4(0.49f, 0.74f, 0.76f, 0.0f),
        Vec4(0.59f, 0.84f, 0.86f, 0.0f),
        40.0f
    );

    auto down_light = Light(
        Vec3(0.0f, -90.0f, -5.0f),
        Vec4(0.09f, 0.86f, 0.69f, 0.0f),
        Vec4(0.19f, 0.96f, 0.79f, 0.0f),
        30.0f
    );
    Vec3 light_positions[4] = {
        east_light.light_position,
        west_light.light_position,
        up_light.light_position,
        down_light.light_position
    };
    Vec4 light_diffusions[4] = {
        east_light.light_diffusion,
        west_light.light_diffusion,
        up_light.light_diffusion,
        down_light.light_diffusion
    };

    Vec4 light_speculars[4] = {
        east_light.light_specular,
        west_light.light_specular,
        up_light.light_specular,
        down_light.light_specular
    };

    float light_specular_intensities[4] = {
        east_light.light_specular_intensity,
        west_light.light_specular_intensity,
        up_light.light_specular_intensity,
        down_light.light_specular_intensity
    };

    glUseProgram(shader->GetProgram());
    glBindTexture(GL_TEXTURE_2D, texture->getTextureID());

    glUniform3fv(shader->GetUniformID("light_positions[0]"), 4, *light_positions);
    glUniform4fv(shader->GetUniformID("light_diffusions[0]"), 4, *light_diffusions);
    glUniform4fv(shader->GetUniformID("light_speculars[0]"), 4, *light_speculars);
    glUniform1fv(shader->GetUniformID("light_specular_intensities[0]"), 4, light_specular_intensities);
    glUniform4fv(shader->GetUniformID("ambient_constant"), 1, Vec4(0.0f, 0.05f, 0.0f, 0.0f));

    glUniformMatrix4fv(shader->GetUniformID("projectionMatrix"), 1, GL_FALSE, camera_->GetProjectionMatrix());
    glUniformMatrix4fv(shader->GetUniformID("viewMatrix"), 1, GL_FALSE, camera_->GetViewMatrix());
    glUniformMatrix4fv(shader->GetUniformID("modelMatrix"), 1, GL_FALSE, sphere->GetModelMatrix());
    mesh->Render(GL_TRIANGLES);

    glUseProgram(flying_orb_shader_->GetProgram());
    glUniform3fv(flying_orb_shader_->GetUniformID("light_positions[0]"), 4, *light_positions);
    glUniform4fv(flying_orb_shader_->GetUniformID("light_diffusions[0]"), 4, *light_diffusions);
    glUniform4fv(flying_orb_shader_->GetUniformID("light_speculars[0]"), 4, *light_speculars);
    glUniform1fv(flying_orb_shader_->GetUniformID("light_specular_intensities[0]"), 4, light_specular_intensities);
    glUniform4fv(flying_orb_shader_->GetUniformID("ambient_constant"), 1, Vec4(0.0f, 0.2f, 0.0f, 0.0f));

    glUniformMatrix4fv(flying_orb_shader_->GetUniformID("projectionMatrix"), 1, GL_FALSE, camera_->GetProjectionMatrix());
    glUniformMatrix4fv(flying_orb_shader_->GetUniformID("viewMatrix"), 1, GL_FALSE, camera_->GetViewMatrix());
    glUniformMatrix4fv(flying_orb_shader_->GetUniformID("modelMatrix"), 1, GL_FALSE, flying_orb_->GetModelMatrix());
    flying_orb_mesh_->Render(GL_TRIANGLES);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}
