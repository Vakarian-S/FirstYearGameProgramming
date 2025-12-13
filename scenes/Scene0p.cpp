#include <glew.h>
#include <iostream>
#include <SDL.h>
#include "Scene0p.h"
#include <MMath.h>
#include <QMath.h>

#include "../Debug.h"
#include "../Mesh.h"
#include "../Shader.h"
#include "../Body.h"

Scene0p::Scene0p() : sphere_{nullptr}, shader_{nullptr}, mesh_{nullptr},
                     drawInWireMode{true}
{
    Debug::Info("Created Scene0: ", __FILE__, __LINE__);
}

Scene0p::~Scene0p()
{
    Debug::Info("Deleted Scene0: ", __FILE__, __LINE__);
}

bool Scene0p::OnCreate()
{
    Debug::Info("Loading assets Scene0: ", __FILE__, __LINE__);
    sphere_ = new Body();
    sphere_->OnCreate();
    sphere_->SetRadius(1.0f);
    sphere_->SetMass(5.0f);
    sphere_->SetPosition(Vec3(0.0f, 1.0f, 0.0f));


    mesh_ = new Mesh("meshes/Sphere.obj");
    mesh_->OnCreate();

    cube_mesh_ = new Mesh("meshes/Cube.obj");
    cube_mesh_->OnCreate();

    texture_ = new Texture();
    texture_->LoadImage("textures/evilEye.jpg");

    floor_texture_ = new Texture();
    floor_texture_->LoadImage("textures/board.png");

    shader_ = new Shader("shaders/texturePhongVert.glsl", "shaders/texturePhongFrag.glsl");
    if (shader_->OnCreate() == false)
    {
        std::cout << "Shader failed ... we have a problem\n";
    }

    // Loading Plane


    plane_ = new Body();
    plane_->OnCreate();

    Vec3 positions[7] = {
        Vec3(-10.0f, 0.0f, 10.0f),
        Vec3(-10.0f, 0.0f, 0.0f),
        Vec3(0.0f, 0.0f, 0.0f),
        Vec3(10.0f, 0.0f, 0.0f),
        Vec3(10.0f, 0.0f, 10.0f),
        Vec3(20.0f, 0.0f, 10.0f),
        Vec3(30.0f, 0.0f, 10.0f),
    };
    for (int i = 0; i < 7; i++)
    {
        auto tile = new Body();
        tile->OnCreate();
        tile->SetPosition(positions[i]);
        Quaternion rotation = QMath::angleAxisRotation(-90.0f, Vec3(1.0f, 0.0f, 0.0f)); // q 
        tile->SetOrientation(rotation * tile->GetOrientation());
        floor_tiles_.emplace_back(tile);
        auto shape = new MyPlane();
        shape->normal = Vec3(0.0f, 0.0f, 1.0f);
        shape->normal = QMath::rotate(shape->normal, rotation);
        std::cout << "First loor normal";
        shape->normal.print();
        floor_tiles_shapes_.emplace_back(shape);
    }

    Vec3 cube_positions[3] = {
        Vec3(20.0f, 0.0f, 0.0f),
        Vec3(30.0f, 0.0f, 0.0f),
        Vec3(0.0f, 0.0f, 10.0f),
    };
    // Cubes
    for (int i = 0; i < 3; i++) {
        auto cube = new Body();
        cube->OnCreate();
        cube->SetPosition(cube_positions[i]);
        cube->SetScale(Vec3(5.0,5.0,5.0));
        auto box = new Box(cube->GetPosition(), 10.0f, 10.0f, 10.0f);
        boxes.emplace_back(box);
        cubes.emplace_back(cube);
    }

    plane_mesh_ = new Mesh("meshes/Plane.obj");
    plane_mesh_->OnCreate();

    plane_shape_ = new MyPlane();
    plane_shape_->normal = Vec3(0, 0, 1.0f); // d = 0 by default    


    Quaternion rotation = QMath::angleAxisRotation(-90.0f, Vec3(1.0f, 0.0f, 0.0f));
    plane_->SetOrientation(rotation * plane_->GetOrientation());
    plane_shape_->normal = QMath::rotate(plane_shape_->normal, rotation);

    camera_ = new Camera();
    camera_->OnCreate();

    return true;
}

void Scene0p::OnDestroy()
{
    Debug::Info("Deleting assets Scene0: ", __FILE__, __LINE__);
    sphere_->OnDestroy();
    delete sphere_;

    mesh_->OnDestroy();
    delete mesh_;

    shader_->OnDestroy();
    delete shader_;
}

void Scene0p::HandleEvents(const SDL_Event& sdlEvent)
{

    switch (sdlEvent.type)
    {
    case SDL_KEYDOWN:
        switch (sdlEvent.key.keysym.scancode)
        {
        case SDL_SCANCODE_P:
            drawInWireMode = !drawInWireMode;
            break;

        case SDL_SCANCODE_W:
            {
                const auto center_point = Vec3(0.0f, 0.0f, 0.0f);
                const Quaternion rotation = QMath::angleAxisRotation(-10.0f, Vec3(1.0f, 0.0f, 0.0f));
                for (size_t i = 0; i < floor_tiles_.size(); i++)
                {
                    // Translate to pivot point (center)
                    Vec3 translated_position = floor_tiles_[i]->GetPosition() - center_point;
                    translated_position = QMath::rotate(translated_position, rotation);
                    floor_tiles_[i]->SetPosition(translated_position + center_point);
                    floor_tiles_[i]->SetOrientation(rotation * floor_tiles_[i]->GetOrientation());
                    floor_tiles_shapes_[i]->normal = QMath::rotate(floor_tiles_shapes_[i]->normal, rotation);
                }
                for (size_t i = 0; i < cubes.size(); i++)
                {
                    // Translate to pivot point (center)
                    Vec3 translated_position = cubes[i]->GetPosition() - center_point;
                    translated_position = QMath::rotate(translated_position, rotation);
                    cubes[i]->SetPosition(translated_position + center_point);
                    cubes[i]->SetOrientation(rotation * cubes[i]->GetOrientation());
                }
            }

            break;
        case SDL_SCANCODE_A:
            {
                const auto center_point = Vec3(0.0f, 0.0f, 0.0f);
                const Quaternion rotation = QMath::angleAxisRotation(10.0f, Vec3(0.0f, 0.0f, 1.0f));
                for (size_t i = 0; i < floor_tiles_.size(); i++)
                {
                    // Translate to pivot point (center)
                    Vec3 translated_position = floor_tiles_[i]->GetPosition() - center_point;
                    translated_position = QMath::rotate(translated_position, rotation);
                    floor_tiles_[i]->SetPosition(translated_position + center_point);
                    floor_tiles_[i]->SetOrientation(rotation * floor_tiles_[i]->GetOrientation());
                    floor_tiles_shapes_[i]->normal = QMath::rotate(floor_tiles_shapes_[i]->normal, rotation);
                }
                for (size_t i = 0; i < cubes.size(); i++)
                {
                    // Translate to pivot point (center)
                    Vec3 translated_position = cubes[i]->GetPosition() - center_point;
                    translated_position = QMath::rotate(translated_position, rotation);
                    cubes[i]->SetPosition(translated_position + center_point);
                    cubes[i]->SetOrientation(rotation * cubes[i]->GetOrientation());
                }
            }
            break;
        case SDL_SCANCODE_D:
            {
                const auto center_point = Vec3(0.0f, 0.0f, 0.0f);
                const Quaternion rotation = QMath::angleAxisRotation(-10.0f, Vec3(0.0f, 0.0f, 1.0f));
                for (size_t i  = 0; i < floor_tiles_.size(); i++)
                {
                    // Translate to pivot point (center)
                    Vec3 translated_position = floor_tiles_[i]->GetPosition() - center_point;
                    translated_position = QMath::rotate(translated_position, rotation);
                    floor_tiles_[i]->SetPosition(translated_position + center_point);
                    floor_tiles_[i]->SetOrientation(rotation * floor_tiles_[i]->GetOrientation());
                    floor_tiles_shapes_[i]->normal = QMath::rotate(floor_tiles_shapes_[i]->normal, rotation);
                }
                for (size_t i = 0; i < cubes.size(); i++)
                {
                    // Translate to pivot point (center)
                    Vec3 translated_position = cubes[i]->GetPosition() - center_point;
                    translated_position = QMath::rotate(translated_position, rotation);
                    cubes[i]->SetPosition(translated_position + center_point);
                    cubes[i]->SetOrientation(rotation * cubes[i]->GetOrientation());
                }
            }

            break;
        case SDL_SCANCODE_S:
            {
                const auto center_point = Vec3(0.0f, 0.0f, 0.0f);
                const Quaternion rotation = QMath::angleAxisRotation(10.0f, Vec3(1.0f, 0.0f, 0.0f));
                for (size_t i = 0; i < floor_tiles_.size(); i++)
                {
                    // ddTranslate to pivot point (center)
                    Vec3 translated_position = floor_tiles_[i]->GetPosition() - center_point;
                    translated_position = QMath::rotate(translated_position, rotation);
                    floor_tiles_[i]->SetPosition(translated_position + center_point);
                    floor_tiles_[i]->SetOrientation(rotation * floor_tiles_[i]->GetOrientation());
                    floor_tiles_shapes_[i]->normal = QMath::rotate(floor_tiles_shapes_[i]->normal, rotation);
                }
                for (size_t i = 0; i < cubes.size(); i++)
                {
                    // Translate to pivot point (center)
                    Vec3 translated_position = cubes[i]->GetPosition() - center_point;
                    translated_position = QMath::rotate(translated_position, rotation);
                    cubes[i]->SetPosition(translated_position + center_point);
                    cubes[i]->SetOrientation(rotation * cubes[i]->GetOrientation());
                }
            }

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



CollisionResult Scene0p::CheckSphereBoxCollision(Body& sphere, Box& box)
{
    Quaternion conjugate = QMath::conjugate(floor_tiles_[0]->GetOrientation());
    Vec3 new_position = conjugate * sphere.GetPosition();

    

    Vec3 new_box_position = conjugate * box.position;
    // Find the point on the box closest to the sphere's center
    float closestX = std::max(new_box_position.x - box.width/2, std::min(new_position.x, new_box_position.x + box.width/2));
    float closestY = std::max(new_box_position.y - box.height/2, std::min(new_position.y, new_box_position.y + box.height/2));
    float closestZ = std::max(new_box_position.z - box.depth/2, std::min(new_position.z, new_box_position.z + box.depth/2));

    // Calculate the distance between the spherae's center and this closest point
    float distanceX = new_position.x - closestX;
    float distanceY = new_position.y - closestY;
    float distanceZ = new_position.z - closestZ;

    // If the distance is less than the sphere's radius, there's a collision
    float distanceSquared = distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ;

    Vec3 distance = Vec3(closestX, closestY, closestZ) - sphere.GetPosition();
    float penetrationDepth = 1.0f - VMath::mag(distance);
    return {
        distanceSquared < (1.0 * 1.0),
        penetrationDepth,
        VMath::normalize(distance)
        };
}

void Scene0p::Update(const float deltaTime)
{
    if (deltaTime < VERY_SMALL) return;
    // I need to get torque magnitude
    const float gravitational_acceleration = 10.0f;
    Vec3 up = Vec3(0.0f, 1.0f, 0.0f);

    // getCurrentSphere

    for (size_t i = 0; i < floor_tiles_.size(); i++)
    {
        float distance = VMath::distance(sphere_->GetPosition(), floor_tiles_[i]->GetPosition());
        if (distance < 10.0f)
        {
            float cos_angle = VMath::dot(up, floor_tiles_shapes_[i]->normal);
            if (cos_angle >= 1.0f) cos_angle = 1.0f;
            float angle = acosf(cos_angle);
            float torque_magnitude = sphere_->GetMass() * gravitational_acceleration * sphere_->GetRadius() *
                sinf(angle);

            Vec3 torque_direction = VMath::cross(up, floor_tiles_shapes_[i]->normal);
            Vec3 final_torque = torque_magnitude * torque_direction;

            sphere_->ApplyTorque(final_torque);
            sphere_->UpdateAngularVelocity(deltaTime);
            sphere_->UpdateOrientation(deltaTime);
            sphere_->UpdateVelocity(floor_tiles_shapes_[i]->normal);
            sphere_->UpdatePosition(deltaTime);

            float distance_plane_sphere = VMath::dot(floor_tiles_shapes_[i]->normal, sphere_->GetPosition());
            if (distance_plane_sphere < sphere_->GetRadius())
            {
                sphere_->SetPosition(
                    sphere_->GetPosition() + floor_tiles_shapes_[i]->normal * (sphere_->GetRadius() -
                        distance_plane_sphere));
            }
            else if (distance_plane_sphere > sphere_->GetRadius())
            {
                sphere_->SetPosition(
                    sphere_->GetPosition() - floor_tiles_shapes_[i]->normal * (distance_plane_sphere - sphere_->
                        GetRadius()));
            }
            
            for (const auto& box : boxes) {
                CollisionResult result = CheckSphereBoxCollision(*sphere_, *box);
                if (result.collided) {
                    Vec3 displacement = result.collisionNormal * result.penetrationDepth;
                    sphere_->GetPosition() += displacement;
                    // Optionally, you can add a small offset to ensure it's not exactly touching the surface
                    float offset = 0.1f; // Adjust based on your units
                    sphere_->SetPosition( sphere_->GetPosition() + result.collisionNormal * offset);
                }
            }

            camera_->SetView(camera_->GetOrientation(), Vec3(-sphere_->GetPosition().x, -10.0f, -100.0f));

            return;
        }
    }
    float torque_magnitude = sphere_->GetMass() * gravitational_acceleration * sphere_->GetRadius();
    Vec3 torque_direction = Vec3(0.0f, -1.0f, 0.0f);
    Vec3 final_torque = torque_magnitude * torque_direction;

    sphere_->SetAcceleration(Vec3(0.0f, -5.0f, 0.0f));
    sphere_->UpdateVelocity(deltaTime);
    sphere_->UpdatePosition(deltaTime);

    // float distance = abs(Q - P) * cosf(angle);
}

void Scene0p::Render() const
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

    // Sphere
    glUseProgram(shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, texture_->getTextureID());
    glUniformMatrix4fv(shader_->GetUniformID("projectionMatrix"), 1, GL_FALSE, camera_->GetProjectionMatrix());
    glUniformMatrix4fv(shader_->GetUniformID("viewMatrix"), 1, GL_FALSE, camera_->GetViewMatrix());
    glUniformMatrix4fv(shader_->GetUniformID("modelMatrix"), 1, GL_FALSE, sphere_->GetModelMatrix());
    Vec3 arrayVectors[3] = {Vec3(40.0f, -10.0f, 0.0f), Vec3(-40.0f, -10.0f, 0.0f), Vec3(0.0f, 20.0f, -5.0f)};
    glUniform3fv(shader_->GetUniformID("light_positions[0]"), 3, *arrayVectors);
    mesh_->Render(GL_TRIANGLES);

    for (size_t i = 0; i < floor_tiles_.size(); i++)
    {
        // Plane
        glUseProgram(shader_->GetProgram());
        glBindTexture(GL_TEXTURE_2D, floor_texture_->getTextureID());
        glUniformMatrix4fv(shader_->GetUniformID("projectionMatrix"), 1, GL_FALSE, camera_->GetProjectionMatrix());
        glUniformMatrix4fv(shader_->GetUniformID("viewMatrix"), 1, GL_FALSE, camera_->GetViewMatrix());
        glUniformMatrix4fv(shader_->GetUniformID("modelMatrix"), 1, GL_FALSE, floor_tiles_[i]->GetModelMatrix());
        plane_mesh_->Render(GL_TRIANGLES);
    }

    for (size_t i = 0; i < cubes.size(); i++)
    {
        // Cubes
        glUseProgram(shader_->GetProgram());
        glBindTexture(GL_TEXTURE_2D, floor_texture_->getTextureID());
        glUniformMatrix4fv(shader_->GetUniformID("projectionMatrix"), 1, GL_FALSE, camera_->GetProjectionMatrix());
        glUniformMatrix4fv(shader_->GetUniformID("viewMatrix"), 1, GL_FALSE, camera_->GetViewMatrix());
        glUniformMatrix4fv(shader_->GetUniformID("modelMatrix"), 1, GL_FALSE, cubes[i]->GetModelMatrix());
        cube_mesh_->Render(GL_TRIANGLES);
    }

    glUseProgram(0);
}
