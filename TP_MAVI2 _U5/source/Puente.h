#pragma once
#include <box2d.h>
#include <raylib.h>

class Puente {
private:
    b2World* mundo;
    Texture2D texTablon;
    b2Body* hojaIzquierda;
    b2RevoluteJoint* jointIzquierdo;
    float anchoHoja;
    float altoTabla;


public:
    
    Puente(b2World* world, float x, float y, float largo, Texture2D textura);
    ~Puente();
    void Controlar(float velocidad);
    void Draw();
};