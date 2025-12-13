#include "Scene4g.h"

#include <glew.h>
#include <SDL_stdinc.h>
#include <SDL_events.h>

#include "../Debug.h"

Scene4g::Scene4g()
{
}

Scene4g::~Scene4g()
{
}


bool Scene4g::OnCreate()
{
    Debug::Info("Creating Scene4p", __FILE__, __LINE__);

    camera_.OnCreate();
    std::vector<std::string> skybox_textures = {
        "textures/Underwater Box_Posx.png",
        "textures/Underwater Box_Posy.png",
        "textures/Underwater Box_Posz.png",
        "textures/Underwater Box_Negx.png",
        "textures/Underwater Box_Negy.png",
        "textures/Underwater Box_Negz.png",
    };
    camera_.OnCreate(skybox_textures);
    camera_.SetPosition(Vec3(0.0f, 0.0f, -80.0f));
    camera_.SetTrackballConstraints(false, true, false);
    camera_.SetSkyboxAmbient(Vec4(0.5f, 0.5f, 1.0f, 0.0f));


    /** JellyFish Head **/
    jellyfish_head_body_ = new Body();
    jellyfish_head_body_->OnCreate();
    jellyfish_head_body_->SetRadius(6.0f);
    jellyfish_head_body_->SetScale(Vec3(6.0f, 6.0f, 6.0f));
    jellyfish_head_body_->SetPosition(Vec3(-1.5, 4, -45));

    jellyfish_head_mesh_ = new Mesh("meshes/Sphere.obj");
    jellyfish_head_mesh_->OnCreate();

    jellyfish_head_shader_ = new Shader("shaders/Scene4g/NoiseVert.glsl", "shaders/Scene4g/mirrorFrag.glsl");
    if (jellyfish_head_shader_->OnCreate() == false)
    {
        std::cout << "Shader failed ... we have a problem\n";
    }

    create_jellyfish_anchors();
    create_jellyfish_tentacles();

    terrain_body_ = new Body();
    terrain_body_->OnCreate();
    terrain_body_->SetScale(Vec3(30.0f, 30.0f, 30.0f));
    terrain_body_->SetPosition(Vec3(0.0f, -20.0f, 0.0f));
    terrain_body_->SetOrientation(Quaternion(0.707f, Vec3(0.707f, 0.0f, 0.0f)));

    terrain_mesh_ = new Mesh("meshes/Plane.obj");
    terrain_mesh_->OnCreate();
    terrain_texture_ = new Texture();
    terrain_texture_->LoadImage("textures/board.png");

    terrain_height_map_ = new Texture();
    terrain_height_map_->LoadImage("textures/terrainHeight.png");

    terrain_normal_map_ = new Texture();
    terrain_normal_map_->LoadImage("textures/terrainNormal.png");

    terrain_diffuse_map_ = new Texture();
    terrain_diffuse_map_->LoadImage("textures/terrainDiffuse.png");

    tessellation_shader_ = new Shader(
        "shaders/tessTexturePhongVert.glsl",
        "shaders/tessTexturePhongFrag.glsl",
        "shaders/tessTexturePhongCtrl.glsl",
        "shaders/tessTexturePhongEval.glsl"
    );
    tessellation_level_ = 32.0f;
    if (tessellation_shader_->OnCreate() == false)
    {
        Debug::Error("Tesselation Shader Failed", __FILE__, __LINE__);
    }

    return true;
}

bool Scene4g::create_jellyfish_anchors()
{
    const Vec3 center_point = jellyfish_head_body_->GetPosition() + Vec3(0.0f, -2.5f, 0.0f);
    const float radius = 2.5f; // Radius of the circle
    for (int i = 0; i < num_of_anchors_; i++)
    {
        jellyfish_anchors_bodies_.emplace_back(new Body());
        jellyfish_anchors_bodies_[i]->OnCreate();

        // Calculate angle for this anchor
        float angle = (static_cast<float>(i) / static_cast<float>(num_of_anchors_)) * 2.0f * M_PI;
        // Calculate position based on angle
        Vec3 anchor_position = Vec3(
            center_point.x + cos(angle) * radius, // X position
            center_point.y, // Y position (constant, as we're on the x-plane)
            center_point.z + sin(angle) * radius // Z position
        );

        jellyfish_anchors_bodies_[i]->SetPosition(anchor_position);
        jellyfish_anchors_bodies_[i]->SetScale(Vec3(0.5f, 0.5f, 0.5f));
        jellyfish_anchors_bodies_[i]->SetRadius(0.5f);
    }
    return true;
}

bool Scene4g::create_jellyfish_tentacles()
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
            tentacle_sphere_bodies_[i * num_of_anchors_ + j]->SetScale(Vec3(0.4f, 0.4f, 0.4f));
            tentacle_sphere_bodies_[i * num_of_anchors_ + j]->SetRadius(0.1f);
        }
    }
    return true;
}

void Scene4g::apply_gravity_to_anchors(const float delta_time)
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
                2.0f
            );

            tentacle_sphere_bodies_[tentacle_sphere_index]->UpdatePosition(delta_time);
        }
    }
}

void Scene4g::Update(const float delta_time)
{
    time += delta_time;

    float radius = 60.0f;
    float speed = 0.2f;
    jellyfish_head_angle_ += speed * delta_time;

    
    jellyfish_head_body_->SetPosition(Vec3(
        radius * cos(jellyfish_head_angle_),
        jellyfish_head_body_->GetPosition().y + 0.05f * sin(1.0f * time / 5),
        radius * sin(jellyfish_head_angle_)
    ));
    for (int i = 0; i < num_of_anchors_; i++)
    {
        radius = 2.5f;
        float angle = (static_cast<float>(i) / static_cast<float>(num_of_anchors_)) * 2.0f * M_PI;
        // Calculate position based on angle
        Vec3 anchor_position = Vec3(
            jellyfish_head_body_->GetPosition().x + cos(angle) * radius, // X position
            jellyfish_head_body_->GetPosition().y - 2.5f, // Y position (constant, as we're on the x-plane)
            jellyfish_head_body_->GetPosition().z + sin(angle) * radius // Z position
        );
        jellyfish_anchors_bodies_[i]->SetPosition(anchor_position);

        apply_gravity_to_anchors(std::clamp(delta_time, 0.01666667f, 0.23f));
    }
    
    camera_.SetCameraTarget(Vec3(
            jellyfish_head_body_->GetPosition().x,
            5.0f,
            jellyfish_head_body_->GetPosition().z)
    );
}

void Scene4g::HandleEvents(const SDL_Event& sdlEvent)
{
    camera_.HandleEvents(sdlEvent);
    switch (sdlEvent.type)
    {
    case SDL_KEYDOWN:
        switch (sdlEvent.key.keysym.scancode)
        {
    case SDL_SCANCODE_UP:
        tessellation_level_ += 1.0f;
            break;
    case SDL_SCANCODE_DOWN:
        tessellation_level_ -= 1.0f;
            break;
    case SDL_SCANCODE_Q:
        camera_.SetPosition(Vec3(
            camera_.GetPosition().x,
            camera_.GetPosition().y,
            camera_.GetPosition().z + 1.0f
        ));
            break;
    case SDL_SCANCODE_E:
        camera_.SetPosition(Vec3(
            camera_.GetPosition().x,
            camera_.GetPosition().y,
            camera_.GetPosition().z - 1.0f
        ));
            break;
        }
    }
}


void Scene4g::Render() const
{
    glEnable(GL_DEPTH_TEST);
    /// Set the background color then clear the screen
    glClearColor(0.0f, 0.0f, 0.2f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    camera_.RenderSkyBox();

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    /** Squid Game **/
    glUseProgram(jellyfish_head_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_CUBE_MAP, camera_.GetSkybox().GetTextureID());
    glUniformMatrix4fv(jellyfish_head_shader_->GetUniformID("projection_matrix"), 1, GL_FALSE,
                       camera_.GetProjectionMatrix());
    glUniformMatrix4fv(jellyfish_head_shader_->GetUniformID("view_matrix"), 1, GL_FALSE, camera_.GetViewMatrix());
    glUniformMatrix4fv(jellyfish_head_shader_->GetUniformID("model_matrix"), 1, GL_FALSE,
                       jellyfish_head_body_->GetModelMatrix());
    glUniform4fv(static_cast<GLint>(jellyfish_head_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.5f, 0.5f, 1.0f, 0.0f));
    glUniform1f(jellyfish_head_shader_->GetUniformID("time"), time);
    Vec3 forwardDirection = Vec3(0.0, 0.0, -1.0);
    Vec3 rotatedDirection = QMath::rotate(forwardDirection, camera_.GetOrientation());
    Vec3 cameraEffectivePosition =
        Vec3(
            rotatedDirection.x,
            rotatedDirection.y,
            -rotatedDirection.z
        )
        * 25.0 + jellyfish_head_body_->GetPosition();
    glUniform3fv(
        static_cast<GLint>(jellyfish_head_shader_->GetUniformID("camera_position")),
        1,
        cameraEffectivePosition
    );
    jellyfish_head_mesh_->Render(GL_TRIANGLES);


    glUseProgram(jellyfish_head_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_CUBE_MAP, camera_.GetSkybox().GetTextureID());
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
                 Vec4(0.5f, 0.5f, 1.0f, 0.0f));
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

    glUseProgram(jellyfish_head_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_CUBE_MAP, camera_.GetSkybox().GetTextureID());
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
                 Vec4(0.5f, 0.5f, 1.0f, 0.0f));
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

    

    /** Tesselation Shader **/
    glUseProgram(tessellation_shader_->GetProgram());
    glUniformMatrix4fv(
        static_cast<GLint>(tessellation_shader_->GetUniformID("projection_matrix")),
        1,
        GL_FALSE,
        camera_.GetProjectionMatrix()
    );
    glUniformMatrix4fv(
        static_cast<GLint>(tessellation_shader_->GetUniformID("view_matrix")),
        1,
        GL_FALSE,
        camera_.GetViewMatrix()
    );
    glUniformMatrix4fv(
        static_cast<GLint>(tessellation_shader_->GetUniformID("model_matrix")),
        1,
        GL_FALSE,
        terrain_body_->GetModelMatrix()
    );
    glUniform3fv(
        static_cast<GLint>(tessellation_shader_->GetUniformID("light_origin")),
        1,
        jellyfish_head_body_->GetPosition()
    );
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, terrain_height_map_->getTextureID());

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, terrain_normal_map_->getTextureID());

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, terrain_diffuse_map_->getTextureID());

    glUniform1f(tessellation_shader_->GetUniformID("tessLevelOuter"), 10.0f);
    glUniform1f(tessellation_shader_->GetUniformID("tessLevelInner"), 10.0f);
    glUniform1f(tessellation_shader_->GetUniformID("tessLevelInput"), tessellation_level_);
    terrain_mesh_->Render(GL_PATCHES);
    
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}


void Scene4g::OnDestroy()
{
}
