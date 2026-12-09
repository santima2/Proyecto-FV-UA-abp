#pragma once
#include <SFML/Graphics.hpp>

class EscenaState {
public:
    virtual ~EscenaState() = default;
    
    virtual void entrar() = 0;
    
    // Aquí irá la lógica (físicas, input)
    virtual void actualizarTick(float dt) = 0; 
    
    // Aquí irá el dibujado con interpolación
    virtual void dibujar(sf::RenderWindow& window, float percentTick) = 0; 
    
    virtual void salir() = 0;

    virtual void manejarEventos(sf::RenderWindow& window, const sf::Event& event) = 0;
};