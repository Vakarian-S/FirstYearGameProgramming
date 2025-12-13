#include "Scene3g.h"

#include <QMath.h>

#include "../Debug.h"

Scene3g::Scene3g() : camera_()
{
}

Scene3g::~Scene3g()
{
    Debug::Info("Deleted Scene3g: ", __FILE__, __LINE__);
}

bool Scene3g::OnCreate()
{
    Debug::Info("Loading assets Scene3g: ", __FILE__, __LINE__);

    // ** Camera ** 
    std::vector<std::string> skybox_textures = {
        "textures/CN_posx.jpg",
        "textures/CN_posy.jpg",
        "textures/CN_posz.jpg",
        "textures/CN_negx.jpg",
        "textures/CN_negy.jpg",
        "textures/CN_negz.jpg",
    };
    camera_.OnCreate(skybox_textures);
    camera_.SetOrientation(camera_.GetOrientation() * QMath::angleAxisRotation(180.0f, Vec3(0, 1, 0))); 
    camera_.SetPosition(Vec3(0, 0, -10.0f));
    // ** END Camera ** 


    // ** Submarine **
    submarine_body_ = new Body();
    submarine_body_->OnCreate();
    submarine_body_->SetScale(Vec3(3.0f, 3.0f, 3.0f));
    submarine_body_->SetPosition(Vec3(0.0f, 0.0f, 0.0f));

    submarine_mesh_ = new Mesh("meshes/Sphere.obj");
    submarine_mesh_->OnCreate();

    submarine_texture_ = new Texture();
    submarine_texture_->LoadImage("textures/blank.jpg");

    submarine_shader_ = new Shader("shaders/reflectionVert.glsl", "shaders/reflectionFrag.glsl");
    if (submarine_shader_->OnCreate() == false)
    {
        Debug::Error("Submarine Shader Failed", __FILE__, __LINE__);
    }
    // ** END Submarine **

    // ** Ground **
    ground_body_ = new Body();
    ground_body_->OnCreate();
    ground_body_->SetScale(Vec3(50.0f, 50.0f, 50.0f));
    ground_body_->SetPosition(Vec3(0.0f, -5.0f, 0.0f));

    ground_mesh_ = new Mesh("meshes/Ocean.obj");
    ground_mesh_->OnCreate();

    ground_texture_ = new Texture();
    ground_texture_->LoadImage("textures/blank.jpg");

    ground_shader_ = new Shader("shaders/reflectionVert.glsl", "shaders/reflectionFrag.glsl");
    if (ground_shader_->OnCreate() == false)
    {
        Debug::Error("Submarine Shader Failed", __FILE__, __LINE__);
    }
    // ** END Ground **

    return true;
}

void Scene3g::Render() const
{
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    camera_.RenderSkyBox();
    RenderGround();

    /** Submarine Render **/
    glUseProgram(submarine_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_CUBE_MAP, submarine_texture_->getTextureID());

    glUniform4fv(static_cast<GLint>(ground_shader_->GetUniformID("ambient_constant")), 1, Vec4(1.0f, 1.0f, 1.0f, 0.0f));

    glUniformMatrix4fv(
        static_cast<GLint>(submarine_shader_->GetUniformID("projection_matrix")),
        1,
        GL_FALSE,
        camera_.GetProjectionMatrix()
    );
    glUniformMatrix4fv(
        static_cast<GLint>(submarine_shader_->GetUniformID("view_matrix")),
        1,
        GL_FALSE,
        camera_.GetViewMatrix()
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
        static_cast<GLint>(submarine_shader_->GetUniformID("camera_position")),
        1,
        cameraEffectivePosition
    );
    glUniformMatrix4fv(
        static_cast<GLint>(submarine_shader_->GetUniformID("model_matrix")),
        1,
        GL_FALSE,
        submarine_body_->GetModelMatrix()
    );

    submarine_mesh_->Render(GL_TRIANGLES);
    /** END Submarine Render **/


    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

void Scene3g::RenderGround() const {
    glUseProgram(ground_shader_->GetProgram());
    glBindTexture(GL_TEXTURE_2D, ground_texture_->getTextureID());

    glUniform4fv(static_cast<GLint>(ground_shader_->GetUniformID("ambient_constant")), 1, Vec4(0.9f, 0.9f, 1.0f, 0.0f));
    glUniformMatrix4fv(
        static_cast<GLint>(ground_shader_->GetUniformID("projection_matrix")),
        1,
        GL_FALSE,
        camera_.GetProjectionMatrix()
    );
    glUniformMatrix4fv(
        static_cast<GLint>(ground_shader_->GetUniformID("view_matrix")),
        1,
        GL_FALSE,
        camera_.GetViewMatrix()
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
        static_cast<GLint>(ground_shader_->GetUniformID("camera_position")),
        1,
        cameraEffectivePosition
    );
    glUniformMatrix4fv(
        static_cast<GLint>(ground_shader_->GetUniformID("model_matrix")),
        1,
        GL_FALSE,
        ground_body_->GetModelMatrix()
    );

    ground_mesh_->Render(GL_TRIANGLES);
}

void Scene3g::Update(const float deltaTime)
{
}

void Scene3g::HandleEvents(const SDL_Event& sdlEvent)
{
    camera_.HandleEvents(sdlEvent);
}


void Scene3g::OnDestroy()
{
}
