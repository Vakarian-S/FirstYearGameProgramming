#pragma once
#include "Scene.h"
#include "../Camera.h"
#include "../Body.h"
#include "../Mesh.h"
#include "../Shader.h"
#include "../Texture.h"

class Scene3g : public Scene
{

private:
    // Global
    Camera camera_;

    // Submarine
    Body* submarine_body_;
    Mesh* submarine_mesh_;
    Shader* submarine_shader_;
    Texture* submarine_texture_;

    /** Ground **/
    Body* ground_body_;
    Mesh* ground_mesh_;
    Shader* ground_shader_;
    Texture* ground_texture_;

    
public:
    Scene3g();
    ~Scene3g() override;

    void Render() const override;
    void RenderGround() const;
    void Update(const float deltaTime) override;
    void HandleEvents(const SDL_Event& sdlEvent) override;
    bool OnCreate() override;
    void OnDestroy() override;
};
