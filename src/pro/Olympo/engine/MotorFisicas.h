#pragma once
#include <SFML/System/Vector2.hpp>

class MotorFisicas {
public:
    //Posición actual del personaje
    sf::Vector2f pos;
    sf::Vector2f vel;
    
    //Velocidad actual en los ejes X e Y
    float velX, velY;
    
    //Constantes físicas
    float GRAVEDAD = 1300.0f; // Píxeles por segundo al cuadrado
    const float FRICCION = 0.4f;  // Inercia: 1 = no frena, 0 = frena de golpe
    const float FRICCION_AIRE = 0.7f; // Fricción en el aire, menor que en el suelo
    const float ACELERACION_AIRE = 3000.0f;
    float VELOCIDAD_MOVIMIENTO = 200.0f; 
    const float FUERZA_SALTO = -380.0f; // Negativo porque en SFML la Y crece hacia abajo

    int saltosRestantes;
    bool teclaSaltoAnterior;

    MotorFisicas();
    
    void update(float dt, bool moverIzquierda, bool moverDerecha, bool saltar, bool enElSuelo);
};