#pragma once

#include "../entities/ObjetoMapa.h"

// Constantes del néctar/poción (health_potion.png → 8x10 px, sin animación)
namespace NectarConfig {
    constexpr float kEscala = 3.f;
}

class Nectar : public ObjetoMapa {
public:
    Nectar(const sf::Texture& textura, sf::Vector2f posicion);

    void actualizar(float dt) override;
    void dibujar(sf::RenderWindow& window) const override;
    sf::FloatRect getHitbox() const override;
    bool estaActivo() const override;
    void desactivar() override;

private:
    sf::Sprite sprite;
    bool       activo;
};
