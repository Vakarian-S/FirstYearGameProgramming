#include "Scene2p.h"

#include <QMath.h>
#include <SDL_events.h>

#include "../Debug.h"
#include "../Light.h"
#include "../Mesh.h"
#include "../Texture.h"
#include "../physics/Collision.h"
#include "../physics/Forces.h"

using namespace collision;
using namespace forces;

Scene2p::Scene2p():
    camera_(nullptr),
    four_light_shader_(nullptr),
    normal_shader_(nullptr),
    player_ball_body_(nullptr),
    player_ball_mesh_(nullptr),
    player_ball_texture_(nullptr),
    main_plane_(nullptr),
    main_plane_mesh_(nullptr),
    main_plane_texture_(nullptr),
    draw_in_wire_mode_(false)
{
    Debug::Info("Created Scene2p: ", __FILE__, __LINE__);
}

Scene2p::~Scene2p()
{
    Debug::Info("Deleted Scene2p: ", __FILE__, __LINE__);
}

void Scene2p::OnDestroy()
{
    // TODO create destroyers
}

void Scene2p::CreatePlayerBall()
{
    player_ball_body_ = new Body();
    player_ball_body_->OnCreate();
    player_ball_body_->SetPosition(Vec3(0.0f, 0.0f, 0.0f));
    player_ball_body_->SetScale(Vec3(2.5f, 2.5f, 2.5f));
    player_ball_body_->SetRadius(2.5f);
    player_ball_mesh_ = new Mesh("meshes/Sphere.obj");
    player_ball_mesh_->OnCreate();
    player_ball_texture_ = new Texture();
    player_ball_texture_->LoadImage("textures/blank.jpg");
}

void Scene2p::CreateGameBall()
{
    game_ball_body_ = new Body();
    game_ball_body_->OnCreate();
    game_ball_body_->SetPosition(Vec3(0.0f, 0.0f, -20.0f));
    game_ball_body_->SetScale(Vec3(2.5f, 2.5f, 2.5f));
    game_ball_body_->SetRadius(2.5f);
}

void Scene2p::CreateGameBalls()
{
    Vec3 ball_positions[15] = {
        Vec3(0.0f, 0.0f, -20.0f),

        Vec3(2.5f, 0.0f, -25.0f),
        Vec3(-2.5f, 0.0f, -25.0f),

        Vec3(0.0f, 0.0f, -30.0f),
        Vec3(-5.0f, 0.0f, -30.0f),
        Vec3(5.0f, 0.0f, -30.0f),

        Vec3(2.5f, 0.0f, -35.0f),
        Vec3(-2.5f, 0.0f, -35.0f),
        Vec3(7.5f, 0.0f, -35.0f),
        Vec3(-7.5f, 0.0f, -35.0f),

        Vec3(0.0f, 0.0f, -40.0f),
        Vec3(5.0f, 0.0f, -40.0f),
        Vec3(10.0f, 0.0f, -40.0f),
        Vec3(-5.0f, 0.0f, -40.0f),
        Vec3(-10.0f, 0.0f, -40.0f),
    };
    game_ball_mesh_ = new Mesh("meshes/Sphere.obj");
    game_ball_mesh_->OnCreate();
    game_ball_texture_ = new Texture();
    game_ball_texture_->LoadImage("textures/15ball.jpg");

    game_ball_bodies_ = std::vector<Body*>();
    for (const auto& ball_position : ball_positions)
    {
        auto ball = new Body();
        ball->OnCreate();
        ball->SetPosition(ball_position);
        ball->SetScale(Vec3(2.5f, 2.5f, 2.5f));
        ball->SetRadius(2.5f);
        game_ball_bodies_.emplace_back(ball);
    }
}

void Scene2p::CreateMainPlane()
{
    main_plane_ = new Body();
    main_plane_->OnCreate();
    main_plane_->SetPosition(Vec3(0.0f, -2.5f, 0.0f));
    main_plane_->SetScale(Vec3(10.0f, 20.0f, 10.0f));
    const Quaternion rotation_quaternion = QMath::angleAxisRotation(90.0f, Vec3(-1.0f, 0.0f, 0.0f));
    main_plane_->SetOrientation(main_plane_->GetOrientation() * rotation_quaternion);
    main_plane_mesh_ = new Mesh("meshes/Plane.obj");
    main_plane_mesh_->OnCreate();
    main_plane_texture_ = new Texture();
    main_plane_texture_->LoadImage("textures/PoolTable.jpg");
}

void Scene2p::CreateHoles()
{
    Vec3 hole_positions[6] = {
        Vec3(50.0f, -4.0f, 100.0f),
        Vec3(-50.5, -4.0f, 100.0f),
        Vec3(-50.0f, -4.0f, -100.0f),
        Vec3(50.0f, -4.0f, -100.0f),
        Vec3(-50.0f, -4.0f, 0.0f),
        Vec3(50.0f, -4.0f, 0.0f),
    };
    hole_mesh_ = new Mesh("meshes/SquareHole.obj");
    hole_mesh_->OnCreate();
    hole_texture_ = new Texture();
    hole_texture_->LoadImage("textures/blank.jpg");

    hole_bodies_ = std::vector<Body*>();
    for (const auto& hole_position : hole_positions)
    {
        auto hole = new Body();
        hole->OnCreate();
        hole->SetPosition(hole_position);
        hole->SetScale(Vec3(10.0f, 10.0f, 10.0f));
        hole->SetRadius(2.5f);
        hole_bodies_.emplace_back(hole);
    }
}

bool Scene2p::OnCreate()
{
    Debug::Info("Loading assets Scene2p: ", __FILE__, __LINE__);

    four_light_shader_ = new Shader("shaders/4LightVert.glsl", "shaders/4LightFrag.glsl");
    if (four_light_shader_->OnCreate() == false)
    {
        std::cout << "Shader failed ... we have a problem\n";
    }

    normal_shader_ = new Shader("shaders/normalVert.glsl", "shaders/normalFrag.glsl", nullptr, nullptr,
                                "shaders/normalGeom.glsl");
    if (normal_shader_->OnCreate() == false)
    {
        std::cout << "Shader failed ... we have a problem\n";
    }

    CreatePlayerBall();
    CreateMainPlane();
    CreateHoles();
    CreateGameBalls();

    const std::vector<std::string> skybox_textures = {
        "textures/px.png",
        "textures/py.png",
        "textures/pz.png",
        "textures/nx.png",
        "textures/ny.png",
        "textures/nz.png",
    };

    camera_ = new Camera();
    camera_->OnCreate(skybox_textures);
    camera_->SetView(camera_->GetOrientation(), Vec3(0.0f, -3.0f, -25.0f));

    global_trackball_ = new Trackball();
    global_trackball_->SetTrackballOnX(false);
    global_trackball_->SetTrackballOnZ(false);

    return true;
}

void Scene2p::Update(const float deltaTime)
{
    if (top_down_camera_)
    {
        camera_->SetCameraTarget(Vec3(0.0f, 0.0f, 0.0f));
        camera_->SetView(
            Quaternion(0.707f, Vec3(0.707f, 0.0f, 0.0f)) * Quaternion(0.707f, Vec3(0.0f, -0.707f, 0.0f)),
            Vec3(0.0f, 0.0f, -150.0f)
        );
    }
    else
    {
        camera_->SetCameraTarget(player_ball_body_->GetPosition());
        camera_->SetView(
            global_trackball_->getQuat(),
            Vec3(0.0f, -3.0f, -25.0f)
        );
    }

    player_ball_body_->ApplyForce(Forces::GetFrictionForce(player_ball_body_));
    player_ball_body_->Update(deltaTime);

    for (const auto ball : game_ball_bodies_)
    {
        ball->ApplyForce(Forces::GetFrictionForce(ball));
        ball->Update(deltaTime);
        ball->LinearVelocityToAngularVelocity();
        ball->UpdateOrientation(deltaTime);
        CollideSphereWithWalls(ball);
    }

    UpdateBallCollisions();
    player_ball_body_->LinearVelocityToAngularVelocity();

    player_ball_body_->UpdateOrientation(deltaTime);

    CollideSphereWithWalls(player_ball_body_);

    stationary_check_time_counter += deltaTime;
    if (AreBallsStationary())
    {
        top_down_camera_ = false;
    }
    ScoreBall();
}

void Scene2p::RenderPlayerBall() const
{
    glUseProgram(four_light_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, player_ball_texture_->getTextureID());


    auto west_light = Light(
        Vec3(-20.0f, -60.0f, 5.0f),
        Vec4(0.0f, 0.2f, 0.0f, 0.0f),
        Vec4(0.0f, 0.0f, 0.0f, 0.0f),
        10.0f
    );

    auto east_light = Light(
        Vec3(50.0f, 50.0f, 0.0f),
        Vec4(0.1f, 0.1f, 0.1f, 0.0f),
        Vec4(1.0f, 1.0f, 1.0f, 0.0f),
        90.0f
    );

    auto bottom_light = Light(
        Vec3(0.0f, 0.0f, 15.0f),
        Vec4(0.5f, 0.5f, 0.5f, 0.0f),
        Vec4(0.0f, 0.f, 0.0f, 0.0f),
        1.0f
    );

    auto top_light = Light(
        Vec3(0.0f, 0.0f, -65.0f),
        Vec4(0.5f, 0.5f, 0.5f, 0.0f),
        Vec4(0.0f, 0.f, 0.0f, 0.0f),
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

    glUniform3fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_positions[0]")), 4, *light_positions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_diffusions[0]")), 4, *light_diffusions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_speculars[0]")), 4, *light_speculars);
    glUniform1fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_specular_intensities[0]")), 4,
                 light_specular_intensities);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.2f, 0.2f, 0.2f, 0.0f));
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("projectionMatrix")), 1, GL_FALSE,
                       camera_->GetProjectionMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("viewMatrix")), 1, GL_FALSE,
                       camera_->GetViewMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("modelMatrix")), 1, GL_FALSE,
                       player_ball_body_->GetModelMatrix());
    player_ball_mesh_->Render(GL_TRIANGLES);

    // DrawNormals(*player_ball_body_, *player_ball_mesh_, Vec4(1.0f, 1.0f, 0.0f, 0.5f));
}

void Scene2p::RenderGameBall(const Body* ball_body) const
{
    glUseProgram(four_light_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, game_ball_texture_->getTextureID());


    auto west_light = Light(
        Vec3(-20.0f, -60.0f, 5.0f),
        Vec4(0.0f, 0.2f, 0.0f, 0.0f),
        Vec4(0.0f, 0.0f, 0.0f, 0.0f),
        10.0f
    );

    auto east_light = Light(
        Vec3(50.0f, 50.0f, 0.0f),
        Vec4(0.1f, 0.1f, 0.1f, 0.0f),
        Vec4(1.0f, 1.0f, 1.0f, 0.0f),
        90.0f
    );

    auto bottom_light = Light(
        Vec3(0.0f, 0.0f, 15.0f),
        Vec4(0.5f, 0.2f, 0.2f, 0.0f),
        Vec4(0.0f, 0.f, 0.0f, 0.0f),
        1.0f
    );

    auto top_light = Light(
        Vec3(0.0f, 0.0f, -65.0f),
        Vec4(0.5f, 0.2f, 0.2f, 0.0f),
        Vec4(0.0f, 0.f, 0.0f, 0.0f),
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

    glUniform3fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_positions[0]")), 4, *light_positions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_diffusions[0]")), 4, *light_diffusions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_speculars[0]")), 4, *light_speculars);
    glUniform1fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_specular_intensities[0]")), 4,
                 light_specular_intensities);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.3f, 0.3f, 0.3f, 0.0f));
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("projectionMatrix")), 1, GL_FALSE,
                       camera_->GetProjectionMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("viewMatrix")), 1, GL_FALSE,
                       camera_->GetViewMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("modelMatrix")), 1, GL_FALSE,
                       ball_body->GetModelMatrix());
    game_ball_mesh_->Render(GL_TRIANGLES);

    // DrawNormals(*ball_body, *game_ball_mesh_, Vec4(1.0f, 1.0f, 0.0f, 0.5f));
}

void Scene2p::RenderHole(const Body* hole_body) const
{
    glUseProgram(four_light_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, hole_texture_->getTextureID());


    auto west_light = Light(
        Vec3(-20.0f, -60.0f, 5.0f),
        Vec4(0.0f, 0.2f, 0.0f, 0.0f),
        Vec4(0.0f, 0.0f, 0.0f, 0.0f),
        10.0f
    );

    auto east_light = Light(
        Vec3(50.0f, 50.0f, 0.0f),
        Vec4(0.1f, 0.1f, 0.1f, 0.0f),
        Vec4(1.0f, 1.0f, 1.0f, 0.0f),
        90.0f
    );

    auto bottom_light = Light(
        Vec3(0.0f, 0.0f, 15.0f),
        Vec4(0.5f, 0.2f, 0.2f, 0.0f),
        Vec4(0.0f, 0.f, 0.0f, 0.0f),
        1.0f
    );

    auto top_light = Light(
        Vec3(0.0f, 0.0f, -65.0f),
        Vec4(0.5f, 0.2f, 0.2f, 0.0f),
        Vec4(0.0f, 0.f, 0.0f, 0.0f),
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
                       hole_body->GetModelMatrix());
    hole_mesh_->Render(GL_TRIANGLES);
}

void Scene2p::RenderMainPLane() const
{
    glUseProgram(four_light_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, main_plane_texture_->getTextureID());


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
        30.0f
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

    glUniform3fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_positions[0]")), 4, *light_positions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_diffusions[0]")), 4, *light_diffusions);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_speculars[0]")), 4, *light_speculars);
    glUniform1fv(static_cast<GLint>(four_light_shader_->GetUniformID("light_specular_intensities[0]")), 4,
                 light_specular_intensities);
    glUniform4fv(static_cast<GLint>(four_light_shader_->GetUniformID("ambient_constant")), 1,
                 Vec4(0.0f, 0.3f, 0.1f, 0.0f));
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("projectionMatrix")), 1, GL_FALSE,
                       camera_->GetProjectionMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("viewMatrix")), 1, GL_FALSE,
                       camera_->GetViewMatrix());
    glUniformMatrix4fv(static_cast<GLint>(four_light_shader_->GetUniformID("modelMatrix")), 1, GL_FALSE,
                       main_plane_->GetModelMatrix());
    main_plane_mesh_->Render(GL_TRIANGLES);

    // DrawNormals(*main_plane_, *main_plane_mesh_, Vec4(1.0f, 0.0f, 0.0f, 0.5f));
}

void Scene2p::DrawNormals(const Body& body, const Mesh& mesh, Vec4 color) const
{
    glUseProgram(normal_shader_->GetProgram());
    glUniformMatrix4fv(
        static_cast<GLint>(normal_shader_->GetUniformID("projectionMatrix")),
        1,
        GL_FALSE,
        camera_->GetProjectionMatrix());

    glUniformMatrix4fv(
        static_cast<GLint>(normal_shader_->GetUniformID("viewMatrix")),
        1,
        GL_FALSE,
        camera_->GetViewMatrix()
    );
    glUniform4fv(
        static_cast<GLint>(normal_shader_->GetUniformID("color")),
        1,
        color
    );

    glUniformMatrix4fv(
        static_cast<GLint>(normal_shader_->GetUniformID("modelMatrix")),
        1,
        GL_FALSE,
        body.GetModelMatrix()
    );

    mesh.Render(GL_TRIANGLES);
    glUseProgram(0);
}

void Scene2p::Render() const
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
    RenderPlayerBall();
    for (const Body* ball : game_ball_bodies_)
    {
        RenderGameBall(ball);
    }
    for (const Body* hole : hole_bodies_)
    {
        RenderHole(hole);
    }
    RenderMainPLane();
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

void Scene2p::HandleEvents(const SDL_Event& sdlEvent)
{
    global_trackball_->HandleEvents(sdlEvent);

    switch (sdlEvent.type)
    {
    case SDL_KEYDOWN:
        switch (sdlEvent.key.keysym.scancode)
        {
        case SDL_SCANCODE_W:
            draw_in_wire_mode_ = !draw_in_wire_mode_;
            break;
        case SDL_SCANCODE_SPACE:
            {
                if (top_down_camera_) break;
                Vec3 impulse = Vec3(0.0f, 0.0f, -1.0f);
                Vec3 impulse_direction_world = QMath::rotate(impulse, QMath::inverse(global_trackball_->getQuat()));
                player_ball_body_->SetVelocity(impulse_direction_world * 105.0f);
                top_down_camera_ = true;
                break;
            }
        default: break;
        }
        break;

    case SDL_MOUSEMOTION:
        {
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

void Scene2p::UpdateBallCollisions()
{
    std::vector<Body*> all_balls;
    all_balls.reserve(game_ball_bodies_.size() + 1);
    std::copy(game_ball_bodies_.begin(), game_ball_bodies_.end(), std::back_inserter(all_balls));
    all_balls.push_back(player_ball_body_);

    for (size_t i = 0; i < all_balls.size() - 1; ++i)
    {
        for (size_t j = i + 1; j < all_balls.size(); ++j)
        {
            if (Collision::SphereSphereCollisionDetected(all_balls[i], all_balls[j]))
            {
                Collision::SphereSphereCollisionResponse(all_balls[i], all_balls[j]);
            }
        }
    }
}

void Scene2p::CollideSphereWithWalls(Body* sphere) const
{
    if (Collision::SphereWallCollisionDetected(sphere, Vec3(0.0f, 0.0f, -100.0f), Vec3(0.0f, 0.0f, 1.0f)))
        sphere->SetVelocity(
            Collision::SphereWallCollisionResponse(sphere, Vec3(0.0f, 0.0f, 1.0f), Vec3(0.0f, 0.0f, -100.0f)));
    if (Collision::SphereWallCollisionDetected(sphere, Vec3(0.0f, 0.0f, 100.0f), Vec3(0.0f, 0.0f, -1.0f)))
        sphere->SetVelocity(
            Collision::SphereWallCollisionResponse(sphere, Vec3(0.0f, 0.0f, -1.0f), Vec3(0.0f, 0.0f, 100.0f)));
    if (Collision::SphereWallCollisionDetected(sphere, Vec3(50.0f, 0.0f, 0.0f), Vec3(-1.0f, 0.0f, 0.0f)))
        sphere->SetVelocity(
            Collision::SphereWallCollisionResponse(sphere, Vec3(-1.0f, 0.0f, 0.0f), Vec3(50.0f, 0.0f, 0.0f)));
    if (Collision::SphereWallCollisionDetected(sphere, Vec3(-50.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f)))
        sphere->SetVelocity(
            Collision::SphereWallCollisionResponse(sphere, Vec3(1.0f, 0.0f, 0.0f), Vec3(-50.0f, 0.0f, 0.0f)));
}

bool Scene2p::AreBallsStationary()
{
    if (stationary_check_time_counter < 4.0f)
    {
        return false;
    }
    stationary_check_time_counter = 0.0f;
    std::cout << "Checking for Movement...\n";
    if (VMath::mag(player_ball_body_->GetVelocity()) > 0.1f)
    {
        std::cout << "Mag for palyer " << VMath::mag(player_ball_body_->GetVelocity());
        return false;
    }


    for (const Body* ball : game_ball_bodies_)
    {
        if (VMath::mag(ball->GetVelocity()) > 0.1f) return false;
    }

    return true;
}

void Scene2p::ScoreBall()
{
    Vec3 hole_positions[6] = {
        Vec3(50.0f, 0.0f, 100.0f),
        Vec3(-50.5, 0.0f, 100.0f),
        Vec3(-50.0f, 0.0f, -100.0f),
        Vec3(50.0f, 0.0f, -100.0f),
        Vec3(-50.0f, 0.0f, 0.0f),
        Vec3(50.0f, 0.0f, 0.0f),
    };

    for (
        auto current_ball_iterator = game_ball_bodies_.begin();
        current_ball_iterator != game_ball_bodies_.end();
    )
    {
        bool scored = false;
        for (const Vec3& hole_position : hole_positions)
        {
            if (VMath::distance((*current_ball_iterator)->GetPosition(), hole_position) < 6.0f)
            {
                delete *current_ball_iterator;
                current_ball_iterator = game_ball_bodies_.erase(current_ball_iterator);
                scored = true;
                if (game_ball_bodies_.empty())
                {
                    game_ball_bodies_.shrink_to_fit();
                    break;
                }
                break;
            }
        }
        if (!scored)
        {
            ++current_ball_iterator;
        }
    }
}
