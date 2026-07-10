#pragma once
#include <Box2d.h>
#include <raylib.h>

class Piso{
private:
	b2Body* piso;
	Texture2D pisoA;
	float width;
	float height;
	Color color;
public:
	Piso(b2World* world, float x, float y, float w, float h, Color col);
	~Piso();
	void Draw();
	b2Body* GetBody() { return piso; }
};

