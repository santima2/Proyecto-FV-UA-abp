#include "PantallaFinal.h"
#include "Juego.h"
#include "MenuPrincipal.h"
#include <iostream>

PantallaFinal::PantallaFinal(float width, float height)
    : anchoV(width), altoV(height) {}

void PantallaFinal::entrar() {
    if (!texFondo.loadFromFile("resources/resultados/final_olimpo.png")) {
        std::cerr << "Error cargando final_olimpo.png\n";
    }
    spriteFondo.setTexture(texFondo);
    spriteFondo.setScale(
        anchoV / static_cast<float>(texFondo.getSize().x),
        altoV  / static_cast<float>(texFondo.getSize().y)
    );

    if (!texBotones.loadFromFile("resources/MenuPrincipal/BotonesMenu.png")) {
        std::cerr << "Error cargando BotonesMenu.png\n";
    }

    // Botón salir: centrado debajo del recuadro de texto
    btnSalir = Boton(texBotones,
        sf::IntRect(25, 105 + 132, 225, 44),
        sf::IntRect(265, 105 + 132, 225, 44),
        {anchoV - 300.f, 120.f},
        {2.0f, 2.0f});

    Juego::getInstance().detenerMusica();
    // Reproducir música de juego completado
    Juego::getInstance().cargarMusica("resources/resultados/juego_completado.mp3");
}

void PantallaFinal::actualizarTick(float dt) {
    (void)dt;
}

void PantallaFinal::dibujar(sf::RenderWindow& window, float percentTick) {
    (void)percentTick;
    sf::View viewUI(sf::FloatRect(0.f, 0.f, anchoV, altoV));
    window.setView(viewUI);
    window.draw(spriteFondo);
    btnSalir.draw(window);
}

void PantallaFinal::manejarEventos(sf::RenderWindow& window, const sf::Event& event) {
    if (event.type == sf::Event::MouseButtonReleased &&
        event.mouseButton.button == sf::Mouse::Left) {
        sf::View viewUI(sf::FloatRect(0.f, 0.f, anchoV, altoV));
        sf::Vector2f mousePos = window.mapPixelToCoords(
            sf::Mouse::getPosition(window), viewUI);
        if (btnSalir.contienePunto(mousePos)) {
            Juego::getInstance().resetVidas(3);
            Juego::getInstance().cambiarEscena(new MenuPrincipal(1920.f, 1080.f));
        }
    }
}

void PantallaFinal::salir() {}
