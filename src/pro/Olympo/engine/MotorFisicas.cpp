#include "MotorFisicas.h"
#include <iostream>

MotorFisicas::MotorFisicas() {
    pos = sf::Vector2f(320.0f, 240.0f);
    vel = sf::Vector2f(0.0f, 0.0f);
    saltosRestantes = 2;
    teclaSaltoAnterior = false;
}

void MotorFisicas::update(float dt, bool moverIzquierda, bool moverDerecha, bool saltar, bool enElSuelo) {
    // 1. MOVIMIENTO HORIZONTAL
    if(enElSuelo) {
        if (moverIzquierda) {
            vel.x = -VELOCIDAD_MOVIMIENTO;
        } else if (moverDerecha) {
            vel.x = VELOCIDAD_MOVIMIENTO;
        } else {
            vel.x *= FRICCION; // Reducir velocidad suavemente
            if(vel.x < 1.0f && vel.x > -1.0f) vel.x = 0.0f; 
        }
    } else {
        if (moverIzquierda) {
            vel.x -= ACELERACION_AIRE * dt;
        } else if (moverDerecha) {
            vel.x += ACELERACION_AIRE * dt;
        } else {
            vel.x *= FRICCION_AIRE; 
        }

        if (vel.x > VELOCIDAD_MOVIMIENTO) vel.x = VELOCIDAD_MOVIMIENTO;
        if (vel.x < -VELOCIDAD_MOVIMIENTO) vel.x = -VELOCIDAD_MOVIMIENTO;
    }

    // 2. GRAVEDAD
    vel.y += GRAVEDAD * dt;
    
    // Evitar romper la barrera del sonido al caer
    float MAX_CAIDA = 800.0f; 
    if (vel.y > MAX_CAIDA) vel.y = MAX_CAIDA;

    // 3. LÓGICA DE SUELO Y SALTO
    if(enElSuelo) {
        saltosRestantes = 2; // Recargamos los saltos
    }
    
    bool pulsacionNueva = (saltar && !teclaSaltoAnterior);
    if(pulsacionNueva && saltosRestantes > 0) {
        vel.y = FUERZA_SALTO;
        saltosRestantes--;
    }
    teclaSaltoAnterior = saltar;

    // 4. ACTUALIZAR POSICIÓN TEÓRICA
    // Las físicas proponen esta posición. El Jugador luego decidirá si es válida.
    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
}