#pragma once
#include "../Body.h"
#include "../Camera.h"
#include "Scene.h"

class Scene2p : public Scene
{
private:
    // Global Components
    Camera* camera_;
    bool top_down_camera_ = false;
    float stationary_check_time_counter = 0.0;
    Shader* four_light_shader_;
    Shader* normal_shader_;
    Trackball* global_trackball_;

    // Player Ball
    Body* player_ball_body_;
    Mesh* player_ball_mesh_;
    Texture* player_ball_texture_;

    // Game Balls
    std::vector<Body*> game_ball_bodies_;
    Body* game_ball_body_;
    Mesh* game_ball_mesh_;
    Texture* game_ball_texture_;

    // Main Plane
    Body* main_plane_;
    Mesh* main_plane_mesh_;
    Texture* main_plane_texture_;

    // Holes
    std::vector<Body*> hole_bodies_;
    Mesh* hole_mesh_;
    Texture* hole_texture_;

    bool draw_in_wire_mode_;

public:
    Scene2p();
    ~Scene2p() override;

    /**
     * Creates the player sphere body, mesh and texture
     */
    void CreatePlayerBall();

    /**
        * Creates the game sphere body, mesh and texture
        */
    void CreateGameBall();
    void CreateGameBalls();

    /**
     * Creates the Plane body, mesh and texture
     */
    void CreateMainPlane();
    void CreateHoles();

    /**
        * Calls the render method of player ball
        */
    void RenderPlayerBall() const;

    /**
           * Calls the render method of the game ball
           */
    void RenderGameBall(const Body* ball_body) const;

    /**
        * Calls the render method of the table holes
        */
    void RenderHole(const Body* hole_body) const;

    /**
     * Calls the render method of the main plate
     */
    void RenderMainPLane() const;

    /**
     * Draws the normals on a given mesh
     * @param body
     * @param mesh mesh to use to draw the normals
     * @param color colors of the drawn normals
     */
    void DrawNormals(const Body& body, const Mesh& mesh, Vec4 color) const;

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
        * Handles events sent by sdl
        * @param sdlEvent event to handle.
        */
    void HandleEvents(const SDL_Event& sdlEvent) override;

    void UpdateBallCollisions();

    void CollideSphereWithWalls(Body* sphere) const;


    /**
     * Checks the state of all the balls to make sure all the balls have stopped moving
     * in order to take the next turn
     * @return boolean indicating true if all balls stopped moving and false if otherwise
     */
    bool AreBallsStationary();

    /**
     * Deletes a Game ball if it enters a hole
     */
    void ScoreBall();
};
