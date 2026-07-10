#include "Personaje.h"

Personaje::Personaje(b2World* world, float x, float y) {
	Pj_Walk = LoadTexture("assets/walk.png");
	ancho = Pj_Walk.width / 8;
	alto = Pj_Walk.height;
	escala = 1.5f;
	color = WHITE;
	mirandoDerecha = true;
	cuadroActual = 0;
	tiempoPorCuadro = 0.07f;
	temporizador = 0.0f;
	xInicial = x;
	yInicial = y;

	b2BodyDef bodyDef;
	bodyDef.type = b2_dynamicBody;
	bodyDef.position.Set(x, y);
	bodyDef.fixedRotation = true;
	body = world->CreateBody(&bodyDef);

	
	b2PolygonShape shape;
	shape.SetAsBox(5.0f, 22.0f);

	b2FixtureDef fixtureDef;
	fixtureDef.shape = &shape;
	fixtureDef.density = 1.0f;
	fixtureDef.friction = 0.0f;

	body->CreateFixture(&fixtureDef);
	b2CircleShape pies;
	pies.m_radius = 15.0f;
	pies.m_p.Set(0.0f, 18.0f);

	b2FixtureDef fixturePies;
	fixturePies.shape = &pies;
	fixturePies.density = 1.0f;
	fixturePies.friction = 0.0f;

	body->CreateFixture(&fixturePies);
}

Personaje::~Personaje() {
	UnloadTexture(Pj_Walk);
}


void Personaje::MoverDerecha() {
	float velYActual = body->GetLinearVelocity().y;

	if (velYActual > 3.5f) {
		body->SetLinearVelocity(b2Vec2(0.0f, velYActual));
		return;
	}

	body->SetLinearVelocity(b2Vec2(150.0f, velYActual));
	mirandoDerecha = true;
}

void Personaje::MoverIzquierda() {
	float velYActual = body->GetLinearVelocity().y;

	
	if (velYActual > 3.5f) {
		body->SetLinearVelocity(b2Vec2(0.0f, velYActual));
		return;
	}

	body->SetLinearVelocity(b2Vec2(-150.0f, velYActual));
	mirandoDerecha = false;
}

void Personaje::detener() {
	body->SetLinearVelocity(b2Vec2(0.0f, body->GetLinearVelocity().y));
}

void Personaje::dibujar() {
	b2Vec2 pos = body->GetPosition();
	float angle = body->GetAngle();
	Texture2D textura = Pj_Walk;

	float anchoRecorte = mirandoDerecha ? (float)ancho : (float)-ancho;
	Rectangle sourceRect = { (float)(cuadroActual * ancho), 0.0f, anchoRecorte, (float)alto };

	Rectangle destRect = { pos.x, pos.y, ancho * escala, alto * escala };
	Vector2 origin = { (ancho * escala) / 2.0f, (alto * escala) / 2.0f };

	DrawTexturePro(textura, sourceRect, destRect, origin, angle * RAD2DEG, color);
	for (b2Fixture* fixture = body->GetFixtureList();
		fixture != nullptr;
		fixture = fixture->GetNext())
	{
		if (fixture->GetType() == b2Shape::e_polygon)
		{
			b2PolygonShape* shape =
				(b2PolygonShape*)fixture->GetShape();

			for (int i = 0; i < shape->m_count; i++)
			{
				b2Vec2 v1 =
					body->GetWorldPoint(shape->m_vertices[i]);

				b2Vec2 v2 =
					body->GetWorldPoint(
						shape->m_vertices[(i + 1) % shape->m_count]
					);

				DrawLine(
					(int)v1.x,
					(int)v1.y,
					(int)v2.x,
					(int)v2.y,
					GREEN
				);
			}
		}

		if (fixture->GetType() == b2Shape::e_circle)
		{
			b2CircleShape* circle =
				(b2CircleShape*)fixture->GetShape();

			b2Vec2 centro =
				body->GetWorldPoint(circle->m_p);

			DrawCircleLines(
				(int)centro.x,
				(int)centro.y,
				circle->m_radius,
				YELLOW
			);
		}
	}
	
}

void Personaje::resetPos() {
	body->SetTransform(b2Vec2(xInicial, yInicial), 0.0f);
	body->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
}

void Personaje::animar(float deltaTime) {
	temporizador += deltaTime;
	if (temporizador >= tiempoPorCuadro) {
		cuadroActual = (cuadroActual + 1) % 8;
		temporizador = 0.0f;
	}
}

void Personaje::actualizar(float deltaTime) {
	b2Vec2 vel = body->GetLinearVelocity();
	if (vel.x != 0) {
		animar(deltaTime);
	}
	else {
		cuadroActual = 0;
	}
}