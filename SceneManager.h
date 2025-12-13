#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include <string>

class SceneManager
{
public:
    SceneManager();
    ~SceneManager();
    void Run();
    bool Initialize(std::string name_, int width_, int height_);
    void HandleEvents();

private:
    enum class SCENE_NUMBER : uint8_t
    {
        scene0_g = 0,
        scene0_p,
        scene1_g,
        scene2_g,
        scene2_p,
        scene3_g,
        scene3_p,
        scene4_g,
        scene4_p,
    };

    class Scene* currentScene;
    class Timer* timer;
    class Window* window;

    unsigned int fps;
    bool isRunning;
    bool fullScreen;
    bool BuildNewScene(SCENE_NUMBER scene_);
};


#endif // SCENEMANAGER_H
