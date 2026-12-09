#pragma once
#include <SFML/Graphics.hpp>
#include "EscenaState.h"
#include<SFML/Audio.hpp>

#include <string>

class Juego {
private:
    static Juego* instancia;
    sf::RenderWindow window;
    sf::Music musicaFondo;
    std::string rutaMusicaActual;
    float volumenGlobal = 50.f;
    EscenaState* escenaActual;
    EscenaState* escenaPendiente = nullptr;

    // Variables de control de tiempo globales
    sf::Clock clock;
    const float dt = 1000.0f / 15.0f; 
    float accumulator = 0.0f;


    int vidasJugador = 3; // Variable para controlar las vidas del jugador

    Juego(); 

    void cargarPreferenciasAudio();
    void guardarPreferenciasAudio() const;

public:
    Juego(const Juego&) = delete;
    Juego& operator=(const Juego&) = delete;

    static Juego& getInstance();

    void run();
    void cambiarEscena(EscenaState* nuevaEscena);
    void aplicarEscenaPendiente();
    
    // Getter temporal para que las escenas puedan ver la ventana
    sf::RenderWindow& getWindow() { return window; }

    void cargarMusica(const std::string& ruta);
    void setVolumen(float vol);
    float getVolumen() const { return volumenGlobal; }
    void detenerMusica(); 

    int getVidas() const { return vidasJugador; }

    void resetVidas(int v) { vidasJugador = v; }
    void restarVida();
    void setVidasInfinitas(bool v) { vidasInfinitas = v; }
    bool getVidasInfinitas() const { return vidasInfinitas; }
    
private:
    bool vidasInfinitas = false; // default: normal lives
};