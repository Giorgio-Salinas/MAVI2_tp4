#include "Juego.h"
#include "MyContactListener.h"

Juego::Juego() {
	screenWidth = 1080;
	screenHeight = 600;
	fondo = { 0, 0, 0, 0 };
	InitWindow(screenWidth, screenHeight, "MAVI II - Giorgio Salinas");
	SetTargetFPS(60);
	instrucciones = true;
	texTabla = LoadTexture("assets/tronco.png");
	fondoJuego = new Fondo();
	b2Vec2 gravity(0.0f, 150.0f);
	world = new b2World(gravity);
	texPuerta = LoadTexture("assets/puerta.png");

	//pisos de abajo
	pisos.push_back(new Piso(world, 120.0f, screenHeight - 10.0f, 450.0f, 20.0f, WHITE));
	pisos.push_back(new Piso(world, 780.0f, screenHeight - 10.0f, 650.0f, 20.0f, WHITE));

	//pisos de soporte para el puente
	pisos.push_back(new Piso(world, 1000.0f, 300.0f, 190.0f, 20.0f, WHITE));
	pisos.push_back(new Piso(world, 510.0f, 300.0f, 100.0f, 20.0f, WHITE));

	pj = new Personaje(world, 100.0f, 560.0f);
	ascensor = new Ascensor(world, 400.0f, 400.0f, 100.0f, 20.0f, WHITE);
	puente = new Puente(world, 540.5f, 295.0f, 370.0f, texTabla);

	// PARED IZQUIERDA INVISIBLE
	b2BodyDef paredIzqDef;
	paredIzqDef.type = b2_staticBody;
	paredIzqDef.position.Set(-10.0f, screenHeight / 2.0f);
	paredIzquierda = world->CreateBody(&paredIzqDef);

	b2PolygonShape formaParedIzq;
	formaParedIzq.SetAsBox(10.0f, screenHeight / 2.0f);

	b2FixtureDef fixtureParedIzq;
	fixtureParedIzq.shape = &formaParedIzq;
	fixtureParedIzq.friction = 0.0f;
	paredIzquierda->CreateFixture(&fixtureParedIzq);

	// PARED DERECHA INVISIBLE
	b2BodyDef paredDerDef;
	paredDerDef.type = b2_staticBody;
	paredDerDef.position.Set(screenWidth + 10.0f, screenHeight / 2.0f);
	paredDerecha = world->CreateBody(&paredDerDef);

	b2PolygonShape formaParedDer;
	formaParedDer.SetAsBox(10.0f, screenHeight / 2.0f);

	b2FixtureDef fixtureParedDer;
	fixtureParedDer.shape = &formaParedDer;
	fixtureParedDer.friction = 0.0f;
	paredDerecha->CreateFixture(&fixtureParedDer);

	
	// CONFIGURACION REGISTRO DEL LISTENER
	
	listener = new MyContactListener();
	world->SetContactListener(listener);
	currentState = GameState::Waiting;

	// ASOCIAR USERDATA AL PERSONAJE 
	BodyData* dataPJ = new BodyData{ BodyTag::Player };
	pj->body->GetUserData().pointer = reinterpret_cast<uintptr_t>(dataPJ);

	// SENSOR 1: LLAMAR ASCENSOR (Abajo en el piso, a la izquierda del ascensor)
	b2BodyDef defLlamar;
	defLlamar.type = b2_staticBody;
	defLlamar.position.Set(320.0f, screenHeight - 30.0f);
	sensorLlamarBody = world->CreateBody(&defLlamar);

	b2PolygonShape formaLlamar;
	formaLlamar.SetAsBox(30.0f, 10.0f);

	b2FixtureDef fixLlamar;
	fixLlamar.shape = &formaLlamar;
	fixLlamar.isSensor = true; 
	sensorLlamarBody->CreateFixture(&fixLlamar);

	BodyData* dataLlamar = new BodyData{ BodyTag::SensorLlamarAscensor };
	sensorLlamarBody->GetUserData().pointer = reinterpret_cast<uintptr_t>(dataLlamar);

	// 3. SENSOR 2: SUBIR EN ASCENSOR
	b2PolygonShape formaSubir;
	formaSubir.SetAsBox(40.0f, 20.0f, b2Vec2(0.0f, -15.0f), 0.0f);

	b2FixtureDef fixSubir;
	fixSubir.shape = &formaSubir;
	fixSubir.isSensor = true;
	ascensor->bodyB->CreateFixture(&fixSubir); 

	BodyData* dataSubir = new BodyData{ BodyTag::SensorSubirAscensor };
	ascensor->bodyB->GetUserData().pointer = reinterpret_cast<uintptr_t>(dataSubir);

	//SENSOR 3: BAJAR EL PUENTE
	b2BodyDef defPuente;
	defPuente.type = b2_staticBody;
	defPuente.position.Set(700.0f, 280.0f);
	sensorPuenteBody = world->CreateBody(&defPuente);

	b2PolygonShape formaPuente;
	formaPuente.SetAsBox(220.0f, 35.0f);

	b2FixtureDef fixPuente;
	fixPuente.shape = &formaPuente;
	fixPuente.isSensor = true;
	sensorPuenteBody->CreateFixture(&fixPuente);

	BodyData* dataPuente = new BodyData{ BodyTag::SensorBajarPuente };
	sensorPuenteBody->GetUserData().pointer = reinterpret_cast<uintptr_t>(dataPuente);

	//PUERTA RESET (Al final del nivel)
	
	puerta = new Puerta(world, 1020.0f, 250.0f, texPuerta);
	puertaResetBody = puerta->getBody(); 

	BodyData* dataPuerta = new BodyData{ BodyTag::PuertaReset };
	puertaResetBody->GetUserData().pointer = reinterpret_cast<uintptr_t>(dataPuerta);
}

Juego::~Juego() {

	delete fondoJuego;
	for (Piso* p : pisos) {
		delete p;
	}
	delete ascensor;
	delete pj;
	delete puente;
	UnloadTexture(texTabla);
	delete world;
	delete listener;
	delete puerta;
	UnloadTexture(texPuerta);
	
	
	CloseWindow();
}



void Juego::Update() {
	if (instrucciones) {
		if (IsKeyPressed(KEY_ENTER)) {
			instrucciones = false;
		}
		return;
	}
	world->Step(1.0f / 60.0f, 8, 3);

	// ESTADOS: Actualiza el estado lógico según los sensores
	if (listener->activarLlamar || listener->activarSubir || listener->activarPuente) {
		currentState = GameState::CircuitActive;
	}
	else {
		currentState = GameState::Waiting;
	}

	// CONTROL AUTOMATIZADO 1: LLAMA EL ASCENSOR
	if (listener->activarLlamar) {
		ascensor->Mover(70.0f); // El ascensor baja automáticamente
	}
	// CONTROL AUTOMATIZADO 2: SUBIR EN ASCENSOR 
	else if (listener->activarSubir) {
		ascensor->Mover(-70.0f); // El ascensor sube automáticamente
	}
	else {
		ascensor->Mover(0.0f);
	}

	// CONTROL AUTOMATIZADO 3: BAJAR EL PUENTE
	if (listener->activarPuente) {
		puente->Controlar(5.0f); // Baja automáticamente mientras esta parado arriba del sensor
	}
	else {
		puente->Controlar(-5.0f); // Vuelve a subirse si se baja del sensor
	}

	// RESPUESTA COLISIÓN NORMAL: PUERTA RESET
	if (listener->tocarPuerta) {
		pj->resetPos();
		listener->tocarPuerta = false; // Reset flag mecánico del impacto
	}

	//mov del personaje con A y D
	if (IsKeyDown(KEY_D)) {
		pj->MoverDerecha();
	}
	else if (IsKeyDown(KEY_A)) {
		pj->MoverIzquierda();
	}
	else {
		pj->detener();
	}

	if (IsKeyPressed(KEY_R)) {
		pj->resetPos();
	}

	pj->actualizar(1.0f / 60.0f);
	ascensor->Actualizar();
}


void Juego::Draw() {
	BeginDrawing();
	ClearBackground(fondo);
	fondoJuego->Draw();

	for (Piso* p : pisos) {
		p->Draw();
	}
	pj->dibujar();
	ascensor->Draw();
	puente->Draw();
	puerta->Draw();

	
	// sensor de ascensor (Verde si está activo, Amarillo sin contacto)
	DrawRectangle(290, screenHeight - 40, 60, 20, listener->activarLlamar ? Fade(GREEN, 0.5f) : Fade(YELLOW, 0.3f));

	// Sensor del puente (Verde si está activo, Amarillo sin contacto)
	if (listener->activarPuente) {
		DrawRectangle(500, 245, 450, 70, Fade(GREEN, 0.4f));
	}
	else {
		DrawRectangle(500, 245, 450, 70, Fade(YELLOW, 0.2f));
	}
	
	
	if (currentState == GameState::CircuitActive) {
		if (listener->activarLlamar)  DrawText("EVENTO: LLAMANDO ELEVADOR", 30, 30, 20, GREEN);
		if (listener->activarSubir)   DrawText("EVENTO: ASCENSOR SUBIENDO", 30, 30, 20, GREEN);
		if (listener->activarPuente)  DrawText("EVENTO: BAJANDO EL PUENTE", 30, 30, 20, GREEN);
	}
	else {
		DrawText("ESTADO: EXPLORANDO ", 30, 30, 20, RAYWHITE);
	}

	// Pantalla de instrucciones iniciales
	if (instrucciones) {
		DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));
		int anchoCartel = 700;
		int altoCartel = 600;
		int posX = (screenWidth - anchoCartel) / 2;
		int posY = (screenHeight - altoCartel) / 2;

		DrawRectangle(posX, posY, anchoCartel, altoCartel, Fade(DARKGRAY, 0.9f));
		DrawRectangleLines(posX, posY, anchoCartel, altoCartel, WHITE);
		DrawText("Box2D - TP 4 Eventos y Sensores", screenWidth / 2 - MeasureText("Box2D - TP 4 Eventos y Sensores", 22) / 2, posY + 20, 22, GOLD);
		DrawText("Mecanicas Automaticas del Circuito:", posX + 10, posY + 70, 20, GOLD);
		DrawText("- Pararse en las placas amarillas para activar mecanismos.", posX + 20, posY + 95, 20, WHITE);
		DrawText(" La puerta lleva al inicio!", posX + 20, posY + 125, 20, RED);
		DrawText("Controles del Personaje:", posX + 10, posY + 155, 20, GOLD);
		DrawText(" A / D : Moverse  |  R : Forzar Reset", posX + 20, posY + 180, 20, WHITE);
		DrawText("PRESIONA [ ENTER ] PARA EMPEZAR", screenWidth / 2 - MeasureText("PRESIONA [ ENTER ] PARA EMPEZAR", 20) / 2, posY + 220, 20, GREEN);
	}

	EndDrawing();
}

void Juego::Init() {
	while (!WindowShouldClose()) {

		Update();
		Draw();
	}
}