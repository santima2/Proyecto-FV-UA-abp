#ifndef BOSS_H
#define BOSS_H

#include <SFML/Graphics.hpp>
#include "../engine/MotorFisicas.h"
#include "../engine/ColisionMapa.h"
// Si usas una clase Animacion como en Jugador, inclúyela aquí

enum class EstadoBoss {
    Idle,
    Caminando,
    AtacandoMelee,
    AtacandoSecundario,
    LanzandoBomba,
    RecibiendoDanyo,
    Muerto
};

class Boss {
public:
    Boss();
    ~Boss();

    void cargarTexturas(const std::string& rutaIdle, int numFrames, float tiempoPorFrame);
    void cargarTexturaAtaque(const std::string& ruta, int numFrames, float tiempoPorFrame);
    void cargarTexturaAtaque2(const std::string& ruta, int numFrames, float tiempoPorFrame);
    void cargarTexturaHit(const std::string& ruta, int numFrames, float tiempoPorFrame);
    void cargarTexturaRun(const std::string& ruta, int numFrames, float tiempoPorFrame);
    void cargarTexturaDeath(const std::string& ruta, int numFrames, float tiempoPorFrame);
    
    void setPosition(float x, float y);
    
    void actualizar(float dt, const ColisionMapa& colisiones, const sf::FloatRect& hitboxJugador);
    void dibujar(sf::RenderWindow& ventana, float percentTick);

    // Funciones para interactuar con él
    void recibirDanyo(int cantidad);
    sf::FloatRect getHitbox() const;
    bool estaVivo() const { return vidas > 0; }

    bool isHitboxAtaqueActiva() const;
    sf::FloatRect getHitboxAtaque() const;
    

private:
    sf::Sprite sprite;
    MotorFisicas motorFisicas;
    sf::Vector2f posAnterior;

    bool mirandoDerecha;
    float enfriamientoAtaque;

    // Lógica del Boss
    EstadoBoss estadoActual;
    int vidas;
    float temporizadorEstado; // Para medir cuánto lleva en Idle o Atacando
    
    sf::Texture texturaIdle;
    int framesIdle;
    float frameTimeIdle;
    int frameActual;
    float tiempoAnim;
    int anchoFrame;
    int altoFrame;

    sf::Texture texturaAtaque;
    int framesAtaque;
    float frameTimeAtaque;

    sf::Texture texturaAtaque2;
    int framesAtaque2;
    float frameTimeAtaque2;

    sf::Texture texturaHit;
    int framesHit;
    float frameTimeHit;
    float temporizadorInvulnerable; // Para que no muera instantáneamente

    sf::Texture texturaRun;
    int framesRun;
    float frameTimeRun;

    sf::Texture texturaDeath;
    int framesDeath;
    float frameTimeDeath;
    bool animacionMuerteTerminada;
};

#endif