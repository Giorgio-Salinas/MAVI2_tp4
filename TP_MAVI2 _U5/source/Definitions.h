#pragma once


enum class GameState {
	Waiting,       // Pantalla de instrucciones esperando que el usuario presione ENTER
	Running,       // El juego está en ejecución normal 
	EventDetected, // Se detectó un sensor activo
	Dead,          // El personaje colisionó con un enemigo (pendulo)
	Finished       // El personaje tocó la puerta de reset
};

// Etiquetas de colisión para el UserData de Box2D
enum class BodyTag {
	Unknown,
	Player,
	SensorLlamarAscensor,
	SensorSubirAscensor,
	SensorBajarPuente,
	PuertaReset,
	PenduloEnemigo
};

struct BodyData {
	BodyTag tag;
};
