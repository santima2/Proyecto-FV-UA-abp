#pragma once

#include <SFML/Graphics.hpp>

class Personaje {
public:
    Personaje(const sf::Vector2f& tamanyo, const sf::Color& color);

    sf::RectangleShape& forma();
    sf::Vector2f& velocidad();
    const sf::Vector2f& velocidad() const;

    bool estaVivo() const;
    void establecerVivo(bool valor);

protected:
    sf::RectangleShape forma_;
    sf::Vector2f velocidad_;
    bool vivo_ = true;
};

class Proyectil {
public:
    Proyectil();

    sf::RectangleShape& forma();
    sf::Vector2f& velocidad();

    float& vida();

    bool vivo() const;
    void establecerVivo(bool valor);

private:
    sf::RectangleShape forma_;
    sf::Vector2f velocidad_;

    float vida_ = 2.f;
    bool vivo_ = true;
};

using Projectile = Proyectil;