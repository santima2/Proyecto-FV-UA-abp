#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Proyectil {
public:
    // Constructor: x, y posición inicial | direccion: 1 (derecha) o -1 (izquierda)
    Proyectil(float x, float y, int direccion);
    
    // Actualizar posición, tiempo de vida y animación
    void update(float dt);
    
    // Renderizar el proyectil
    void render(sf::RenderWindow& window);
    
    // Obtener estado
    bool estaVivo() const;
    
    // Getters
    sf::Vector2f getPosicion() const;
    sf::FloatRect getHitbox() const;

private:
    sf::Vector2f posicion;
    float velocidadX;
    float tiempoDeVida;
    const float TIEMPO_VIDA_INICIAL = 1.5f;
    const float VELOCIDAD_BASE = 800.0f;
    
    // -- NUEVAS VARIABLES PARA ANIMACIÓN --
    sf::Sprite sprite;
    float tiempoAnimacion;
    int frameActual;
    const float TIEMPO_POR_FRAME = 0.05f; // Cambia este valor para que el rayo sea más rápido o más lento
    
    // Texturas compartidas entre todos los proyectiles para no saturar la memoria
    static std::vector<sf::Texture> texturasRayo;
    static bool texturasCargadas;
};