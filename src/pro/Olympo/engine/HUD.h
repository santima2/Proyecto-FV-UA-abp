//santi
#ifndef HUD_H
#define HUD_H

#include <SFML/Graphics.hpp>
#include "../core/subInterfaz/boton.h"
#include "../core/Juego.h"

class HUD {
public:
    HUD(float screenWidth, float screenHeight);
    void draw(sf::RenderWindow& window);
    void actualizarVidas(int vidasActuales);
    void actualizarMonedas(int monedasRecogidas);
    Boton& getBotonPausa();

private:
    sf::Texture textBotones;
    sf::Texture texturaCoin;
    sf::Font    font;
    sf::Sprite  corazones[5];
    sf::Sprite  iconoMoneda;
    sf::Text    textoMonedas;
    int  vidas;
    int  maxVidas = 5;
    int  monedas;
    Boton botonPausa;
};

#endif
