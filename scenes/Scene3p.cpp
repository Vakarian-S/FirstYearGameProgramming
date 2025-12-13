#include "Scene3p.h"

#include <glew.h>
#include <QMath.h>
#include <SDL_events.h>

#include "../Debug.h"

Scene3p::Scene3p() : camera_()
{
}

bool Scene3p::create_jellyfish_head()
{
    jellyfish_head_body_ = new Body();
    jellyfish_head_body_->OnCreate();
    jellyfish_head_body_->SetScale(Vec3(4.0f, 4.0f, 4.0f));
    jellyfish_head_body_->SetPosition(Vec3(0, 1.0f, -10.0f));

    jellyfish_head_shader_ = new Shader("shaders/reflectionVert.glsl", "shaders/reflectionFrag.glsl");
    if (jellyfish_head_shader_->OnCreate() == false)
    {
        Debug::Error("JellyFish Head Shader Failed", __FILE__, __LINE__);
    }

    jellyfish_head_mesh_ = new Mesh("meshes/Sphere.obj");
    if (jellyfish_head_mesh_->OnCreate() == false)
    {
        Debug::Error("JellyFish Head Mesh Failed", __FILE__, __LINE__);
    }

    jellyfish_head_texture_ = new Texture();
    jellyfish_head_texture_->LoadImage("textures/blank.jpg");

    return true;
}

bool Scene3p::create_jellyfish_anchors()
{
    const Vec3 center_point = Vec3(0.0f, -2.5f, -10.0f);
    const float radius = 2.5f; // Radius of the circle
    const Vec3 initial_anchor_position{-4.5f, -2.5f, -10.0f};
    for (int i = 0; i < num_of_anchors_; i++)
    {
        jellyfish_anchors_bodies_.emplace_back(new Body());
        jellyfish_anchors_bodies_[i]->OnCreate();

        // Calculate angle for this anchor
        float angle = (static_cast<float>(i) / static_cast<float>(num_of_anchors_)) * 2.0f * M_PI;
        // Calculate position based on angle
        Vec3 anchor_position = Vec3(
            center_point.x + cos(angle) * radius, // X position
            center_point.y,                       // Y position (constant, as we're on the x-plane)
            center_point.z + sin(angle) * radius  // Z position
        );

        jellyfish_anchors_bodies_[i]->SetPosition(anchor_position);
        jellyfish_anchors_bodies_[i]->SetScale(Vec3(0.5f, 0.5f, 0.5f));
        jellyfish_anchors_bodies_[i]->SetRadius(0.5f);

    }
    return true;
}

bool Scene3p::create_jellyfish_tentacles()
{
    for (int i = 0; i < num_of_anchors_; i++)
    {
        for (int j = 0; j < spheres_per_anchor_; j++)
        {
            tentacle_sphere_bodies_.emplace_back(new Body());
            tentacle_sphere_bodies_[i * num_of_anchors_ + j]->OnCreate();
            tentacle_sphere_bodies_[i * num_of_anchors_ + j]->SetPosition(
                jellyfish_anchors_bodies_[i]->GetPosition() + Vec3(0.0f, -spacing_ * static_cast
                                                                   <float>(j) - 1.0f, 0.0f));
            tentacle_sphere_bodies_[i * num_of_anchors_ + j]->SetScale(Vec3(0.2f, 0.2f, 0.2f));
            tentacle_sphere_bodies_[i * num_of_anchors_ + j]->SetRadius(0.1f);
        }
    }
    return true;
}

void Scene3p::render_jellyfish_head() const
{
    glUseProgram(jellyfish_head_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_CUBE_MAP, jellyfish_head_texture_->getTextureID());
    glUniformMatrix4fv(
        static_cast<GLint>(jellyfish_head_shader_->GetUniformID("projection_matrix")),
        1,
        GL_FALSE,
        camera_.GetProjectionMatrix()
    );
    glUniformMatrix4fv(
        static_cast<GLint>(jellyfish_head_shader_->GetUniformID("view_matrix")),
        1,
        GL_FALSE,
        camera_.GetViewMatrix()
    );
    glUniformMatrix4fv(
        static_cast<GLint>(jellyfish_head_shader_->GetUniformID("model_matrix")),
        1,
        GL_FALSE,
        jellyfish_head_body_->GetModelMatrix()
    );
    Vec3 forwardDirection = Vec3(0.0, 0.0, -1.0);
    Vec3 rotatedDirection = QMath::rotate(forwardDirection, camera_.GetOrientation());
    Vec3 cameraEffectivePosition =
        Vec3(
            rotatedDirection.x,
            rotatedDirection.y,
            -rotatedDirection.z
        )
        * 25.0;
    glUniform3fv(
        static_cast<GLint>(jellyfish_head_shader_->GetUniformID("camera_position")),
        1,
        cameraEffectivePosition
    );
    jellyfish_head_mesh_->Render(GL_TRIANGLES);
}

void Scene3p::render_jellyfish_anchors() const
{
    glUseProgram(jellyfish_head_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, jellyfish_head_texture_->getTextureID());
    glUniformMatrix4fv(
        static_cast<GLint>(jellyfish_head_shader_->GetUniformID("projection_matrix")),
        1,
        GL_FALSE,
        camera_.GetProjectionMatrix()
    );
    glUniformMatrix4fv(
        static_cast<GLint>(jellyfish_head_shader_->GetUniformID("view_matrix")),
        1,
        GL_FALSE,
        camera_.GetViewMatrix());
    glUniform4fv(static_cast<GLint>(jellyfish_head_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.0f, 0.7f, 0.1f, 0.0f));
    for (int i = 0; i < num_of_anchors_; i++)
    {
        glUniformMatrix4fv(
            static_cast<GLint>(jellyfish_head_shader_->GetUniformID("model_matrix")),
            1,
            GL_FALSE,
            jellyfish_anchors_bodies_[i]->GetModelMatrix()
        );
        jellyfish_head_mesh_->Render(GL_TRIANGLES);
    }
}

void Scene3p::render_jellyfish_tentacles() const
{
    glUseProgram(jellyfish_head_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, jellyfish_head_texture_->getTextureID());
    glUniformMatrix4fv(
        static_cast<GLint>(jellyfish_head_shader_->GetUniformID("projection_matrix")),
        1,
        GL_FALSE,
        camera_.GetProjectionMatrix()
    );
    glUniformMatrix4fv(
        static_cast<GLint>(jellyfish_head_shader_->GetUniformID("view_matrix")),
        1,
        GL_FALSE,
        camera_.GetViewMatrix());
    glUniform4fv(static_cast<GLint>(jellyfish_head_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.0f, 0.7f, 0.1f, 0.0f));
    for (int i = 0; i < num_of_anchors_ * spheres_per_anchor_; i++)
    {
        glUniformMatrix4fv(
            static_cast<GLint>(jellyfish_head_shader_->GetUniformID("model_matrix")),
            1,
            GL_FALSE,
            tentacle_sphere_bodies_[i]->GetModelMatrix()
        );
        jellyfish_head_mesh_->Render(GL_TRIANGLES);
    }
}

void Scene3p::apply_gravity_to_anchors(const float delta_time)
{
    for (int i = 0; i < num_of_anchors_; i++)
    {
        for (int j = 0; j < spheres_per_anchor_; j++)
        {
            const int tentacle_sphere_index = j + num_of_anchors_ * i;
            const float c = 3.5f;
            Vec3 drag_force = -c * tentacle_sphere_bodies_[tentacle_sphere_index]->GetVelocity();

            /*if (VMath::mag(tentacle_sphere_bodies_[tentacle_sphere_index]->GetVelocity()) > 100.0f)
            {
                drag_force = -c * tentacle_sphere_bodies_[tentacle_sphere_index]->GetVelocity() * VMath::mag(
                    tentacle_sphere_bodies_[tentacle_sphere_index]->GetVelocity());
                
                std::cout << "My Drag Force: \n";
                drag_force.print();
            }*/

            tentacle_sphere_bodies_[tentacle_sphere_index]->ApplyForce(Vec3(0.0f, -5.0f, 0.0f) + drag_force);
            tentacle_sphere_bodies_[tentacle_sphere_index]->UpdateVelocity(delta_time);
            tentacle_sphere_bodies_[tentacle_sphere_index]->rod_constraint(
                delta_time,
                j == 0
                    ? jellyfish_anchors_bodies_[i]->GetPosition()
                    : tentacle_sphere_bodies_[tentacle_sphere_index - 1]->GetPosition(),
                static_cast<float>(i % 3) + 1.0f
            );

            tentacle_sphere_bodies_[tentacle_sphere_index]->UpdatePosition(delta_time);
        }
    }
}

void Scene3p::HandleEvents(const SDL_Event& sdlEvent)
{
    camera_.HandleEvents(sdlEvent);
    switch (sdlEvent.type)
    {
    case SDL_KEYDOWN:
        switch (sdlEvent.key.keysym.scancode)
        {
        case SDL_SCANCODE_W:
            jellyfish_head_body_->SetPosition(jellyfish_head_body_->GetPosition() + Vec3(0.0f, 0.0f, -1.0f));
            for (int i = 0; i < num_of_anchors_; i++)
            {
                jellyfish_anchors_bodies_[i]->SetPosition(
                    jellyfish_anchors_bodies_[i]->GetPosition()
                    + Vec3(0.0f, 0.0f, -1.0f)
                );
            }
            break;
        case SDL_SCANCODE_A:
            jellyfish_head_body_->SetPosition(jellyfish_head_body_->GetPosition() + Vec3(-1.0f, 0.0f, 0.0f));
            for (int i = 0; i < num_of_anchors_; i++)
            {
                jellyfish_anchors_bodies_[i]->SetPosition(
                    jellyfish_anchors_bodies_[i]->GetPosition()
                    + Vec3(-1.0f, 0.0f, 0.0f)
                );
            }
            break;
        case SDL_SCANCODE_D:
            jellyfish_head_body_->SetPosition(jellyfish_head_body_->GetPosition() + Vec3(1.0f, 0.0f, 0.0f));
            for (int i = 0; i < num_of_anchors_; i++)
            {
                jellyfish_anchors_bodies_[i]->SetPosition(
                    jellyfish_anchors_bodies_[i]->GetPosition()
                    + Vec3(1.0f, 0.0f, 0.0f)
                );
            }
            break;
        case SDL_SCANCODE_S:
            jellyfish_head_body_->SetPosition(jellyfish_head_body_->GetPosition() + Vec3(0.0f, 0.0f, 1.0f));
            for (int i = 0; i < num_of_anchors_; i++)
            {
                jellyfish_anchors_bodies_[i]->SetPosition(
                    jellyfish_anchors_bodies_[i]->GetPosition()
                    + Vec3(0.0f, 0.0f, 1.0f)
                );
            }
            break;
        case SDL_SCANCODE_E:
            {
                Quaternion rotation = QMath::angleAxisRotation(5.0f, Vec3(0.0f, 1.0f, 0.0f));
                jellyfish_head_body_->SetOrientation(jellyfish_head_body_->GetOrientation() * rotation);
                for (int i = 0; i < num_of_anchors_; i++)
                {
                    Vec3 position_relative_to_head =
                        jellyfish_anchors_bodies_[i]->GetPosition() - jellyfish_head_body_->GetPosition();
                    Vec3 rotated_position_around_head = QMath::rotate(position_relative_to_head, rotation);
                    jellyfish_anchors_bodies_[i]->SetPosition(
                        rotated_position_around_head + jellyfish_head_body_->GetPosition());
                    jellyfish_anchors_bodies_[i]->SetOrientation(
                        jellyfish_anchors_bodies_[i]->GetOrientation() * rotation);
                }
                break;
            }
        case SDL_SCANCODE_Q:
            {
                Quaternion rotation = QMath::angleAxisRotation(-5.0f, Vec3(0.0f, 1.0f, 0.0f));
                jellyfish_head_body_->SetOrientation(jellyfish_head_body_->GetOrientation() * rotation);
                for (int i = 0; i < num_of_anchors_; i++)
                {
                    Vec3 position_relative_to_head =
                        jellyfish_anchors_bodies_[i]->GetPosition() - jellyfish_head_body_->GetPosition();
                    Vec3 rotated_position_around_head = QMath::rotate(position_relative_to_head, rotation);
                    jellyfish_anchors_bodies_[i]->SetPosition(
                        rotated_position_around_head + jellyfish_head_body_->GetPosition());
                    jellyfish_anchors_bodies_[i]->SetOrientation(
                        jellyfish_anchors_bodies_[i]->GetOrientation() * rotation);
                }
                break;
            }
        }
    }
}

bool Scene3p::OnCreate()
{
    // ** Camera ** 
    std::vector<std::string> skybox_textures = {
        "textures/Underwater Box_Posx.png",
        "textures/Underwater Box_Posy.png",
        "textures/Underwater Box_Posz.png",
        "textures/Underwater Box_Negx.png",
        "textures/Underwater Box_Negy.png",
        "textures/Underwater Box_Negz.png",
    };
    camera_.OnCreate(skybox_textures);

    create_jellyfish_head();
    create_jellyfish_anchors();
    create_jellyfish_tentacles();
    return true;
}

void Scene3p::Update(const float deltaTime)
{
    apply_gravity_to_anchors(deltaTime);
}

void Scene3p::OnDestroy()
{
}


void Scene3p::Render() const
{
    /** Initialize Scene **/
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.2f, 0.0f, 0.5f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    camera_.RenderSkyBox();
    render_jellyfish_head();
    render_jellyfish_anchors();
    render_jellyfish_tentacles();

    /** Close Render **/
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}
