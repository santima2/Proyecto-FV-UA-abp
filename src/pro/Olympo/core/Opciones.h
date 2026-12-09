#ifndef OPCIONES_H
#define OPCIONES_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include "EscenaState.h"
#include "subInterfaz/boton.h"

enum class OpcionesOrigen {
    MenuPrincipal,
    Pausa
};

class Opciones : public EscenaState {
public:
    // Recibe dimensiones para mantener consistencia con MenuPrincipal
    Opciones(float width, float height, OpcionesOrigen origen = OpcionesOrigen::MenuPrincipal);

    void entrar() override;
    void actualizarTick(float dt) override;
    void dibujar(sf::RenderWindow& window, float percentTick) override;
    void salir() override;
    void manejarEventos(sf::RenderWindow& window, const sf::Event& event) override;

    bool quiereVolver() const;
    void limpiarVolver();

private:
    // Métodos privados para gestión de botones (igual que en MenuPrincipal)
    int checkClick(sf::Vector2f mousePos);
    void presionarBoton(int boton);
    void liberarBoton();

    sf::Texture textFondo, textBotones, textBotonesVolumen;
    sf::Sprite spriteFondo;
    Boton btnVolver;
    Boton btnSubirVol;
    Boton btnBajarVol;

    float anchoV;
    float altoV;
    bool clickAnterior;

    float volumenActual;
    sf::Text textoVolumen;

    OpcionesOrigen origen;
    bool volverSolicitado = false;

    void actualizarTextoVolumen();
};

#endif