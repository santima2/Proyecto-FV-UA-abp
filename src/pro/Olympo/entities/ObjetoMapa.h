#pragma once

#include <SFML/Graphics.hpp>

// Interfaz base para todos los objetos recogibles/interactuables del mapa.
// Cualquier objeto nuevo (moneda, néctar, rayo, etc.) debe heredar de esta clase.
class ObjetoMapa {
public:
    virtual ~ObjetoMapa() = default;

    // Lógica de actualización (animaciones, timers, etc.)
    virtual void actualizar(float dt) = 0;

    // Dibujado en pantalla
    virtual void dibujar(sf::RenderWindow& window) const = 0;

    // Hitbox para detección de colisiones con el jugador
    virtual sf::FloatRect getHitbox() const = 0;

    // Indica si el objeto sigue activo (no ha sido recogido/destruido)
    virtual bool estaActivo() const = 0;

    // Desactiva el objeto (al ser recogido por el jugador)
    virtual void desactivar() = 0;
};