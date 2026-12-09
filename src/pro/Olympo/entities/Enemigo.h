#pragma once

#include <SFML/Graphics.hpp>
#include "Personaje.h"

class Enemy : public Personaje {
public:
    Enemy();

    bool vivo() const;
    bool estaVivo() const;

    void establecerEstado(bool valor);
    void establecerVivo(bool valor);

    sf::RectangleShape& forma();
    sf::Vector2f& velocidad();
};