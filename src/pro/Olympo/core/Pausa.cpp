//santi
#include "Pausa.h"
#include "Jugando.h" // Para poder volver a la escena de juego desde el menú de pausa
#include "Juego.h"
#include "MenuPrincipal.h"
#include <iostream>


Pausa::Pausa(Jugando* jugandoPtr){
    estadoJugando = jugandoPtr;
    opcionesAbiertas = false;

    fondoOscuro.setSize(sf::Vector2f(1920.f, 1080.f));
    fondoOscuro.setFillColor(sf::Color(0, 0, 0, 150));

    if (!texturaBotones.loadFromFile("resources/MenuPrincipal/BotonesMenu.png")) {
        std::cerr << "Error cargando la imagen BotonesMenu.png";
        exit(0);
    }
    if (!texturaBotonesVolumen.loadFromFile("resources/MenuPrincipal/volumen.png")) {
        std::cerr << "Error: No se pudo encontrar volumen.png" << std::endl;
    }

    sf::IntRect rectContinuarNormal(0, 0, 200, 50);
    sf::IntRect rectContinuarPulsado(0, 50, 200, 50);

    btnContinuar = Boton(texturaBotones, sf::IntRect(25, 105+44,    225, 44), sf::IntRect(265, 105+44,    225, 44), {1920/2.f, 460.f}, {2.0f, 2.0f});
    btnOpciones  = Boton(texturaBotones, sf::IntRect(25, 105+88,    225, 42), sf::IntRect(265, 105+88,    225, 42), {1920/2.f, 560.f}, {2.0f, 2.0f});
    btnSalir     = Boton(texturaBotones, sf::IntRect(25, 105+132,   225, 44), sf::IntRect(265, 105+132,   225, 44), {1920/2.f, 660.f}, {2.0f, 2.0f});
    btnPausa     = Boton(texturaBotones, sf::IntRect(122, 53, 50, 50), sf::IntRect(179, 53, 50, 50), {1920.f - 150.f, 100.f}, {3.0f, 3.0f});


    sf::IntRect rectSalirNormal(0, 100, 200, 50);
    sf::IntRect rectSalirPulsado(0, 150, 200, 50);

    btnVolverOpciones = Boton(texturaBotones,
        sf::IntRect(25, 105+132, 225, 44),
        sf::IntRect(265, 105+132, 225, 44),
        {1920.f / 2.f, 660.f},
        {2.0f, 2.0f});

    const float botonBaseW = 225.f;
    const float botonBaseH = 44.f;
    const float botonEscala = 2.0f;
    const float botonW = botonBaseW * botonEscala;
    const float botonH = botonBaseH * botonEscala;

    const sf::Vector2f escalaVol = {botonW / 600.f, botonH / 125.f};
    const float xCentro = 1920.f / 2.f;
    const float yArriba = 440.f;
    const float separacionVertical = botonH + 20.f;

    btnSubirVol = Boton(texturaBotonesVolumen,
        sf::IntRect(16, 409, 600, 125),
        sf::IntRect(644, 409, 600, 125),
        {xCentro, yArriba},
        escalaVol);

    btnBajarVol = Boton(texturaBotonesVolumen,
        sf::IntRect(16, 633, 600, 125),
        sf::IntRect(644, 633, 600, 125),
        {xCentro, yArriba + separacionVertical},
        escalaVol);
}

void Pausa::entrar() {
    std::cout << "Entrando al menú de pausa...\n";
}

void Pausa::actualizarTick(float dt) {
    // No hay lógica de juego que actualizar en el menú de pausa
}

void Pausa::manejarEventos(sf::RenderWindow& window, const sf::Event& event) {

    if (opcionesAbiertas) {
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window), window.getDefaultView());

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            if (btnVolverOpciones.contienePunto(mousePos)) {
                btnVolverOpciones.presionar();
            }
            if (btnBajarVol.contienePunto(mousePos)) {
                btnBajarVol.presionar();
            }
            if (btnSubirVol.contienePunto(mousePos)) {
                btnSubirVol.presionar();
            }
        }

        if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
            if (btnVolverOpciones.contienePunto(mousePos)) {
                opcionesAbiertas = false;
            }
            if (btnBajarVol.contienePunto(mousePos)) {
                float vol = Juego::getInstance().getVolumen();
                Juego::getInstance().setVolumen(vol - 5.f);
            }
            if (btnSubirVol.contienePunto(mousePos)) {
                float vol = Juego::getInstance().getVolumen();
                Juego::getInstance().setVolumen(vol + 5.f);
            }

            btnVolverOpciones.soltar();
            btnBajarVol.soltar();
            btnSubirVol.soltar();
        }
        return;
    }

    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window), window.getDefaultView());

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        if (btnContinuar.contienePunto(mousePos)) {
            btnContinuar.presionar();
        }
        if (btnSalir.contienePunto(mousePos)) {
            btnSalir.presionar();
        }
        if (btnOpciones.contienePunto(mousePos)) {
            btnOpciones.presionar();
        }
        if (btnPausa.contienePunto(mousePos)) {
            btnPausa.presionar();
        }
    }

    if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        // Ejecutar acción si se soltó el botón sobre el botón Continuar
        if (btnContinuar.contienePunto(mousePos)) {
            std::cout << "Accion: Continuar Juego\n";
            // Aquí llamarías al motor para volver al estado "Jugando"
            if (estadoJugando != nullptr) {
                estadoJugando->reanudarJuego(); 
            }
        }
        if (btnPausa.contienePunto(mousePos)) {
            std::cout << "Accion: Reanudar Juego (boton pausa)\n";
            if (estadoJugando != nullptr) {
                estadoJugando->reanudarJuego();
            }
        }
        if (btnOpciones.contienePunto(mousePos)) {
            std::cout << "Accion: Ir a Opciones\n";
            opcionesAbiertas = true;
        }
        // Ejecutar acción si se soltó el botón sobre el botón Salir
        if (btnSalir.contienePunto(mousePos)) {
            std::cout << "Accion: Salir al Menu Principal\n";
            // Aquí llamarías al motor para cambiar a "MenuPrincipal"
            Juego::getInstance().cambiarEscena(new MenuPrincipal(1920.f, 1080.f));
        }

        // Devolver a su estado normal
        btnContinuar.soltar();
        btnOpciones.soltar();
        btnSalir.soltar();
        btnPausa.soltar();
    }
}


void Pausa::dibujar(sf::RenderWindow& window, float percentTick) {
    window.draw(fondoOscuro);
    if (opcionesAbiertas) {
        btnSubirVol.draw(window);
        btnBajarVol.draw(window);
        btnVolverOpciones.draw(window);
        return;
    }
    btnContinuar.draw(window);
    btnOpciones.draw(window);
    btnSalir.draw(window);
    btnPausa.draw(window);
}

void Pausa::salir() {
    std::cout << "Saliendo del menú de pausa...\n";
    // Liberar recursos o limpiar punteros si fuera necesario
}