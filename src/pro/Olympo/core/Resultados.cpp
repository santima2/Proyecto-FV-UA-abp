#include "Resultados.h"
#include "Juego.h"
#include "MenuPrincipal.h"
#include "Jugando.h"
#include "PantallaFinal.h"
#include <iostream>

Resultados::Resultados(float width, float height, int puntos, const std::string& nivelAnterior) {
    anchoV = width;
    altoV = height;
    puntuacion = puntos;
    nivelPrevio = nivelAnterior;
}

Resultados::~Resultados() {
    salir();
}

void Resultados::entrar(){
    if (!textBotones.loadFromFile("resources/MenuPrincipal/BotonesMenu.png")) {
        std::cerr << "Error cargando la imagen BotonesMenu.png\n";
        exit(0);
    }

    int vidas= Juego::getInstance().getVidas();

    if(vidas == 0){
        if (!textFondoRes.loadFromFile("resources/resultados/muerte.png")) { 
            std::cerr << "Error al cargar la imagen muerte.png\n";
        }
    }
    else{
        if (!textFondoRes.loadFromFile("resources/resultados/NivelSuperado.png")) { 
            std::cerr << "Error al cargar la imagen NivelSuperado.png\n";
        }
        
        if (font.loadFromFile("resources/Salmon Typewriter 9 Regular.ttf")) {
            textoPuntuacion.setFont(font);
            textoPuntuacion.setCharacterSize(60);
            textoPuntuacion.setFillColor(sf::Color::White);
            textoPuntuacion.setOutlineColor(sf::Color::Black);
            textoPuntuacion.setOutlineThickness(3.0f);
            textoPuntuacion.setString("PUNTUACION: " + std::to_string(puntuacion));
            
            sf::FloatRect bounds = textoPuntuacion.getLocalBounds();
            textoPuntuacion.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
            textoPuntuacion.setPosition(anchoV / 2.f, altoV / 2.f + 100.f);
        }
    }

    sprGameOver.setTexture(textFondoRes);
    sprGameOver.setScale(
        anchoV / static_cast<float>(textFondoRes.getSize().x), 
        altoV / static_cast<float>(textFondoRes.getSize().y)
    );    

    btnContinuar = Boton(textBotones, sf::IntRect(25, 105+44, 225, 44), sf::IntRect(265, 105+44, 225, 44), {1920/2.f, 580.f + 200.f}, {2.0f, 2.0f});
    btnSalir = Boton(textBotones, sf::IntRect(25, 105+132, 225, 44), sf::IntRect(265, 105+132, 225, 44), {1920/2.f, 580.f + 300.f}, {2.0f, 2.0f});

    Juego::getInstance().detenerMusica();
    if (vidas > 0) {
        Juego::getInstance().cargarMusica("resources/resultados/musica_victoria.mp3");
    } else {
        Juego::getInstance().cargarMusica("resources/resultados/musica_gameover.mp3");
    }
}

void Resultados::actualizarTick(float dt) {
}

void Resultados::dibujar(sf::RenderWindow& window, float percentTick) {
    // 3. VISTA FIJA
    // Creamos una cámara estática de 1920x1080 para que la interfaz nunca se recorte 
    // independientemente del tamaño de la ventana.
    sf::View viewUI(sf::FloatRect(0.f, 0.f, 1920.f, 1080.f)); 
    window.setView(viewUI); 
    
    window.draw(sprGameOver);
    
    int vidas = Juego::getInstance().getVidas();
    if (vidas > 0) {
        window.draw(textoPuntuacion);
        btnContinuar.draw(window);
    }
    
    btnSalir.draw(window); 
}

void Resultados::manejarEventos(sf::RenderWindow& window, const sf::Event& event) {
    if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        
        // 4. MAPEO DEL RATÓN
        // Calculamos dónde hace clic el ratón basándonos en la misma vista fija
        sf::View viewUI(sf::FloatRect(0.f, 0.f, 1920.f, 1080.f));
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window), viewUI);
        
        int vidas = Juego::getInstance().getVidas();
        if (vidas > 0 && btnContinuar.contienePunto(mousePos)) {
            // Aceptamos variantes con o sin espacio: "nivel 2" / "nivel2", "nivel 3" / "nivel3"
            std::string np = nivelPrevio;
            if (np.find("nivel 3") != std::string::npos || np.find("nivel3") != std::string::npos) {
                // Último nivel superado → pantalla final
                Juego::getInstance().cambiarEscena(new PantallaFinal(1920.f, 1080.f));
            } else if (np.find("nivel 2") != std::string::npos || np.find("nivel2") != std::string::npos) {
                Juego::getInstance().cambiarEscena(new Jugando("resources/nivel3/nivel3.tmx"));
            } else {
                // Por defecto, pasar a nivel 2
                Juego::getInstance().cambiarEscena(new Jugando("resources/nivel 2/nivel2.tmx"));
            }
        } else if (btnSalir.contienePunto(mousePos)) {
            Juego::getInstance().resetVidas(3);
            Juego::getInstance().cambiarEscena(new MenuPrincipal(1920.f, 1080.f)); 
        }
    }
}

void Resultados::salir() {
}