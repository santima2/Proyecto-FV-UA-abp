#pragma once

#include <SFML/Graphics.hpp>

class ColisionMapa;

namespace ColisionesSimples {

// Detecta si el sprite está sobre una plataforma verificando múltiples puntos en la base
bool estaEnSuelo(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia = 3.0f);

// Detecta pared a la izquierda
bool hayParedIzquierda(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia = 2.0f);

// Detecta pared a la derecha
bool hayParedDerecha(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia = 2.0f);

// Detecta pared a cualquier lado
bool estaEnPared(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia = 2.0f);

// Detecta pared escalable a la izquierda
bool hayParedEscalableIzquierda(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia = 2.0f);

// Detecta pared escalable a la derecha
bool hayParedEscalableDerecha(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia = 2.0f);

// Detecta pared escalable a cualquier lado
bool estaEnParedEscalable(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia = 2.0f);

// Ajusta desplazamiento horizontal de forma segura
float ajustarDesplazamientoX(const sf::Sprite& sprite, const ColisionMapa& colisiones, float desplazamientoX);

// Ajusta desplazamiento vertical de forma segura
float ajustarDesplazamientoY(const sf::Sprite& sprite, const ColisionMapa& colisiones, float desplazamientoY);

}
