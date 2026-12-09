//santi
#ifndef MENU_PRINCIPAL_H
#define MENU_PRINCIPAL_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "subInterfaz/boton.h"

#include "EscenaState.h"

class MenuPrincipal: public EscenaState {
public:
    // Recibe el tamaño de la ventana para ajustar el escalado
    MenuPrincipal(float width, float height);

    void entrar() override;
    void actualizarTick(float dt) override;
    void dibujar(sf::RenderWindow& window, float percentTick) override;
    void salir() override;

    void manejarEventos(sf::RenderWindow& window, const sf::Event& event) override;


private:
    //Metodos anteriores de heredar en privado
    int checkClick(sf::Vector2f mousePos);
    void presionarBoton(int boton);
    void liberarBoton();


    sf::Texture textFondo, textLogo, textBotones;
    sf::Sprite spriteFondo, spriteLogo;
    Boton btnNuevaPartida;
    Boton btnOpciones;
    Boton btnSalir;

    sf::Music musicaFondo;

    float anchoV;
    float altoV;
    bool clickAnterior;
};

#endif