#pragma once
#include "raylib.h"
#include <Box2d.h>
#include <vector>
#include "Piso.h"
#include "Personaje.h"
#include "Ascensor.h"
#include "Caja.h"
#include "Fondo.h"
#include "Puente.h"
#include "Puerta.h"
using namespace std;

enum class GameState {
	Waiting,
	CircuitActive,
	Finished
};

enum class BodyTag {
	Unknown,
	Player,
	SensorLlamarAscensor, // Sensor 1
	SensorSubirAscensor,  // Sensor 2
	SensorBajarPuente,    // Sensor 3
	PuertaReset           // Colisión normal (Puerta)
};

struct BodyData {
	BodyTag tag;
};

class MyContactListener;

class Juego{
private:
	int screenWidth;
	int screenHeight;
	Color fondo;
	b2World* world;
	Personaje* pj;
	Ascensor* ascensor;
	Puente* puente;
	Texture2D texTabla;
	Fondo* fondoJuego;
	vector<Piso*> pisos;
	b2Body* paredIzquierda;
	b2Body* paredDerecha;
	bool instrucciones;
	
	MyContactListener* listener;  // contactos
	GameState currentState;       // El estado actual

	b2Body* sensorLlamarBody;     // Cuerpo del Sensor 1 (Abajo)
	b2Body* sensorSubirBody;      // Cuerpo del Sensor 2 (En el ascensor)
	b2Body* sensorPuenteBody;     // Cuerpo del Sensor 3 (Arriba)
	b2Body* puertaResetBody;      // Cuerpo de la Puerta
	Puerta* puerta;
	Texture2D texPuerta;

public:
	Juego();
	~Juego();
	void Init();
	void Update();
	void Draw();

	
};

