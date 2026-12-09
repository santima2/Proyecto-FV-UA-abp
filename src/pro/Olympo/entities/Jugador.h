#ifndef JUGADOR_H
#define JUGADOR_H
#include <SFML/Graphics.hpp>
#include "../engine/MotorFisicas.h"
#include "../engine/ColisionMapa.h"

namespace HitboxJugador {
constexpr float ANCHO           = 12.0f;
constexpr float ALTO            = 24.3f;
constexpr float OFFSET_X        = 55.0f;
constexpr float OFFSET_Y        = 55.0f;
constexpr float FRAME_ANCHO     = 32.0f;
constexpr float HITBOX_OFFSET_Y = 0.0f;
}

class Jugador {
public:
    Jugador();
    ~Jugador();

    void cargarTextura(const std::string& ruta);
    void setPosition(float x, float y);
    void dibujar(sf::RenderWindow& ventana, float percentTick);
    void actualizarMovimiento(float dt, const ColisionMapa& colisiones);

    sf::Sprite&   getSprite()  { return sprite; }
    MotorFisicas& getFisicas() { return motorFisicas; }

    void     actualizarCamara(int mapWidth, int mapHeight, int tileSize, float percentTick);
    sf::View getCamaraVista() const { return vistaCamara; }
    void     bloquearCamara(bool bloqueado) { camarasBloqueada = bloqueado; }

    sf::FloatRect getHitbox() const;
    sf::FloatRect getHitboxAtaque() const;          // hitbox del golpe melee
    bool          getMirandoDerecha() const { return mirandoDerecha; }
    bool          estaAtacando()     const { return tiempoAtaqueRestante > 0.f; }
    void          activarHurt(float duracion = 0.6f); // llamar desde World cuando el jugador es golpeado
    sf::Vector2f getPosInterpolada(float percentTick) const {
        return {
            posAnterior.x * (1.f - percentTick) + motorFisicas.pos.x * percentTick,
            posAnterior.y * (1.f - percentTick) + motorFisicas.pos.y * percentTick
        };
    }

private:
    enum class EstadoAnimacion { Idle, Run, Jump, Fall, Hurt, WallClimb, Attack };

    struct Animacion {
        sf::Texture textura;
        int   frames     = 1;
        float frameTime  = 0.1f;
        int   frameWidth  = 32;
        int   frameHeight = 32;
    };

    bool         cargarAnimacion(Animacion& anim, const std::string& ruta, int frames, float frameTime);
    void         actualizarAnimacion(float dt, bool enElSuelo, bool haciendoWallClimb, bool tocandoPared);
    void         aplicarFrameActual(const Animacion& anim);
    sf::Sprite   crearSpriteColision() const;
    sf::Vector2f getSpriteOffset() const;

    sf::Texture textura;
    sf::Sprite  sprite;

    bool usandoSpriteSheets;
    bool mirandoDerecha;

    Animacion animIdle, animRun, animJump, animFall, animHurt, animWallClimb, animAttack;
    EstadoAnimacion estadoAnim;
    float tiempoAnim;
    float tiempoSueloAnim;
    float tiempoParedAnim;
    int   frameActual;

    MotorFisicas motorFisicas;
    sf::Vector2f posAnterior;

    float tiempoAtaqueRestante = 0.f;  // > 0 mientras dura el golpe melee
    float tiempoHurt           = 0.f;  // > 0 mientras dura la animación de daño
    bool  teclaAtaqueAnterior  = false;

    sf::View vistaCamara;
    bool camarasBloqueada;
     float tiempoEnSuelo;
     float tiempoDesdeSalto;
};

#endif