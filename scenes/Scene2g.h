#ifndef SCENE2_H
#define SCENE2_H
#include "Scene.h"

#include "../Camera.h"
#include "../Texture.h"
using namespace MATH;

/// Forward declarations 
union SDL_Event;
class Body;
class Mesh;
class Shader;

class Scene2g : public Scene
{
private:
    // Global Components
    Camera* camera_;
    Shader* four_light_shader_;

    // Skull
    Body* skull_body_;
    Mesh* skull_mesh_;
    Texture* skull_texture_;
    Trackball* skull_trackball_;

    // Eyes
    Body* eye_bodies_[2];
    Body* eye_body_;
    Mesh* eye_mesh_;
    Texture* eye_texture_;

    // Base
    Body* base_body_;
    Mesh* base_mesh_;
    Texture* base_texture_;

    bool draw_in_wire_mode_;

public:
    explicit Scene2g();
    ~Scene2g() override;

    /**
     * Creates the body, mesh and texture of the skull head
     */
    void CreateSkullBody();

    /**
     * Creates both eyes' bodies, meshes and textures.
     */
    void CreateSkullEyes();

    /**
     * Create the body, mesh and texture of the tetrahedic base
     */
    void CreateSkullBase();

    /**
     * Calls all the initial build of the scene.
     * @return boolean indicating whether creation was successful
     */
    bool OnCreate() override;

    /**
     * Calls all the destructors needed to close the scene.
     */
    virtual void OnDestroy() override;

    /**
     * Update method for physics called on every frame
     * @param deltaTime delta time between the last frame.
     */
    virtual void Update(const float deltaTime) override;

    /**
     * Calls the rendering function in every frame.
     */
    virtual void Render() const override;

    /**
     * Calls the render method for the base
     */
    void RenderBase() const;

    /**
     * Calls the render method of the skull
     */
    void RenderSkull() const;

    /**
     * Calls the render method for the eyes.
     */
    void RenderEyes() const;

    /**
     * Rotates the eyes of the skull to the mouse position
     * @param mouse_x X position of the mouse in SDL Coordinates
     * @param mouse_y Y position of the mouse in SDL Coordinates
     */
    void RotateEyesToMouse(float mouse_x, float mouse_y) const;
    /**
     * Handles events sent by sdl
     * @param sdlEvent event to handle.
     */
    void HandleEvents(const SDL_Event& sdlEvent) override;
};


#endif // SCENE2_H
