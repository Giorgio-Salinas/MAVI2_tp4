#include "Fondo.h"

Fondo::Fondo() {
	fondo = LoadTexture("assets/FondoPx.png");
}

Fondo::~Fondo() {
	UnloadTexture(fondo);
}

void Fondo::Draw() {
	float anchoVentana = (float)GetScreenWidth();
	float altoVentana = (float)GetScreenHeight();
	float escalaX = anchoVentana / (float)fondo.width;
	float escalaY = altoVentana / (float)fondo.height;
	float escalaFinal = (escalaX > escalaY) ? escalaX : escalaY;

	Rectangle sourceRect = { 0.0f, 0.0f, (float)fondo.width, (float)fondo.height };
	Rectangle destRect = { anchoVentana / 2.0f, 0.0f, (float)fondo.width * escalaFinal, (float)fondo.height * escalaFinal };
	Vector2 origin = { destRect.width / 2.0f, 0.0f };

	DrawTexturePro(fondo, sourceRect, destRect, origin, 0.0f, WHITE);
}