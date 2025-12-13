#pragma once
#include <Matrix.h>
#include <vector>


#include "Scene.h"
#include "../Body.h"
#include "../Camera.h"
#include "../Shader.h"
#include "../Texture.h"

class Scene3p : public Scene
{
public:
    Scene3p();
    ~Scene3p() override = default;
    
    /** Creators **/
    bool create_jellyfish_head();
    bool create_jellyfish_anchors();
    bool create_jellyfish_tentacles();

    /** Renderers **/
    void render_jellyfish_head() const;
    void render_jellyfish_anchors() const;
    void render_jellyfish_tentacles() const;

    /** Physics **/
    void apply_gravity_to_anchors(float delta_time);

    void Render() const override;
    void HandleEvents(const SDL_Event& sdlEvent) override;
    bool OnCreate() override;
    void Update(const float deltaTime) override;
    void OnDestroy() override;

private:

    /** Global **/
    Camera camera_;

    /** Head **/
    Body* jellyfish_head_body_;
    MATH::Matrix4 jellyfish_head_model_matrix_;
    Shader* jellyfish_head_shader_;
    Mesh* jellyfish_head_mesh_;
    Texture* jellyfish_head_texture_;
    
    /** Anchors **/
    std::vector<Body*> jellyfish_anchors_bodies_;
    std::vector<MATH::Matrix4> jellyfish_anchors_model_matrices_;

    /** Tentacles **/
    std::vector<Body*> tentacle_sphere_bodies_;
    std::vector<MATH::Matrix4> jellyfish_tentacles_model_matrices_;

    /** Parameters **/
    const int num_of_anchors_ = 10;
    const int spheres_per_anchor_ = 10;
    const float spacing_ = 1.0f;
};
