#include "Juego.h"
#include "MyContactListener.h"

Juego::Juego() {
	currentState = GameState::Waiting;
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

	//piso para el pendulo
	pisos.push_back(new Piso(world, 200.0f, 440.0f, 60.0f, 20.0f, WHITE));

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

	// CONFIGURACIÓN DEL CONTACT LISTENER Y ESTADO INICIAL DEL JUEGO
	listener = new MyContactListener();
	world->SetContactListener(listener);
	currentState = GameState::Waiting;

	// ASOCIA USERDATA AL PERSONAJE 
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
	// PENDULO ENEMIGO
	pendulo = new PenduloEnemigo(world, 200.0f, 450.0f);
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
	delete pendulo;
	
	
	CloseWindow();
}

void Juego::Update() {
	
	// EVALUACIÓN Y LOGICA DE ESTADOS
	
	// ESTADO: WAITING (Esperando interacción)
	if (currentState == GameState::Waiting)
	{
		// Esperar acción del usuario para iniciar el juego
		if (IsKeyPressed(KEY_ENTER)) {
			currentState = GameState::Running;
		}
		return; // Bloquea el avance de la física y el movimiento en el menú
	}

	// ESTADO: RUNNING
	if (currentState == GameState::Running) {

		// Si se activa cualquier sensor, la lógica cambia el estado a EventDetected
		if (listener->activarLlamar || listener->activarSubir || listener->activarPuente) {
			currentState = GameState::EventDetected;
		}
		// Si colisiona con la puerta, el estado pasa a Finished
		if (listener->tocarPuerta) {
			timeFinished = 5.0f;
			currentState = GameState::Finished;
			return;
		}
		if (listener->playerMuerto) {
			timeFinished = 3.0f;
			currentState = GameState::Dead;
			return;
		}
	}

	// ESTADO: EVENT DETECTED
	if (currentState == GameState::EventDetected) {

		// Si el jugador sale de todos los sensores, vuelve a Running
		if (!listener->activarLlamar && !listener->activarSubir && !listener->activarPuente) {
			currentState = GameState::Running;
		}
		// Si toca la puerta mientras hay un circuito activo, pasa a Finished
		if (listener->tocarPuerta) {
			timeFinished = 5.0f;
			currentState = GameState::Finished;
			return;
		}
		if (listener->playerMuerto) {
			timeFinished = 3.0f;
			currentState = GameState::Dead;
			return;
		}
	}

	// ESTADO: DEAD 
	if (currentState == GameState::Dead) {

		pj->detener();
		timeFinished -= 1.0f / 60.0f;

		if (timeFinished <= 0.0f) {
			ResetGame();
			listener->playerMuerto = false;
			currentState = GameState::Running;
		}
		return;
	}

	// ESTADO: FINISHED
	if (currentState == GameState::Finished) {

		pj->detener();

		timeFinished -= 1.0f / 60.0f;

		if (timeFinished <= 0.0f) {
			ResetGame();
			listener->tocarPuerta = false; 
			currentState = GameState::Running; // El sistema vuelve a flujo normal de ejecución
		}
		return;
	}
	
	world->Step(1.0f / 60.0f, 8, 3);

		// Control automatizado de motores
		if (listener->activarLlamar) {
			ascensor->Mover(70.0f);
		}
		else if (listener->activarSubir) {
			ascensor->Mover(-70.0f);
		}
		else {
			ascensor->Mover(0.0f);
		}

	if (listener->activarPuente) {
		puente->Controlar(5.0f);
	}
	else {
		puente->Controlar(-5.0f);
	}

	// Controles manuales del personaje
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

void Juego::ResetGame() {
	pj->resetPos();
	pendulo->resetPos();
	listener->activarLlamar = false;
	listener->activarSubir = false;
	listener->activarPuente = false;
	listener->tocarPuerta = false;
	listener->playerMuerto = false;
	currentState = GameState::Waiting;
}


void Juego::Draw() {
	BeginDrawing();
	ClearBackground(fondo);

	// REPRESENTACIÓN VISUAL SEGMENTADA POR ESTADOS 
	
	//  FEEDBACK EN EL ESTADO DE ESPERA / INSTRUCCIONES
	if (currentState == GameState::Waiting)
	{
		fondoJuego->Draw();
		DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));

		int anchoCartel = 700;
		int altoCartel = 600;
		int posX = (screenWidth - anchoCartel) / 2;
		int posY = (screenHeight - altoCartel) / 2;

		DrawRectangle(posX, posY, anchoCartel, altoCartel, Fade(DARKGRAY, 0.9f));
		DrawRectangleLines(posX, posY, anchoCartel, altoCartel, WHITE);

		DrawText("Box2D - TP 5 ORGANIZACION", screenWidth / 2 - MeasureText("Box2D - TP 4 Eventos y Sensores", 22) / 2, posY + 20, 22, GOLD);
		DrawText("Mecanicas Automaticas del Circuito:", posX + 10, posY + 70, 20, GOLD);
		DrawText("- Pararse en los sensores amarillos para activar mecanismos.", posX + 20, posY + 95, 20, WHITE);
		DrawText(" La puerta lleva al inicio!", posX + 20, posY + 125, 20, RED);
		DrawText("Controles del Personaje:", posX + 10, posY + 155, 20, GOLD);
		DrawText(" A / D : Moverse  |  R : Forzar Reset", posX + 20, posY + 180, 20, WHITE);
		DrawText("PRESIONA [ ENTER ] PARA EMPEZAR", screenWidth / 2 - MeasureText("PRESIONA [ ENTER ] PARA EMPEZAR", 20) / 2, posY + 220, 20, GREEN);
		DrawText("AL TOCAR LA PUERTA EL CIRCUITO SE REINICIA AUTOMATICAMENTE.", posX + 10, posY + 260, 15, RED);
	}

	//   FEEDBACK CUANDO LA SIMULACIÓN ESTÁ ACTIVA (Running o EventDetected o Dead)
	if (currentState == GameState::Running || currentState == GameState::EventDetected || currentState == GameState::Dead)
	{
		fondoJuego->Draw();

		for (Piso* p : pisos) {
			p->Draw();
		}
		pj->dibujar();
		ascensor->Draw();
		puente->Draw();
		puerta->Draw();
		pendulo->Draw();

		// Hitbox dinámica del sensor físico de la puerta
		b2Vec2 posSensor = puertaResetBody->GetPosition();
		DrawRectangleLines((int)posSensor.x - 20, (int)posSensor.y - 45, 40, 90, MAGENTA);

		
		DrawRectangle(290, screenHeight - 40, 60, 20, listener->activarLlamar ? Fade(GREEN, 0.5f) : Fade(YELLOW, 0.3f));

		if (listener->activarPuente) {
			DrawRectangle(500, 245, 450, 70, Fade(GREEN, 0.4f));
		}
		else {
			DrawRectangle(500, 245, 450, 70, Fade(YELLOW, 0.2f));
		}

		DrawRectangle(20, 20, 370, 40, Fade(BLACK, 0.6f));
		DrawRectangleLines(20, 20, 370, 40, RED);
		
	}

	//  FEEDBACK DE LA LÓGICA
	if (currentState == GameState::Running)
	{
	
		DrawText("ESTADO: RUNNING (EXPLORANDO)", 30, 30, 20, RAYWHITE);
	}

	if (currentState == GameState::EventDetected)
	{
		if (listener->activarLlamar)  DrawText("EVENTO: LLAMANDO ELEVADOR", 30, 30, 20, GREEN);
		if (listener->activarSubir)   DrawText("EVENTO: ASCENSOR SUBIENDO", 30, 30, 20, GREEN);
		if (listener->activarPuente)  DrawText("EVENTO: BAJANDO EL PUENTE", 30, 30, 20, GREEN);
		
	}
	// FEEDBACK DEL ESTADO DE MUERTE
	if (currentState == GameState::Dead){
	
		int segundos = (int)timeFinished + 1;
		DrawText(TextFormat("ESTADO: HAS MUERTO (REVIVE EN %d)", segundos), 35, 30, 18, RED);
	}
	

	// FEEDBACK VISUAL PARA EL ESTADO FINISHED
	if (currentState == GameState::Finished)
	{
		
		DrawRectangle(0, 0, screenWidth, screenHeight, Fade(WHITE, 0.1f));

		int anchoCartel = 550;
		int altoCartel = 140;
		int posX = (screenWidth - anchoCartel) / 2;
		int posY = (screenHeight - altoCartel) / 2;

		
		DrawRectangle(posX, posY, anchoCartel, altoCartel, BLACK);
		DrawRectangleLines(posX, posY, anchoCartel, altoCartel, GOLD);

		
		DrawText("CIRCUITO FINALIZADO!", screenWidth / 2 - MeasureText("CIRCUITO FINALIZADO!", 26) / 2, posY + 30, 26, GOLD);
		int segundos = (int)timeFinished + 1;
		DrawText(TextFormat("Esperando reinicio automatico en %d segundos", segundos), screenWidth / 2 - MeasureText(TextFormat("Esperando reinicio automatico en %d segundos", segundos), 20) / 2, posY + 70, 20, WHITE);
	}

	EndDrawing();
}

void Juego::Init() {
	while (!WindowShouldClose()) {

		Update();
		Draw();
	}
}