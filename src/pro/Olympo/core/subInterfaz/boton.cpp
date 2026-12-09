#include "boton.h"
#include <iostream>

sf::SoundBuffer Boton::bufferGlobal;
bool Boton::bufferCargado = false;

Boton::Boton(sf::Texture& textura,sf::IntRect rectNormal, sf::IntRect rectPulsado, sf::Vector2f posicion, sf::Vector2f escala) : rectNormal(rectNormal), rectPulsado(rectPulsado){
    
    sprite.setTexture(textura);
    sprite.setTextureRect(rectNormal);

    sprite.setOrigin(rectNormal.width / 2.f, rectNormal.height / 2.f);
    sprite.setScale(escala);
    sprite.setPosition(posicion);

    if (!bufferCargado) {
        if (bufferGlobal.loadFromFile("resources/MenuPrincipal/sonidoBoton.mp3")) {
            bufferCargado = true;
        } else {
            std::cerr << "Error: No se pudo cargar sonidoBoton.mp3 desde la clase Boton" << std::endl;
        }
    }
    
    // Asignar el buffer al objeto sonido de este botón específico
    if (bufferCargado) {
        sonido.setBuffer(bufferGlobal);
    }

}

void Boton::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

bool Boton::contienePunto(sf::Vector2f punto) {
    return sprite.getGlobalBounds().contains(punto);
}

void Boton::presionar() {
    sprite.setTextureRect(rectPulsado);

    sprite.setOrigin(rectPulsado.width / 2.f, rectPulsado.height / 2.f);

    if (bufferCargado) {
        sonido.play();
    }
}

void Boton::soltar() {
    sprite.setTextureRect(rectNormal);
    sprite.setOrigin(rectNormal.width / 2.f, rectNormal.height / 2.f);

}