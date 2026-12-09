#pragma once
#include "EscenaState.h"
#include "subInterfaz/boton.h"
#include <SFML/Graphics.hpp>

class PantallaFinal : public EscenaState {
public:
    PantallaFinal(float width, float height);
    ~PantallaFinal() override = default;

    void entrar()   override;
    void actualizarTick(float dt) override;
    void dibujar(sf::RenderWindow& window, float percentTick) override;
    void manejarEventos(sf::RenderWindow& window, const sf::Event& event) override;
    void salir()    override;

private:
    float anchoV;
    float altoV;
    sf::Texture texFondo;
    sf::Sprite  spriteFondo;
    sf::Texture texBotones;
    Boton       btnSalir;
};
