#pragma once
#include <box2d.h>
#include <raylib.h>

class Caja {
private:
    b2Body* body;
    float w, h;

public:
    Caja(b2World* world, float x, float y, float width, float h);
    void Draw();
};