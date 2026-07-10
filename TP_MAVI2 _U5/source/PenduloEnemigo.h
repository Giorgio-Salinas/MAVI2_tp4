#pragma once
#include "box2d.h"
#include "raylib.h"
#include "Definitions.h"

class PenduloEnemigo {
private:
    b2Body* baseBody;
    b2Body* bolaBody;
    b2RevoluteJoint* joint;
    float radio;

public:
    
    PenduloEnemigo(b2World* world, float posX, float posY);
    ~PenduloEnemigo();
    void Draw();
    void resetPos();
};