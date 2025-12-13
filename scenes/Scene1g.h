#ifndef SCENE1_H
#define SCENE1_H
#include "Scene.h"
#include <Matrix.h>

#include "../Camera.h"
#include "../Texture.h"
using namespace MATH;

/// Forward declarations 
union SDL_Event;
class Body;
class Mesh;
class Shader;

class Scene1g : public Scene {
private:
	Camera* camera_;
	Body* sphere;
	Body* flying_orb_;
	Shader* shader;
	Shader* flying_orb_shader_;
	Mesh* mesh;
	Mesh* flying_orb_mesh_;
	Texture* texture;
	int lightDirection = 1.0f;
	
	Matrix4 projectionMatrix;
	Matrix4 viewMatrix;
	Matrix4 modelMatrix;
	bool drawInWireMode;

public:
	explicit Scene1g();
	virtual ~Scene1g();

	virtual bool OnCreate() override;
	virtual void OnDestroy() override;
	virtual void Update(const float deltaTime) override;
	virtual void Render() const override;
	virtual void HandleEvents(const SDL_Event &sdlEvent) override;
};


#endif // SCENE0_H