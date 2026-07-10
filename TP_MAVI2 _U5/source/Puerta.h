#pragma once
#include "raylib.h"
#include <box2d.h>

class Puerta {
private:
    b2Body* body;
    Texture2D textura;
    float width;
    float height;

public:
    Puerta(b2World* world, float x, float y, Texture2D tex) {
        textura = tex;
        width = 80.0f;  
        height = 90.0f;

        
        b2BodyDef bodyDef;
        bodyDef.type = b2_staticBody;
        bodyDef.position.Set(x, y);
        body = world->CreateBody(&bodyDef);

        b2PolygonShape shape;
        shape.SetAsBox(width / 2.0f, height / 2.0f);

        b2FixtureDef fixtureDef;
        fixtureDef.shape = &shape;
        fixtureDef.friction = 0.0f;
        body->CreateFixture(&fixtureDef);
    }

    b2Body* getBody() { return body; }

    void Draw() {
        b2Vec2 pos = body->GetPosition();
        float angle = body->GetAngle();

        Rectangle source = { 0.0f, 0.0f, (float)textura.width, (float)textura.height };
        Rectangle dest = { pos.x, pos.y, width, height };
        Vector2 origin = { width / 2.0f, height / 2.0f };

        DrawTexturePro(textura, source, dest, origin, angle * RAD2DEG, WHITE);
    }
};