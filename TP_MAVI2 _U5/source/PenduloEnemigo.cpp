#include "PenduloEnemigo.h"


#include "PenduloEnemigo.h"

PenduloEnemigo::PenduloEnemigo(b2World* world, float posX, float posY) {
    
    radio = 22.0f;
    b2BodyDef defBase;
    defBase.type = b2_staticBody;
    defBase.position.Set(posX, posY);
    baseBody = world->CreateBody(&defBase);

    
    b2BodyDef defBola;
    defBola.type = b2_dynamicBody;
    defBola.position.Set(posX + 80.0f, posY);
    bolaBody = world->CreateBody(&defBola);

    b2CircleShape formaBola;
    formaBola.m_radius = radio;

    b2FixtureDef fixBola;
    fixBola.shape = &formaBola;
    fixBola.density = 2.0f;     
    fixBola.restitution = 0.0f; 
    bolaBody->CreateFixture(&fixBola);

    BodyData* dataPendulo = new BodyData{ BodyTag::PenduloEnemigo };
    bolaBody->GetUserData().pointer = reinterpret_cast<uintptr_t>(dataPendulo);

    b2RevoluteJointDef jointDef;
    jointDef.Initialize(baseBody, bolaBody, baseBody->GetPosition());
    joint = (b2RevoluteJoint*)world->CreateJoint(&jointDef);
}

PenduloEnemigo::~PenduloEnemigo() {
   
}

void PenduloEnemigo::resetPos() {
   
    bolaBody->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
    bolaBody->SetAngularVelocity(0.0f);
    bolaBody->SetTransform(b2Vec2(280.0f, 450.0f), 0.0f);
}

void PenduloEnemigo::Draw() {
    b2Vec2 posBase = baseBody->GetPosition();
    b2Vec2 posBola = bolaBody->GetPosition();

    DrawLineV(Vector2{ posBase.x, posBase.y }, Vector2{ posBola.x, posBola.y }, GRAY);

    DrawCircle((int)posBola.x, (int)posBola.y, radio, RED);
    DrawCircleLines((int)posBola.x, (int)posBola.y, radio, MAROON);
}