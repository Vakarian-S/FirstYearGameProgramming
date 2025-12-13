#ifndef SCENE0P_H
#define SCENE0P_H
#include "Scene.h"
#include "Vector.h"
#include <Matrix.h>
#include <vector>

#include "../Box.h"
#include "../Camera.h"
#include "../MyPlane.h"
#include "../Texture.h"
using namespace MATH;

/// Forward declarations 
union SDL_Event;
class Body;
class Mesh;
class Shader;

struct CollisionResult {
	bool collided;
	float penetrationDepth;
	Vec3 collisionNormal; // glm for vector math, adjust based on your math library
};

class Scene0p : public Scene {
private:
	Camera* camera_;
	Body* sphere_;
	Body* plane_;
	std::vector<Body*> floor_tiles_ = std::vector<Body*>();
	MyPlane* plane_shape_;
	std::vector<MyPlane*> floor_tiles_shapes_ = std::vector<MyPlane*>();
	std::vector<Body*> cubes = std::vector<Body*>();
	std::vector<Box*> boxes = std::vector<Box*>();
	Shader* shader_;
	Mesh* mesh_;
	Mesh* plane_mesh_;
	Mesh* cube_mesh_;
	Texture* texture_;
	Texture* floor_texture_;
	Matrix4 projection_matrix_;
	Matrix4 view_matrix_;
	bool drawInWireMode;
	Vec3 camera_position = Vec3(0.0f, 5.0f, 10.0f);
	
	

public:
	explicit Scene0p();
	virtual ~Scene0p();

	virtual bool OnCreate() override;
	virtual void OnDestroy() override;
	virtual void Update(const float deltaTime) override;
	virtual void Render() const override;
	virtual void HandleEvents(const SDL_Event &sdlEvent) override;
	CollisionResult CheckSphereBoxCollision(Body& sphere, Box& box);
};


#endif // SCENE0P_H