#pragma once
#include "Scene.h"
#include "../Camera.h"
#include "../Body.h"
#include "../Texture.h"

class Scene4g : public Scene
{
private:
    /* Camera */
    Camera camera_;

    // Plane
    Body* terrain_body_;
    Mesh* terrain_mesh_;
    Shader* tessellation_shader_;
    Shader* terrain_shader_;
    Texture* terrain_texture_;
    Texture* terrain_height_map_;
    Texture* terrain_normal_map_;
    Texture* terrain_diffuse_map_;
    float tessellation_level_ = 32.0f; 

    /* Squid game */
    /** Head **/
    Body* jellyfish_head_body_;
    MATH::Matrix4 jellyfish_head_model_matrix_;
    Shader* jellyfish_head_shader_;
    Mesh* jellyfish_head_mesh_;
    Texture* jellyfish_head_texture_;
    float jellyfish_head_angle_ = 0.0f;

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


    float time = 0.0f;

    
public:
    Scene4g();
    ~Scene4g() override;
    void Render() const override;
    void HandleEvents(const SDL_Event& sdlEvent) override;
    bool OnCreate() override;
    bool create_jellyfish_anchors();
    bool create_jellyfish_tentacles();
    void apply_gravity_to_anchors(float delta_time);
    void Update(const float deltaTime) override;
    void OnDestroy() override;
};
