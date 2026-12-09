//santi
#pragma once
#include "EscenaState.h"
#include "subInterfaz/boton.h"
#include <SFML/Graphics.hpp>

class Jugando;

class Pausa : public EscenaState {
    public:
        Pausa(Jugando* jugandoPtr);
        ~Pausa() override = default;
        void entrar() override;
        void actualizarTick(float dt) override;
        void dibujar(sf::RenderWindow& window, float percentTick) override;
        void salir() override;

        void manejarEventos(sf::RenderWindow& window, const sf::Event& event);
    
    private:
        Jugando* estadoJugando; // Puntero a la escena de juego para poder volver a ella

        sf::RectangleShape fondoOscuro;
        sf::Texture texturaBotones;
        sf::Texture texturaBotonesVolumen;
        
        Boton btnContinuar;
        Boton btnOpciones;
        Boton btnSalir;
        Boton btnPausa;

        bool opcionesAbiertas;

        Boton btnVolverOpciones;
        Boton btnSubirVol;
        Boton btnBajarVol;


};