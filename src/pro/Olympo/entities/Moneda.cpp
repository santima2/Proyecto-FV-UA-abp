#include "Moneda.h"

Moneda::Moneda(const sf::Texture& textura, sf::Vector2f posicion)
    : activo(true)
    , timerAnim(0.f)
    , frameAnim(0)
{
    sprite.setTexture(textura);
    sprite.setTextureRect(sf::IntRect(0, 0, MonedaConfig::kFrameW, MonedaConfig::kFrameH));
    sprite.setScale(MonedaConfig::kEscala, MonedaConfig::kEscala);
    sprite.setPosition(posicion);
}

void Moneda::actualizar(float dt) {
    if (!activo) return;

    timerAnim += dt;
    if (timerAnim >= MonedaConfig::kFrameDt) {
        timerAnim -= MonedaConfig::kFrameDt;
        frameAnim = (frameAnim + 1) % MonedaConfig::kFrames;
    }

    int fx = frameAnim * MonedaConfig::kFrameW;
    sprite.setTextureRect(sf::IntRect(fx, 0, MonedaConfig::kFrameW, MonedaConfig::kFrameH));
}

void Moneda::dibujar(sf::RenderWindow& window) const {
    if (activo) {
        window.draw(sprite);
    }
}

sf::FloatRect Moneda::getHitbox() const {
    return sprite.getGlobalBounds();
}

bool Moneda::estaActivo() const {
    return activo;
}

void Moneda::desactivar() {
    activo = false;
}
