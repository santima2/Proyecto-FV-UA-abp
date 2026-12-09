#include "Opciones.h"
#include "MenuPrincipal.h"
#include "Juego.h"

Opciones::Opciones(float width, float height, OpcionesOrigen origen) {
    anchoV = width;
    altoV = height;
    clickAnterior = false;
    this->origen = origen;
    volverSolicitado = false;
}

void Opciones::entrar() {
    clickAnterior = false;
    volverSolicitado = false;
    // 1. Cargar recursos (asegúrate de que textBotonesVolumen esté en Opciones.h)
    if (!textFondo.loadFromFile("resources/MenuPrincipal/Fondo.png")) {
        std::cerr << "Error cargando Fondo.png" << std::endl; exit(0);
    }
    if (!textBotones.loadFromFile("resources/MenuPrincipal/BotonesMenu.png")) {
        std::cerr << "Error cargando BotonesMenu.png" << std::endl; exit(0);
    }
    if (!textBotonesVolumen.loadFromFile("resources/MenuPrincipal/volumen.png")) {
        std::cerr << "Error: No se pudo encontrar volumen.png" << std::endl;
    }

    // 2. Configurar fondo
    spriteFondo.setTexture(textFondo);
    spriteFondo.setScale(anchoV / textFondo.getSize().x, altoV / textFondo.getSize().y);

    // 3. Configurar botón Volver
    btnVolver = Boton(textBotones, 
                      sf::IntRect(25, 105+132, 225, 44), 
                      sf::IntRect(265, 105+132, 225, 44), 
                      {anchoV / 2.f, 640.f}, 
                      {2.0f, 2.0f});

    // --- CORRECCION DE BOTONES DE VOLUMEN ---
    const float botonBaseW = 225.f;
    const float botonBaseH = 44.f;
    const float botonEscala = 2.0f;
    const float botonW = botonBaseW * botonEscala;
    const float botonH = botonBaseH * botonEscala;

    const sf::Vector2f escalaVol = {botonW / 600.f, botonH / 125.f};
    const float xCentro = anchoV / 2.f;
    const float yArriba = 440.f;
    const float separacionVertical = botonH + 20.f;

    // Bajar volumen (fila de arriba del sprite)
    btnSubirVol = Boton(textBotonesVolumen,
                        sf::IntRect(16, 409, 600, 125),   // Normal
                        sf::IntRect(644, 409, 600, 125),  // Pulsado
                        {xCentro, yArriba},
                        escalaVol);

    // Subir volumen (fila de abajo del sprite)
    btnBajarVol = Boton(textBotonesVolumen,
                        sf::IntRect(16, 633, 600, 125),   // Normal
                        sf::IntRect(644, 633, 600, 125),  // Pulsado
                        {xCentro, yArriba + separacionVertical},
                        escalaVol);
}

void Opciones::actualizarTick(float dt) {
    sf::RenderWindow& window = Juego::getInstance().getWindow();
    sf::Vector2i mousePosI = sf::Mouse::getPosition(window);
    sf::Vector2f mousePos(static_cast<float>(mousePosI.x), static_cast<float>(mousePosI.y));

    bool clickActual = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    int botonHover = checkClick(mousePos);

    if (clickActual && !clickAnterior) {
        if (botonHover != 0) presionarBoton(botonHover);
    }
    else if (!clickActual && clickAnterior) {
        liberarBoton();
        
        float vol = Juego::getInstance().getVolumen();
        if (botonHover == 1) { // Volver
            if (origen == OpcionesOrigen::MenuPrincipal) {
                Juego::getInstance().cambiarEscena(new MenuPrincipal(anchoV, altoV));
            } else {
                volverSolicitado = true;
            }
            return;
        }
        else if (botonHover == 2) { // Bajar Volumen
            Juego::getInstance().setVolumen(vol - 5.f);
            std::cout << "[Clic] Volumen bajado a: " << Juego::getInstance().getVolumen() << std::endl;
        }
        else if (botonHover == 3) { // Subir Volumen
            Juego::getInstance().setVolumen(vol + 5.f);
            std::cout << "[Clic] Volumen subido a: " << Juego::getInstance().getVolumen() << std::endl;
        }
    }
    clickAnterior = clickActual;
}

void Opciones::dibujar(sf::RenderWindow& window, float percentTick) {
    window.setView(window.getDefaultView()); // Restaurar cámara como en el menú
    window.draw(spriteFondo);
    btnVolver.draw(window);
    btnBajarVol.draw(window);
    btnSubirVol.draw(window);
}

int Opciones::checkClick(sf::Vector2f mousePos) {
    if (btnVolver.contienePunto(mousePos)) return 1;
    if (btnBajarVol.contienePunto(mousePos)) return 2;
    if (btnSubirVol.contienePunto(mousePos)) return 3;
    return 0;
}

void Opciones::presionarBoton(int boton) {
    if (boton == 1) btnVolver.presionar();
    if (boton == 2) btnBajarVol.presionar();
    if (boton == 3) btnSubirVol.presionar();
}

void Opciones::liberarBoton() {
    btnVolver.soltar();
    btnBajarVol.soltar();
    btnSubirVol.soltar();
}

void Opciones::manejarEventos(sf::RenderWindow& window, const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        float volActual = Juego::getInstance().getVolumen();
        
        if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::D) {
            Juego::getInstance().setVolumen(volActual + 5.f);
            std::cout << "Volumen: " << Juego::getInstance().getVolumen() << std::endl;
        }
        if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::A) {
            Juego::getInstance().setVolumen(volActual - 5.f);
            std::cout << "Volumen: " << Juego::getInstance().getVolumen() << std::endl;
        }
    }
}

void Opciones::salir() {
    // Limpieza si es necesaria
}

bool Opciones::quiereVolver() const {
    return volverSolicitado;
}

void Opciones::limpiarVolver() {
    volverSolicitado = false;
}