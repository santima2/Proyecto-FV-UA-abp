#pragma once

#include "../entities/ObjetoMapa.h"

// Constantes de animación de la moneda (coin_anim_strip_6.png → 6 frames de 8x8 px)
namespace MonedaConfig {
    constexpr int   kFrames   = 6;
    constexpr int   kFrameW   = 8;
    constexpr int   kFrameH   = 8;
    constexpr float kFrameDt  = 0.12f;
    constexpr float kEscala   = 3.f;
}

class Moneda : public ObjetoMapa {
public:
    // La textura se pasa por referencia: su ciclo de vida es responsabilidad de World
    // (una sola textura compartida entre todas las monedas, sin copias)
    Moneda(const sf::Texture& textura, sf::Vector2f posicion);

    void actualizar(float dt) override;
    void dibujar(sf::RenderWindow& window) const override;
    sf::FloatRect getHitbox() const override;
    bool estaActivo() const override;
    void desactivar() override;

private:
    sf::Sprite sprite;
    bool       activo;
    float      timerAnim;
    int        frameAnim;
};
