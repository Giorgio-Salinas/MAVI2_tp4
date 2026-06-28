#include "Piso.h"

Piso::Piso(b2World* world, float x, float y, float w, float h, Color col) {
	pisoA = LoadTexture("assets/pisoA.png");
	width = w;
	height = h;
	color = col;

	b2BodyDef pisoDef;
	pisoDef.type = b2_staticBody;
	pisoDef.position.Set(x, y);
	pisoDef.angle = 0.0f;
	piso = world->CreateBody(&pisoDef);

	b2PolygonShape pisoShape;
	pisoShape.SetAsBox(w / 2.0f, h / 2.0f);

	b2FixtureDef pisoFixtureDef;
	pisoFixtureDef.shape = &pisoShape;
	pisoFixtureDef.density = 1.0f;
	pisoFixtureDef.friction = 0.5f;
	pisoFixtureDef.restitution = 0.3f;
	piso->CreateFixture(&pisoFixtureDef);
}

Piso::~Piso() {
	UnloadTexture(pisoA);
	piso->GetWorld()->DestroyBody(piso);
}
void Piso::Draw() {
    b2Vec2 pos = piso->GetPosition();
    float angle = piso->GetAngle();

    Rectangle sourceRect = {
        0.0f,
        0.0f,
        (float)pisoA.width,
        (float)pisoA.height
    };

    Rectangle destRect = {
        pos.x,
        pos.y,
        width,
        height
    };

    Vector2 origin = {
        width / 2.0f,
        height / 2.0f
    };

    DrawTexturePro(
        pisoA,
        sourceRect,
        destRect,
        origin,
        angle * RAD2DEG,
        WHITE
    );

    // HITBOX ROJO
    DrawRectangleLines(
        pos.x - width / 2,
        pos.y - height / 2,
        width,
        height,
        RED
    );
}
