#include "Nectar.h"

Nectar::Nectar(const sf::Texture& textura, sf::Vector2f posicion)
    : activo(true)
{
    sprite.setTexture(textura);
    sprite.setScale(NectarConfig::kEscala, NectarConfig::kEscala);
    sprite.setPosition(posicion);
}

void Nectar::actualizar(float /*dt*/) {
    // Sin animación por ahora; se puede añadir en el futuro
}

void Nectar::dibujar(sf::RenderWindow& window) const {
    if (activo) {
        window.draw(sprite);
    }
}

sf::FloatRect Nectar::getHitbox() const {
    return sprite.getGlobalBounds();
}

bool Nectar::estaActivo() const {
    return activo;
}

void Nectar::desactivar() {
    activo = false;
}
