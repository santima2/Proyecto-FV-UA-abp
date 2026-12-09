#pragma once
#include "EscenaState.h"
#include "World.h"
#include "../engine/HUD.h"
#include <set>
#include <memory>

class Pausa;

class Jugando : public EscenaState {
public:
    explicit Jugando(const std::string& rutaNivel = "resources/nivel 1/nivel1.tmx");
    ~Jugando() override = default;

    void entrar() override;
    void actualizarTick(float dt) override;
    void dibujar(sf::RenderWindow& window, float percentTick) override;
    void salir() override;

    // Para hacer clics en pausa
    void manejarEventos(sf::RenderWindow& window, const sf::Event& event) override;

    void reanudarJuego();

private:
    std::unique_ptr<World> mundo; // Mundo que contiene todo
    std::unique_ptr<HUD> hud;     // HUD del juego
    std::unique_ptr<Pausa> menuPausa; // Menú de pausa

    bool pausado = false;
    std::string rutaNivelActivo;
    bool modoBoss = false;
    sf::FloatRect zonaBossGuardada;
    float cyBoss = 0.f;          // Y fijo de la cámara boss
    float cyBossOffset = 0.35f;   // factor leído de Tiled

    sf::Text textoMuerte;
    sf::Text textoNPC;
    sf::Text textoBotonDialogoNPC;
    sf::Font fuente;
    bool mostrarDialogoMuerte = false;
    float temporizadorDialogo = 0.f;

    std::string dialogoNPCCompleto;
    std::vector<std::string> dialogoNPCPartes;
    std::size_t dialogoNPCIndice = 0;
    bool dialogoNPCOculto = false;
    std::set<std::string> dialogosCompletados;
    sf::RectangleShape cuadroDialogoNPC;
    sf::RectangleShape nombreBoxNPC;
    sf::RectangleShape marcoRetratoNPC;
    sf::RectangleShape botonDialogoNPC;
    sf::Text textoNombreNPC;
    sf::Texture texturaRetratoNPC;
    sf::Sprite spriteRetratoNPC;
    std::string rutaRetratoNPC;
    std::string nombreNPCActual;
    bool retratoNPCVisible = false;

    std::vector<std::string> frasesMuerte = {
        "Eso es todo lo que tienes?",
        "Ten mas cuidado, mortal!",
        "El Olimpo espera algo mejor de ti...",
        "Concentrate! Casi no lo contamos.",
        "Acaso te has rendido?",
        "Por el Rayo de Zeus, levantate!",
        "Asi piensas entregar el mensaje de Hermes?",
        "Las Sandalias de Hermes no saltan solas, muevete!",
        "Hades debe estar riendose de nosotros ahora mismo...",
        "Usa el Mazo de Olivo! No dejes que se acerquen.",
        "El Nectar de los Dioses no te salvara si sigues asi.",
        "Las Puertas de Oro estan cada vez mas lejos...",
        "Es este el poder del hijo de Zeus? Demuestralo.",
        "Cuidado! El camino al Olimpo no perdona errores.",
        "Si caemos aqui, el mensaje nunca llegara a mi padre.",
        "Ajusta esas sandalias y vuelve a intentarlo!",
        "Los Guardianes Antiguos te aplastaran si no te centras."
    };
};
