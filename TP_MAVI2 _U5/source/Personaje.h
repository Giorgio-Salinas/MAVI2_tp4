#pragma once
#include "raylib.h"
#include <Box2d.h>

class Personaje {
private:
	Texture2D Pj_Walk;
	Texture2D Pj_Jump;
	int ancho;
	int alto;
	float escala;
	float xInicial;
	float yInicial;
	Color color;
	bool mirandoDerecha;
	int cuadroActual;
	float tiempoPorCuadro;
	float temporizador;

public:
	b2Body* body;
	Personaje(b2World* world, float x, float y);
	~Personaje();

	void MoverDerecha();
	void MoverIzquierda();
	void detener();
	void dibujar();
	void resetPos();
	void animar(float deltaTime);
	void actualizar(float deltaTime);
	
};