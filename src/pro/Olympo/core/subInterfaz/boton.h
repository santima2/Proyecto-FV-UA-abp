#ifndef BOTON_H
#define BOTON_H

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

class Boton {
public:
    Boton(sf::Texture& textura, 
        sf::IntRect rectNormal, 
        sf::IntRect rectPulsado,
        sf::Vector2f posicion,
        sf::Vector2f escala = {1.5f, 1.5f});
        
    Boton()=default;

    void draw(sf::RenderWindow& window);
    bool contienePunto(sf::Vector2f punto);
    void presionar();
    void soltar();

private:
    sf::Sprite sprite;
    sf::IntRect rectNormal;
    sf::IntRect rectPulsado;

    sf::Sound sonido;
    static sf::SoundBuffer bufferGlobal; // Estático para que solo se cargue una vez en memoria
    static bool bufferCargado;
};

#endif