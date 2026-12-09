#include "Jugador.h"
#include "../engine/ColisionesSimples.h"
#include <iostream>
#include <algorithm>
#include <cmath>

namespace {
constexpr float kEscalaJugador = 1.05f;
constexpr float kDistanciaSuelo = 0.05f;
constexpr float kFactorHitbox = 0.55f;
constexpr bool  kMostrarHitbox = false; //poner true para mostrar hitbox
constexpr float kVelYEstableSuelo = 25.0f;
constexpr float kVelYCambioAJump = -40.0f;
constexpr float kVelYCambioAFall = 40.0f;
constexpr float kTiempoSueloEstableAnim = 0.0f;
constexpr float kVelEscalarPared = 200.0f;
}

Jugador::Jugador()
    : usandoSpriteSheets(false),
      mirandoDerecha(true),
      estadoAnim(EstadoAnimacion::Idle),
      tiempoAnim(0.0f),
      tiempoSueloAnim(0.0f),
      tiempoParedAnim(0.0f),
      frameActual(0),
      camarasBloqueada(false)
{
    vistaCamara.setSize(800, 400);
    posAnterior = motorFisicas.pos;
}

Jugador::~Jugador() {}

void Jugador::cargarTextura(const std::string& ruta) {
    if (!textura.loadFromFile(ruta)) {
        std::cerr << "✗ Error cargando textura: " << ruta << std::endl;
        return;
    }

    usandoSpriteSheets = false;
    sprite.setTexture(textura);
    sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));

    std::size_t slash = ruta.find_last_of("/\\");
    std::string carpeta = (slash != std::string::npos) ? ruta.substr(0, slash + 1) : "";

    bool okIdle   = cargarAnimacion(animIdle,   carpeta + "male_hero-idle.png",   10, 0.10f);
    bool okRun    = cargarAnimacion(animRun,    carpeta + "male_hero-run.png",     10, 0.08f);
    bool okJump   = cargarAnimacion(animJump,   carpeta + "male_hero-jump.png",     6, 0.10f);
    bool okFall   = cargarAnimacion(animFall,   carpeta + "male_hero-fall.png",     4, 0.12f);
    bool okHurt   = cargarAnimacion(animHurt,   carpeta + "male_hero-hurt.png",     6, 0.10f);
    bool okWallClimb = cargarAnimacion(animWallClimb, carpeta + "male_hero-wall_jump.png", 4, 0.10f);
    bool okAttack = cargarAnimacion(animAttack, carpeta + "male_hero-combo_1.png",  3, 0.08f);

    if (okIdle && okRun && okJump && okFall && okHurt && okWallClimb && okAttack) {
        usandoSpriteSheets = true;
        estadoAnim  = EstadoAnimacion::Idle;
        frameActual = 0;
        tiempoAnim  = 0.0f;
        aplicarFrameActual(animIdle);
        sprite.setScale(kEscalaJugador, kEscalaJugador);
        std::cout << "✓ Animaciones del jugador cargadas" << std::endl;
    }
}

sf::Vector2f Jugador::getSpriteOffset() const {
    float ox = HitboxJugador::OFFSET_X * kEscalaJugador;
    float oy = HitboxJugador::OFFSET_Y * kEscalaJugador;
    // Ya no hay caso especial para WallSlide

    if (mirandoDerecha) {
        return { -ox, -oy };
    } else {
        return { HitboxJugador::ANCHO * kEscalaJugador + ox, -oy };
    }
}

sf::FloatRect Jugador::getHitbox() const {
    return {
        motorFisicas.pos.x,
        motorFisicas.pos.y + HitboxJugador::HITBOX_OFFSET_Y,
        HitboxJugador::ANCHO * kEscalaJugador,
        HitboxJugador::ALTO  * kEscalaJugador
    };
}

void Jugador::setPosition(float x, float y) {
    motorFisicas.pos = sf::Vector2f(x, y);
    posAnterior      = motorFisicas.pos;
    sprite.setPosition(x, y);
}

void Jugador::actualizarMovimiento(float dt, const ColisionMapa& colisiones) {
    bool izq    = sf::Keyboard::isKeyPressed(sf::Keyboard::Left)  || sf::Keyboard::isKeyPressed(sf::Keyboard::A);
    bool der    = sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D);
    bool subir  = sf::Keyboard::isKeyPressed(sf::Keyboard::Up)    || sf::Keyboard::isKeyPressed(sf::Keyboard::W);
    bool bajar  = sf::Keyboard::isKeyPressed(sf::Keyboard::Down)  || sf::Keyboard::isKeyPressed(sf::Keyboard::S);
    bool saltar = subir || sf::Keyboard::isKeyPressed(sf::Keyboard::Space);

    // ── Detección de tecla melee (F) ─────────────────────────────────────────
    bool teclaAtaque = sf::Keyboard::isKeyPressed(sf::Keyboard::F);
    if (teclaAtaque && !teclaAtaqueAnterior &&
        tiempoAtaqueRestante <= 0.f && tiempoHurt <= 0.f) {
        tiempoAtaqueRestante = animAttack.frames * animAttack.frameTime; // ~0.24s
    }
    teclaAtaqueAnterior = teclaAtaque;
    // ─────────────────────────────────────────────────────────────────────────

    posAnterior = motorFisicas.pos;

    sprite.setOrigin(0.0f, 0.0f);
    sprite.setScale(kEscalaJugador, kEscalaJugador);
    sprite.setPosition(motorFisicas.pos.x, motorFisicas.pos.y);

    sf::Sprite spriteColision = crearSpriteColision();
    bool enElSuelo = ColisionesSimples::estaEnSuelo(spriteColision, colisiones, kDistanciaSuelo);

    bool paredEscalableIzquierdaPre = ColisionesSimples::hayParedEscalableIzquierda(spriteColision, colisiones, 2.0f);
    bool paredEscalableDerechaPre   = ColisionesSimples::hayParedEscalableDerecha(spriteColision, colisiones, 2.0f);
    bool tocandoParedEscalable      = paredEscalableIzquierdaPre || paredEscalableDerechaPre;
    bool quiereEscalar              = !enElSuelo && tocandoParedEscalable && (subir || bajar);

    if (quiereEscalar) {
        saltar = false;
    }

    motorFisicas.update(dt, izq, der, saltar, enElSuelo);

    if (quiereEscalar) {
        motorFisicas.vel.x = 0.0f;
        if (subir && !bajar)      motorFisicas.vel.y = -kVelEscalarPared;
        else if (bajar && !subir) motorFisicas.vel.y =  kVelEscalarPared;
        else                      motorFisicas.vel.y =  0.0f;

        motorFisicas.pos.x = posAnterior.x;
        motorFisicas.pos.y = posAnterior.y + motorFisicas.vel.y * dt;
    }

    float deltaX = motorFisicas.pos.x - posAnterior.x;
    float deltaY = motorFisicas.pos.y - posAnterior.y;

    float deltaXSeguro = ColisionesSimples::ajustarDesplazamientoX(spriteColision, colisiones, deltaX);
    if (deltaXSeguro != deltaX) motorFisicas.vel.x = 0.0f;
    motorFisicas.pos.x = posAnterior.x + deltaXSeguro;

    sprite.setPosition(motorFisicas.pos.x, posAnterior.y);

    float yFuturo = motorFisicas.pos.y;
    motorFisicas.pos.y = posAnterior.y;
    spriteColision = crearSpriteColision();
    motorFisicas.pos.y = yFuturo;

    float deltaYSeguro = ColisionesSimples::ajustarDesplazamientoY(spriteColision, colisiones, deltaY);
    if (deltaYSeguro != deltaY) motorFisicas.vel.y = 0.0f;
    motorFisicas.pos.y = posAnterior.y + deltaYSeguro;
    bool enSueloPorContacto = (deltaY > 0.0f && deltaYSeguro < deltaY);

    // ── Snapping de rampa (solo al caer o estar quieto) ──────────────────────
    if (motorFisicas.vel.y >= 0.f) {
        const float escala  = kEscalaJugador;
        const float anchoHB = HitboxJugador::ANCHO * escala;
        const float altoHB  = HitboxJugador::ALTO  * escala;
        const float offHBY  = HitboxJugador::HITBOX_OFFSET_Y;

        float centroX   = motorFisicas.pos.x + anchoHB * 0.5f;
        float baseY     = motorFisicas.pos.y + offHBY + altoHB;
        float baseYAntes = posAnterior.y     + offHBY + altoHB;

        // Primero intenta en la posición actual
        float superficieRampa = colisiones.obtenerAlturaRampa(centroX, baseY);

        // Si el jugador cayó rápido y cruzó la rampa en un tick, escanear el recorrido
        if (std::isnan(superficieRampa) && baseY > baseYAntes) {
            for (float testY = baseYAntes; testY <= baseY; testY += 3.f) {
                float y = colisiones.obtenerAlturaRampa(centroX, testY);
                if (!std::isnan(y)) {
                    superficieRampa = y;
                    break;
                }
            }
        }
        if (!std::isnan(superficieRampa)) {
            motorFisicas.pos.y = superficieRampa - offHBY - altoHB;
            motorFisicas.vel.y = 0.f;
            enSueloPorContacto = true;

            // Rozamiento al subir la pendiente
            if (std::abs(motorFisicas.vel.x) > 1.f) {
                const float muestra = 8.f;
                float refY = superficieRampa + 4.f;
                float yDer = colisiones.obtenerAlturaRampa(centroX + muestra, refY);
                float yIzq = colisiones.obtenerAlturaRampa(centroX - muestra, refY);
                if (!std::isnan(yDer) && !std::isnan(yIzq)) {
                    float pendiente = (yDer - yIzq) / (2.f * muestra);
                    bool subiendoDerecha   = (motorFisicas.vel.x > 0.f && pendiente >  0.10f);
                    bool subiendoIzquierda = (motorFisicas.vel.x < 0.f && pendiente < -0.10f);
                    if (subiendoDerecha || subiendoIzquierda) {
                        float factor = 1.f - std::min(std::abs(pendiente) * 1.2f, 0.75f);
                        float velMax = motorFisicas.VELOCIDAD_MOVIMIENTO * factor;
                        if (std::abs(motorFisicas.vel.x) > velMax)
                            motorFisicas.vel.x = (motorFisicas.vel.x > 0.f ? 1.f : -1.f) * velMax;
                    }
                }
            }
        }
    }
    // ─────────────────────────────────────────────────────────────────────────

    sprite.setPosition(motorFisicas.pos.x, motorFisicas.pos.y);

    if (usandoSpriteSheets) {
        spriteColision = crearSpriteColision();
        bool sensorSuelo    = ColisionesSimples::estaEnSuelo(spriteColision, colisiones, kDistanciaSuelo);
        bool enSueloDespues = enSueloPorContacto ||
                              (sensorSuelo && std::abs(motorFisicas.vel.y) <= kVelYEstableSuelo);

        bool paredIzquierda          = ColisionesSimples::hayParedIzquierda(spriteColision, colisiones, 2.0f);
        bool paredDerecha            = ColisionesSimples::hayParedDerecha(spriteColision, colisiones, 2.0f);
        bool paredEscalableIzquierda = ColisionesSimples::hayParedEscalableIzquierda(spriteColision, colisiones, 2.0f);
        bool paredEscalableDerecha   = ColisionesSimples::hayParedEscalableDerecha(spriteColision, colisiones, 2.0f);

        bool enParedEscalable = paredEscalableIzquierda || paredEscalableDerecha;
        bool tocandoPared     = paredIzquierda || paredDerecha;

        // --- Wall climb ---
        bool haciendoWallClimbAnim = false;
        if (!enSueloDespues && enParedEscalable) {
            haciendoWallClimbAnim = true;
            if (subir && !bajar)      motorFisicas.vel.y = -kVelEscalarPared;
            else if (bajar && !subir) motorFisicas.vel.y =  kVelEscalarPared;
        }

        // --- Dirección ---
        if (!haciendoWallClimbAnim) {
            if (izq && !der)      mirandoDerecha = false;
            else if (der && !izq) mirandoDerecha = true;
        } else {
            if (paredEscalableIzquierda)    mirandoDerecha = false;
            else if (paredEscalableDerecha) mirandoDerecha = true;
        }

        if (enSueloDespues) {
            motorFisicas.saltosRestantes = 2;
        }

        // Sin wall slide, simplemente llamamos a actualizarAnimacion con false para wallclimb si no está escalando
        actualizarAnimacion(dt, enSueloDespues, haciendoWallClimbAnim, tocandoPared);
    }
}

void Jugador::dibujar(sf::RenderWindow& ventana, float percentTick) {
    sf::Vector2f posFisica = getPosInterpolada(percentTick);
    sf::Vector2f offset    = getSpriteOffset();

    if (usandoSpriteSheets) {
        if (mirandoDerecha) {
            sprite.setScale( kEscalaJugador, kEscalaJugador);
        } else {
            sprite.setScale(-kEscalaJugador, kEscalaJugador);
        }
        sprite.setOrigin(0.0f, 0.0f);
        sprite.setPosition(posFisica.x + offset.x, posFisica.y + offset.y);
    }

    ventana.draw(sprite);

    if (kMostrarHitbox) {
        sf::RectangleShape hb;
        hb.setSize({ HitboxJugador::ANCHO * kEscalaJugador,
                     HitboxJugador::ALTO  * kEscalaJugador });
        hb.setPosition(posFisica.x, posFisica.y + HitboxJugador::HITBOX_OFFSET_Y);
        hb.setFillColor(sf::Color::Transparent);
        hb.setOutlineColor(sf::Color::Green);
        hb.setOutlineThickness(1.0f);
        ventana.draw(hb);
    }
}

bool Jugador::cargarAnimacion(Animacion& anim, const std::string& ruta, int frames, float frameTime) {
    if (!anim.textura.loadFromFile(ruta)) return false;

    anim.frames      = std::max(1, frames);
    anim.frameTime   = frameTime;
    anim.frameHeight = static_cast<int>(anim.textura.getSize().y);
    int ancho        = static_cast<int>(anim.textura.getSize().x);
    anim.frameWidth  = (anim.frames > 0) ? std::max(1, ancho / anim.frames) : ancho;
    return true;
}

void Jugador::aplicarFrameActual(const Animacion& anim) {
    int frameSeguro = frameActual % std::max(1, anim.frames);
    sprite.setTexture(anim.textura);
    sprite.setTextureRect(sf::IntRect(frameSeguro * anim.frameWidth, 0, anim.frameWidth, anim.frameHeight));
}

sf::Sprite Jugador::crearSpriteColision() const {
    sf::Sprite hitbox;
    hitbox.setTextureRect(sf::IntRect(0, 0, (int)HitboxJugador::ANCHO, (int)HitboxJugador::ALTO));
    hitbox.setScale(kEscalaJugador, kEscalaJugador);
    hitbox.setPosition(motorFisicas.pos.x, motorFisicas.pos.y + HitboxJugador::HITBOX_OFFSET_Y);
    return hitbox;
}

void Jugador::actualizarAnimacion(float dt, bool enElSuelo, bool haciendoWallClimb, bool tocandoPared) {
    // ── Decrementar timers de estados forzados ────────────────────────────────
    if (tiempoAtaqueRestante > 0.f) tiempoAtaqueRestante -= dt;
    if (tiempoHurt           > 0.f) tiempoHurt           -= dt;

    // ── Prioridad: Attack > Hurt > movimiento normal ──────────────────────────
    if (tiempoAtaqueRestante > 0.f) {
        if (estadoAnim != EstadoAnimacion::Attack) {
            estadoAnim  = EstadoAnimacion::Attack;
            frameActual = 0;
            tiempoAnim  = 0.f;
        }
    } else if (tiempoHurt > 0.f) {
        if (estadoAnim != EstadoAnimacion::Hurt) {
            estadoAnim  = EstadoAnimacion::Hurt;
            frameActual = 0;
            tiempoAnim  = 0.f;
        }
    } else {
        // ── Máquina de estados normal ───────────────────────────────────────────
        EstadoAnimacion nuevoEstado = EstadoAnimacion::Idle;

        if (enElSuelo) {
            tiempoSueloAnim += dt;
        } else {
            tiempoSueloAnim = 0.0f;
        }

        const bool sueloEstable = tiempoSueloAnim >= kTiempoSueloEstableAnim;

        if (!enElSuelo || !sueloEstable) {
            if (haciendoWallClimb) {
                nuevoEstado = EstadoAnimacion::WallClimb;
            } else if (tocandoPared && estadoAnim == EstadoAnimacion::WallClimb) {
                nuevoEstado = estadoAnim;
            } else if (motorFisicas.vel.y <= kVelYCambioAJump) {
                nuevoEstado = EstadoAnimacion::Jump;
            } else if (motorFisicas.vel.y >= kVelYCambioAFall) {
                nuevoEstado = EstadoAnimacion::Fall;
            } else if (estadoAnim == EstadoAnimacion::Jump || estadoAnim == EstadoAnimacion::Fall) {
                nuevoEstado = estadoAnim;
            } else {
                nuevoEstado = (motorFisicas.vel.y < 0.0f) ? EstadoAnimacion::Jump : EstadoAnimacion::Fall;
            }
        } else if (std::abs(motorFisicas.vel.x) > 5.0f) {
            nuevoEstado = EstadoAnimacion::Run;
        }

        if (nuevoEstado != estadoAnim) {
            estadoAnim  = nuevoEstado;
            frameActual = 0;
            tiempoAnim  = 0.0f;
        }
    }

    // ── Seleccionar animación activa ─────────────────────────────────────────
    const Animacion* animActual = &animIdle;
    switch (estadoAnim) {
        case EstadoAnimacion::Run:       animActual = &animRun;       break;
        case EstadoAnimacion::Jump:      animActual = &animJump;      break;
        case EstadoAnimacion::Fall:      animActual = &animFall;      break;
        case EstadoAnimacion::Hurt:      animActual = &animHurt;      break;
        case EstadoAnimacion::WallClimb: animActual = &animWallClimb; break;
        case EstadoAnimacion::Attack:    animActual = &animAttack;    break;
        default: break;
    }

    tiempoAnim += dt;
    if (tiempoAnim >= animActual->frameTime) {
        tiempoAnim -= animActual->frameTime;
        frameActual = (frameActual + 1) % std::max(1, animActual->frames);
    }

    aplicarFrameActual(*animActual);
}

sf::FloatRect Jugador::getHitboxAtaque() const {
    const float escala      = kEscalaJugador;
    const float anchoAtaque = 40.f * escala;  // alcance del golpe
    sf::FloatRect hb = getHitbox();
    if (mirandoDerecha)
        return { hb.left + hb.width, hb.top, anchoAtaque, hb.height };
    else
        return { hb.left - anchoAtaque, hb.top, anchoAtaque, hb.height };
}

void Jugador::activarHurt(float duracion) {
    tiempoHurt           = duracion;
    tiempoAtaqueRestante = 0.f;  // interrumpir ataque si estaba atacando
}

void Jugador::actualizarCamara(int mapWidth, int mapHeight, int tileSize, float percentTick) {
    if (camarasBloqueada) return;

    sf::Vector2f pos = getPosInterpolada(percentTick);

    float posX = pos.x + (HitboxJugador::ANCHO * kEscalaJugador) / 2.0f;
    float posY = pos.y + (HitboxJugador::ALTO  * kEscalaJugador) / 2.0f;

    float anchoVista     = vistaCamara.getSize().x;
    float altoVista      = vistaCamara.getSize().y;
    float mapPixelWidth  = mapWidth  * tileSize;
    float mapPixelHeight = mapHeight * tileSize;

    float nuevoX = std::max(anchoVista / 2.f, std::min(posX, mapPixelWidth  - anchoVista / 2.f));
    float nuevoY = std::max(altoVista  / 2.f, std::min(posY, mapPixelHeight - altoVista  / 2.f));

    vistaCamara.setCenter(nuevoX, nuevoY);
}