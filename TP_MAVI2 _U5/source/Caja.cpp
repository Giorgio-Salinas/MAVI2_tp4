#include "Caja.h"

Caja::Caja(b2World* world, float x, float y, float width, float height)
{
    w = width;
    h = height;
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position.Set(x, y);

    body = world->CreateBody(&bodyDef);

    b2PolygonShape shape;
    shape.SetAsBox(w / 2.0f, h / 2.0f);

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = 1.0f;
    fixtureDef.friction = 0.3f;

    body->CreateFixture(&fixtureDef);
}

void Caja::Draw()
{
    b2Vec2 pos = body->GetPosition();

    DrawRectangle(
        (int)(pos.x - 20),
        (int)(pos.y - 20),
        40,
        40,
        GREEN

    );
    

    DrawText(
        TextFormat("Y=%.2f", pos.y),
        20, 150, 20, WHITE);
}