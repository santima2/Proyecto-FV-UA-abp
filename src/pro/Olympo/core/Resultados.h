#pragma once
#include "EscenaState.h"
#include <SFML/Graphics.hpp>
#include "subInterfaz/boton.h" 
#include <string>

class Resultados : public EscenaState {
private:
    sf::Texture textFondoRes,textBotones;
    sf::Sprite sprGameOver;
    Boton btnSalir;
    Boton btnContinuar;

    float anchoV;
    float altoV;
    int puntuacion;
    std::string nivelPrevio; // ruta del nivel jugado
    sf::Font font;
    sf::Text textoPuntuacion;

public:
    // 'nivelAnterior' puede estar vacío
    Resultados(float width, float height, int puntos = 0, const std::string& nivelAnterior = "");
    ~Resultados() override;

    void entrar() override;
    void actualizarTick(float dt) override;
    void dibujar(sf::RenderWindow& window, float percentTick) override;
    void manejarEventos(sf::RenderWindow& window, const sf::Event& event) override;
    void salir() override;

};