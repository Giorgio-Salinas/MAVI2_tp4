#include "Ascensor.h"

Ascensor::Ascensor(b2World* world, float x, float y, float w, float h, Color col) {
	pisoA = LoadTexture("assets/pisoA.png");
	width = w;
	height = h;
	escala = 1.0f;
	color = col;
	// cuerpo físico del ascensor
	b2BodyDef bodyDefA;
	bodyDefA.type = b2_staticBody; // Cuerpo estático para que no se mueva
	bodyDefA.position.Set(x, y);
	bodyA = world->CreateBody(&bodyDefA);
	//cuerpoB el ascensor
	b2BodyDef bodyDefB;
	bodyDefB.type = b2_dynamicBody;
	bodyDefB.position.Set(x, y);
	bodyB = world->CreateBody(&bodyDefB);
	
	b2PolygonShape shapeB;
	shapeB.SetAsBox(width / 2.0f, height / 2.0f);

	b2FixtureDef fixtureDefB;
	fixtureDefB.shape = &shapeB;
	fixtureDefB.density = 1.5f;
	fixtureDefB.friction = 0.3f;
	bodyB->CreateFixture(&fixtureDefB);

	// junta prismatic para conectar el cuerpoB al cuerpoA
	b2PrismaticJointDef jointDef;
	b2Vec2 anchor(x, y); // Punto de conexión
	b2Vec2 axis(0.0f, 1.0f); // Eje de movimiento vertical
	jointDef.Initialize(bodyA, bodyB, anchor, axis);
	jointDef.enableLimit = true;
	jointDef.lowerTranslation = -100.0f; // Límite inferior
	jointDef.upperTranslation = 190.0f; // Límite superior
	jointDef.enableMotor = true;
	jointDef.maxMotorForce = 5000000.0f; // Fuerza máxima del motor

	joint = (b2PrismaticJoint*)world->CreateJoint(&jointDef);


}

Ascensor::~Ascensor() {
	UnloadTexture(pisoA);
	bodyA->GetWorld()->DestroyBody(bodyA);
	bodyB->GetWorld()->DestroyBody(bodyB);
}

void Ascensor::Mover(float velocidad) {
	joint->SetMotorSpeed(velocidad);
	
}

void Ascensor::Actualizar() {
	
}
void Ascensor::Draw() {
	b2Vec2 pos = bodyB->GetPosition();
	float angle = bodyB->GetAngle();

	Rectangle sourceRect = { 0.0f, 0.0f, (float)pisoA.width, (float)pisoA.height };
	Rectangle destRect = { pos.x, pos.y, width * escala, height * escala };
	Vector2 origin = { (width * escala) / 2.0f, (height * escala) / 2.0f };

	DrawTexturePro(pisoA, sourceRect, destRect, origin, angle * RAD2DEG, WHITE);
	
// HITBOX DEL ASCENSOR

	b2PolygonShape* shape =
		(b2PolygonShape*)bodyB->GetFixtureList()->GetShape();

	for (int i = 0; i < shape->m_count; i++)
	{
		b2Vec2 v1 = bodyB->GetWorldPoint(shape->m_vertices[i]);

		b2Vec2 v2 = bodyB->GetWorldPoint(
			shape->m_vertices[(i + 1) % shape->m_count]
		);

		DrawLine(
			(int)v1.x,
			(int)v1.y,
			(int)v2.x,
			(int)v2.y,
			BLUE
		);
	}
}