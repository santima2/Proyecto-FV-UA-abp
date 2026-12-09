#pragma once
#include "../entities/Jugador.h"
#include "../entities/Proyectil.h"
#include "../engine/Mapa.h"
#include "../engine/ColisionMapa.h"
#include "../engine/CargadorEntidades.h"
#include "../entities/ObjetoMapa.h"   // ← base polimórfica de recogibles
#include "../entities/Boss.h"        // ← el Boss es una entidad especial, no un enemigo normal
#include "../strategies/NPCStrategy.h"
#include <vector>
#include <memory>
#include <string>

// EnemigoSimple y PeligroSimple se mantienen igual; aún no han sido refactorizados.
struct EnemigoSimple {
    sf::Sprite sprite;
    sf::Vector2f velocidad;
    float velY;
    float timerAnim;
    int  frameAnim;
    bool vivo;
};

struct ProyectilSimple {
    sf::RectangleShape cuerpo;
    sf::Vector2f velocidad;
    float vida;
    bool vivo;
};

struct PeligroSimple {
    sf::Sprite sprite;
    bool activo;
};

struct PlataformaRompible {
    sf::FloatRect rect;
    sf::RectangleShape visual;
    std::vector<CargadorMapa::TileGuardado> tilesOriginales;
    float timerRegeneracion;
    int  indice;
    int  pisadas;
    bool rota;
    bool jugadorEncimaAntes;
};

class World {
public:
    World();
    void cargarNivel(const std::string& rutaTmx);
    void actualizar(float dt);
    void dibujar(sf::RenderWindow& window, float percentTick);

    Jugador& getPlayer() { return jugador; }

    int getMapWidthTiles() const { return mapa.obtenerMapa().mapWidth; }
    int getMapHeightTiles() const { return mapa.obtenerMapa().mapHeight; }
    int getTileSize() const { return mapa.obtenerMapa().tileWidth; }
    int getMonedasRecogidas() const;
    int getEnemigosDerrotados() const;
    bool isBossVivo() const { return miBoss.estaVivo(); }
    std::string getDialogoNPC() const { return dialogoNPCActual; }
    const sf::FloatRect& getDialogoNPCHitbox() const { return dialogoNPCHitbox; }
    const NPCStrategy* getDialogoNPCActual() const { return npcDialogoActual; }

    // true si el jugador cruzo la zona CAMARA del TMX (boss fight)
    bool getCamaraZonaBoss(ColisionMapa::ZonaCamara& zonaOut) const {
        return colisiones.obtenerZonaCamara(jugador.getHitbox(), zonaOut);
    }

    // Sella la puerta izquierda del arena y bloquea el modo boss
    void activarModoBoss(const sf::FloatRect& zona) {
        if (!bossTriggerActivado) {
            bossTriggerActivado = true;
            // Muro invisible a la izquierda del arena (ancho = 8px, toda la altura del mapa)
            float mapAlto = static_cast<float>(getMapHeightTiles() * getTileSize());
            colisiones.agregarRectangulo(sf::FloatRect(zona.left - 8.f, 0.f, 8.f, mapAlto));
        }
    }
    bool isBossTriggerActivado() const { return bossTriggerActivado; }

private:
    void actualizarCheckpoint();
    void aplicarRespawnCheckpoint();
    void crearContenidoDelMapa(const std::string& rutaTmx = "");
    void actualizarDisparo(float dt);
    void actualizarEnemigos(float dt);
    void actualizarProyectiles(float dt);
    void actualizarPlataformasRompibles(float dt);
    void resolverColisionesCombate(float dt);
    void resolverColisionesRecogibles();
    bool seTocan(const sf::FloatRect& a, const sf::FloatRect& b) const;

    Jugador jugador;
    CargadorMapa mapa;
    ColisionMapa colisiones;
    CargadorEntidades entidades;
    Boss miBoss;

    sf::Texture texturaEnemigo;
    sf::Texture texturaMoneda;
    sf::Texture texturaNectar;

    std::vector<EnemigoSimple>                  enemigos;
    std::vector<std::unique_ptr<ObjetoMapa>>    recogibles;   // monedas + nectares (y más en el futuro)
    std::vector<std::unique_ptr<NPCStrategy>>   npcs;
    std::vector<PeligroSimple>                  peligros;
    std::vector<PlataformaRompible>             plataformasRompibles;
    std::vector<std::shared_ptr<Proyectil>>     proyectiles;

    int   monedasRecogidas;
    int   enemigosDerrotados;
    float enfriamientoDisparo;
    float temporizadorInvulnerable;
    float temporizadorParpadeoAgua;
    float acumuladorParpadeoAgua;
    int vidasJugador;
    sf::Vector2f checkpointActual;
    bool jugadorVisible;
    bool teclaDisparoAnterior;
    bool mostrarHitboxes;
    bool bossTriggerActivado = false;
    bool bossInicializado = false;  // Rastrear si el boss fue inicializado para este nivel
    std::string dialogoNPCActual;
    sf::FloatRect dialogoNPCHitbox;
    const NPCStrategy* npcDialogoActual = nullptr;
    std::string rutaActiva;  // Para rastrear qué nivel se está cargando
};
