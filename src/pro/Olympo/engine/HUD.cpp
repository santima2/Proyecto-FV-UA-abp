//santi
#include "HUD.h"
#include <iostream>
#include "../core/subInterfaz/boton.h"

HUD::HUD(float screenWidth, float screenHeight) {
    vidas  = Juego::getInstance().getVidas();
    monedas = 0;

    if (!textBotones.loadFromFile("resources/MenuPrincipal/BotonesMenu.png")) {
        std::cerr << "Error cargando la imagen BotonesMenu.png";
        exit(0);
    }
    if (!texturaCoin.loadFromFile("resources/enemigos y monedas/coin_/coin_anim_strip_6.png")) {
        std::cerr << "Error cargando coin_anim_strip_6.png\n";
    }
    if (!font.loadFromFile("resources/Retro Pixel.otf")) {
    std::cerr << "Error cargando Retro Pixel.otf\n";
    }

    sf::IntRect rectCorazon(49, 291, 30, 26);
    sf::IntRect rectCorazonVacio(156, 291, 30, 26);

    const float escala     = 3.0f;
    const float separacion = 80.f;
    const float margenX    = 50.f;
    const float margenY    = 50.f;

    for (int i = 0; i < maxVidas; i++) {
        corazones[i].setTexture(textBotones);
        corazones[i].setTextureRect(i < vidas ? rectCorazon : rectCorazonVacio);
        corazones[i].setScale(escala, escala);
        corazones[i].setPosition(margenX + i * separacion, margenY);
    }

    // Coin icon (frame 0, 8x8 px, scaled 4x = 32x32)
    iconoMoneda.setTexture(texturaCoin);
    iconoMoneda.setTextureRect(sf::IntRect(0, 0, 8, 8));
    iconoMoneda.setScale(4.f, 4.f);
    iconoMoneda.setPosition(margenX, 165.f);

    // Coin counter text
    textoMonedas.setFont(font);
    textoMonedas.setString("x 0");
    textoMonedas.setCharacterSize(36);
    textoMonedas.setFillColor(sf::Color::White);
    textoMonedas.setOutlineColor(sf::Color::Black);
    textoMonedas.setOutlineThickness(2.f);
    textoMonedas.setPosition(margenX + 42.f, 168.f);

    botonPausa = Boton(textBotones,
        sf::IntRect(122, 53, 50, 50),
        sf::IntRect(179, 53, 50, 50),
        {screenWidth - 150.f, 100.f},
        {3.0f, 3.0f});
}

void HUD::draw(sf::RenderWindow& window) {
    for (int i = 0; i < maxVidas; i++) {
        window.draw(corazones[i]);
    }
    window.draw(iconoMoneda);
    window.draw(textoMonedas);
    botonPausa.draw(window);
}

void HUD::actualizarVidas(int vidasActuales) {
    vidas = vidasActuales;
    sf::IntRect rectCorazon(49, 291, 30, 26);
    sf::IntRect rectCorazonVacio(156, 291, 30, 26);

    for (int i = 0; i < maxVidas; i++) {
        corazones[i].setTextureRect(i < vidas ? rectCorazon : rectCorazonVacio);
    }
}

void HUD::actualizarMonedas(int monedasRecogidas) {
    monedas = monedasRecogidas;
    textoMonedas.setString("x " + std::to_string(monedas));
}

Boton& HUD::getBotonPausa() {
    return botonPausa;
}
