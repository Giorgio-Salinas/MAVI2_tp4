#pragma once
#include <Box2d.h>
#include <raylib.h>

class Ascensor {
private:
	b2Body* bodyA;
	
	b2PrismaticJoint* joint;
	Texture2D pisoA;
	float width;
	float height;
	float velocidad;
	float escala;
	Color color;

public:
	b2Body* bodyB;
	Ascensor(b2World* world, float x, float y, float w, float h, Color col);
	~Ascensor();
	void Mover(float velocidad);
	void Actualizar();
	void Draw();
};

