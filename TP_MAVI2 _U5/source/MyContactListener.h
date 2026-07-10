#pragma once
#include <box2d.h>
#include "Definitions.h"

class MyContactListener : public b2ContactListener {
public:
   
    bool activarLlamar = false;
    bool activarSubir = false;
    bool activarPuente = false;
    bool tocarPuerta = false;
    bool playerMuerto = false;

    void BeginContact(b2Contact* contact) override {
       
        b2Body* bodyA = contact->GetFixtureA()->GetBody();
        b2Body* bodyB = contact->GetFixtureB()->GetBody();

       
        BodyData* dataA = reinterpret_cast<BodyData*>(bodyA->GetUserData().pointer);
        BodyData* dataB = reinterpret_cast<BodyData*>(bodyB->GetUserData().pointer);

        
        if (!dataA || !dataB) return;

		// DETECCIÓN DEL SENSOR 1: LLAMAR EL ASCENSOR
        if ((dataA->tag == BodyTag::Player && dataB->tag == BodyTag::SensorLlamarAscensor) ||
            (dataA->tag == BodyTag::SensorLlamarAscensor && dataB->tag == BodyTag::Player)) {
            activarLlamar = true;
        }

        // DETECCIÓN DEL SENSOR 2: SUBIR EN ASCENSOR
        if ((dataA->tag == BodyTag::Player && dataB->tag == BodyTag::SensorSubirAscensor) ||
            (dataA->tag == BodyTag::SensorSubirAscensor && dataB->tag == BodyTag::Player)) {
            activarSubir = true;
        }

        // DETECCIÓN DEL SENSOR 3: BAJAR EL PUENTE
        if ((dataA->tag == BodyTag::Player && dataB->tag == BodyTag::SensorBajarPuente) ||
            (dataA->tag == BodyTag::SensorBajarPuente && dataB->tag == BodyTag::Player)) {
            activarPuente = true;
        }

        // DETECCIÓN DE COLISIÓN NORMAL: PUERTA RESET
        if ((dataA->tag == BodyTag::Player && dataB->tag == BodyTag::PuertaReset) ||
            (dataA->tag == BodyTag::PuertaReset && dataB->tag == BodyTag::Player)) {
            tocarPuerta = true;
        }

		// DETECCIÓN DE COLISIÓN NORMAL: PENDULO ENEMIGO
        if ((dataA->tag == BodyTag::Player && dataB->tag == BodyTag::PenduloEnemigo) ||
            (dataA->tag == BodyTag::PenduloEnemigo && dataB->tag == BodyTag::Player)) {
            playerMuerto = true;
        }
    }

    void EndContact(b2Contact* contact) override {
        b2Body* bodyA = contact->GetFixtureA()->GetBody();
        b2Body* bodyB = contact->GetFixtureB()->GetBody();

        BodyData* dataA = reinterpret_cast<BodyData*>(bodyA->GetUserData().pointer);
        BodyData* dataB = reinterpret_cast<BodyData*>(bodyB->GetUserData().pointer);

        if (!dataA || !dataB) return;

        // Cuando el jugador se separa de los sensores, apaga los interruptores
        if ((dataA->tag == BodyTag::Player && dataB->tag == BodyTag::SensorLlamarAscensor) ||
            (dataA->tag == BodyTag::SensorLlamarAscensor && dataB->tag == BodyTag::Player)) {
            activarLlamar = false;
        }

        if ((dataA->tag == BodyTag::Player && dataB->tag == BodyTag::SensorSubirAscensor) ||
            (dataA->tag == BodyTag::SensorSubirAscensor && dataB->tag == BodyTag::Player)) {
            activarSubir = false;
        }

        if ((dataA->tag == BodyTag::Player && dataB->tag == BodyTag::SensorBajarPuente) ||
            (dataA->tag == BodyTag::SensorBajarPuente && dataB->tag == BodyTag::Player)) {
            activarPuente = false;
        }

        
    }
};
