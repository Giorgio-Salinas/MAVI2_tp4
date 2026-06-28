#include "Puente.h"

Puente::Puente(b2World* world, float x, float y, float largo, Texture2D textura) {
    this->mundo = world;
    this->texTablon = textura;
    this->anchoHoja = largo;
    this->altoTabla = 8.0f;

    // 1. EL ANCLAJE (Pivote estático izquierdo)
   
    b2BodyDef defAnclaje;
    defAnclaje.type = b2_staticBody;
    defAnclaje.position.Set(x, y);
    b2Body* anclajeIzq = mundo->CreateBody(&defAnclaje);

   //el puente inicia a 90 grados 
    b2BodyDef defHoja;
    defHoja.type = b2_dynamicBody;
    defHoja.position.Set(x, y - (anchoHoja / 2.0f));
    defHoja.angle = -90.0f * DEG2RAD; // Arranca vertical
    hojaIzquierda = mundo->CreateBody(&defHoja);

    b2PolygonShape formaHoja;
    formaHoja.SetAsBox((anchoHoja -15.0f) / 2.0f, altoTabla  / 2.0f);

    b2FixtureDef fixtureHoja;
    fixtureHoja.shape = &formaHoja;
    fixtureHoja.density = 1.0f;
    fixtureHoja.friction = 0.0f; // Fricción cero para que el personaje pase fluido
    hojaIzquierda->CreateFixture(&fixtureHoja);
    

    b2RevoluteJointDef jointDef;

    jointDef.bodyA = anclajeIzq;
    jointDef.bodyB = hojaIzquierda;

    jointDef.localAnchorA.Set(0.0f, -10.0f);              // Centro del anclaje estático
    jointDef.localAnchorB.Set(-anchoHoja / 2.0f, 0.0f); // Extremo izquierdo del tablón

    
    jointDef.referenceAngle = 0.0f;
    jointDef.enableLimit = true;
    jointDef.lowerAngle = -70.0f * DEG2RAD;
    jointDef.upperAngle = 0.0f * DEG2RAD;

    jointDef.enableMotor = true;
    jointDef.maxMotorTorque = 10000000000.0f;
    jointDef.motorSpeed = 0.0f;

    jointIzquierdo = (b2RevoluteJoint*)mundo->CreateJoint(&jointDef);
}

Puente::~Puente() {
    if (hojaIzquierda) mundo->DestroyBody(hojaIzquierda);
}

void Puente::Controlar(float velocidad) {
   
    jointIzquierdo->SetMotorSpeed(velocidad);
}

void Puente::Draw() {
    b2Vec2 pos = hojaIzquierda->GetPosition();
    float angulo = hojaIzquierda->GetAngle();

    Rectangle sourceRect = { 0.0f, 0.0f, (float)texTablon.width, (float)texTablon.height };
    Rectangle destRect = { pos.x, pos.y, anchoHoja, altoTabla };
    Vector2 origen = { anchoHoja / 2.0f, altoTabla / 2.0f };

    DrawTexturePro(texTablon, sourceRect, destRect, origen, angulo * RAD2DEG, WHITE);
   
//  HITBOX DEL TABLÓN
    b2PolygonShape* shape =
        (b2PolygonShape*)hojaIzquierda->GetFixtureList()->GetShape();

    for (int i = 0; i < shape->m_count; i++)
    {
        b2Vec2 v1 = hojaIzquierda->GetWorldPoint(shape->m_vertices[i]);
        b2Vec2 v2 = hojaIzquierda->GetWorldPoint(
            shape->m_vertices[(i + 1) % shape->m_count]
        );

        DrawLine(
            (int)v1.x,
            (int)v1.y,
            (int)v2.x,
            (int)v2.y,
            RED
        );
       
    }
    b2Vec2 ancla = jointIzquierdo->GetAnchorA();

    DrawCircle(
        (int)ancla.x,
        (int)ancla.y,
        6,
        GRAY
    );
}