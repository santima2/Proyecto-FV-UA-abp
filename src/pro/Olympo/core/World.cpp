#include "World.h"
#include "Juego.h"

#include "../entities/Moneda.h"   // solo necesario para dynamic_cast en resolverColisionesRecogibles
#include "../entities/Nectar.h"   // solo necesario para dynamic_cast en resolverColisionesRecogibles
#include "../entities/Boss.h"    // para crear el Boss en cargarNivel

#include <algorithm>
#include <cctype>
#include <iostream>

namespace {
constexpr float kRespawnOffsetY      = 20.0f;
constexpr float kDuracionParpadeoAgua= 0.7f;
constexpr float kIntervaloParpadeoAgua= 0.08f;

// Slime walk: 15 frames de 16x24 px
constexpr int   kSlimeFrames   = 15;
constexpr int   kSlimeFrameW   = 16;
constexpr int   kSlimeFrameH   = 24;
constexpr float kSlimeFrameDt  = 0.07f;
constexpr float kSlimeEscala   = 1.3f;
constexpr float kSlimeVel      = 60.f;
constexpr float kSlimeGravedad = 1300.f;
constexpr float kSlimeVelYMax  = 800.f;

std::string aMinusculas(std::string texto) {
    std::transform(texto.begin(), texto.end(), texto.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return texto;
}
}

World::World() {
    enfriamientoDisparo = 0.0f;
    temporizadorInvulnerable = 0.0f;
    temporizadorParpadeoAgua = 0.0f;
    acumuladorParpadeoAgua = 0.0f;
    monedasRecogidas = 0;
    enemigosDerrotados = 0;
    vidasJugador = Juego::getInstance().getVidas();
    checkpointActual = sf::Vector2f(5.f, 600.f);
    jugadorVisible = true;
    teclaDisparoAnterior = false;
    mostrarHitboxes = false;
    dialogoNPCHitbox = sf::FloatRect();
}

void World::cargarNivel(const std::string& rutaTmx) {
    rutaActiva = rutaTmx;  // Guardar la ruta para consultas posteriores
    mapa.cargarMapa(rutaTmx);
    colisiones.cargarColisiones(rutaTmx);
    entidades.cargarDelTMX(rutaTmx);

    jugador.cargarTextura("resources/individual_sheets/male_hero-idle.png");
    jugador.setPosition(5.f, 600.f);
    checkpointActual = sf::Vector2f(5.f, 600.f);

    if (colisiones.tieneCheckpoints()) {
        sf::FloatRect cp = colisiones.obtenerPrimerCheckpoint();
        checkpointActual = sf::Vector2f(cp.left, cp.top - kRespawnOffsetY);

        if (getMapWidthTiles() == 300 && cp.left > 180.f && cp.left < 190.f) {
            checkpointActual.x -= 100.f;
        }

        jugador.setPosition(checkpointActual.x, checkpointActual.y);
    }

    if (!texturaEnemigo.loadFromFile("resources/enemigos y monedas/slime/slime_walk_anim_strip_15.png"))
        std::cerr << "✗ No se pudo cargar slime_walk_anim_strip_15.png\n";
    if (!texturaMoneda.loadFromFile("resources/enemigos y monedas/coin_/coin_anim_strip_6.png"))
        std::cerr << "✗ No se pudo cargar coin_anim_strip_6.png\n";
    if (!texturaNectar.loadFromFile("resources/enemigos y monedas/items/health_potion.png"))
        std::cerr << "✗ No se pudo cargar health_potion.png\n";

    crearContenidoDelMapa(rutaTmx);

    // Fallback para test: si el TMX no define boss, lo colocamos manualmente.
    // PERO: nivel3 NO debe tener boss, así que saltamos el fallback para ese nivel.
    bossInicializado = false;
    if (entidades.obtenerBosses().empty() && rutaActiva.find("nivel3") == std::string::npos) {
        miBoss.cargarTexturas("resources/enemigos y monedas/goblin/Idle.png", 4, 0.15f);
        miBoss.cargarTexturaAtaque("resources/enemigos y monedas/goblin/Attack.png", 8, 0.08f);
        miBoss.cargarTexturaAtaque2("resources/enemigos y monedas/goblin/Attack2.png", 8, 0.07f);
        miBoss.cargarTexturaHit("resources/enemigos y monedas/goblin/Take Hit.png", 4, 0.1f);
        miBoss.cargarTexturaRun("resources/enemigos y monedas/goblin/Run.png", 8, 0.1f);
        miBoss.cargarTexturaDeath("resources/enemigos y monedas/goblin/Death.png", 4, 0.15f);
        miBoss.setPosition(400.f, 600.f);
        bossInicializado = true;
    }
    
    // Si hay boss en el TMX, se marca como inicializado
    if (!entidades.obtenerBosses().empty()) {
        bossInicializado = true;
    }
}

void World::actualizar(float dt) {
    if (temporizadorInvulnerable > 0.0f) {
        temporizadorInvulnerable -= dt;
        if (temporizadorInvulnerable < 0.0f) temporizadorInvulnerable = 0.0f;
    }

    if (temporizadorParpadeoAgua > 0.0f) {
        temporizadorParpadeoAgua -= dt;
        acumuladorParpadeoAgua += dt;

        if (acumuladorParpadeoAgua >= kIntervaloParpadeoAgua) {
            acumuladorParpadeoAgua -= kIntervaloParpadeoAgua;
            jugadorVisible = !jugadorVisible;
        }

        if (temporizadorParpadeoAgua <= 0.0f) {
            temporizadorParpadeoAgua = 0.0f;
            acumuladorParpadeoAgua = 0.0f;
            jugadorVisible = true;
        }
    }

    jugador.actualizarMovimiento(dt, colisiones);
    actualizarPlataformasRompibles(dt);
    actualizarCheckpoint();

    if (colisiones.verificarAguaRect(jugador.getHitbox()) && temporizadorInvulnerable <= 0.0f) {
        Juego::getInstance().restarVida();
        temporizadorInvulnerable = 1.0f;
        aplicarRespawnCheckpoint();
        return;
    }

    if (jugador.getHitbox().top > colisiones.getMapaAltoPx()) {
        Juego::getInstance().restarVida();
        aplicarRespawnCheckpoint();
        return;
    }

    actualizarDisparo(dt);
    actualizarEnemigos(dt);
    actualizarProyectiles(dt);
    
    // Solo actualizar el boss si fue inicializado para este nivel
    if (bossInicializado) {
        miBoss.actualizar(dt, colisiones, jugador.getHitbox());
    }

    // Actualiza la lógica interna de cada recogible (animaciones, etc.)
    for (auto& recogible : recogibles) {
        recogible->actualizar(dt);
    }

    dialogoNPCActual.clear();
    dialogoNPCHitbox = sf::FloatRect();
    npcDialogoActual = nullptr;
    for (auto& npc : npcs) {
        npc->actualizar(dt);
        npc->actualizarProximidadJugador(jugador.getHitbox());
        if (dialogoNPCActual.empty() && npc->jugadorCerca(jugador.getHitbox())) {
            dialogoNPCActual = npc->getDialogo();
            dialogoNPCHitbox = npc->getHitbox();
            npcDialogoActual = npc.get();
        }
    }

    resolverColisionesCombate(dt);
    resolverColisionesRecogibles();
}

void World::dibujar(sf::RenderWindow& window, float percentTick) {
    mapa.dibujar(window);

    for (const PlataformaRompible& p : plataformasRompibles) {
        if (!p.rota) window.draw(p.visual);
    }

    for (const auto& npc : npcs) {
        npc->dibujar(window);
    }

    // Un único bucle dibuja todos los recogibles sin distinguir tipo
    for (const auto& recogible : recogibles) {
        recogible->dibujar(window);
    }

    for (const PeligroSimple& peligro : peligros) {
        if (peligro.activo) window.draw(peligro.sprite);
    }

    for (const EnemigoSimple& enemigo : enemigos) {
        if (enemigo.vivo) window.draw(enemigo.sprite);
    }

    for (const auto& proyectil : proyectiles) {
        if (proyectil->estaVivo()) proyectil->render(window);
    }

    // Dibujar el boss (solo si fue inicializado)
    if (bossInicializado) {
        miBoss.dibujar(window, percentTick);
    }

    if (jugadorVisible) jugador.dibujar(window, percentTick);

    if (mostrarHitboxes) {
        sf::RectangleShape hitboxJugador;
        sf::FloatRect b = jugador.getHitbox();
        hitboxJugador.setPosition(b.left, b.top);
        hitboxJugador.setSize(sf::Vector2f(b.width, b.height));
        hitboxJugador.setFillColor(sf::Color::Transparent);
        hitboxJugador.setOutlineThickness(1.0f);
        hitboxJugador.setOutlineColor(sf::Color::Cyan);
        window.draw(hitboxJugador);

        if (bossInicializado) {
            sf::RectangleShape hitboxBossVisual;
            sf::FloatRect bBoss = miBoss.getHitbox();
            hitboxBossVisual.setPosition(bBoss.left, bBoss.top);
            hitboxBossVisual.setSize(sf::Vector2f(bBoss.width, bBoss.height));
            hitboxBossVisual.setFillColor(sf::Color(255, 0, 0, 100)); // Rojo transparente
            hitboxBossVisual.setOutlineThickness(1.0f);
            hitboxBossVisual.setOutlineColor(sf::Color::Red);
            window.draw(hitboxBossVisual);

            if (miBoss.isHitboxAtaqueActiva()) {
                sf::RectangleShape hitboxAtaqueVisual;
                sf::FloatRect bAtaque = miBoss.getHitboxAtaque();
                
                hitboxAtaqueVisual.setPosition(bAtaque.left, bAtaque.top);
                hitboxAtaqueVisual.setSize(sf::Vector2f(bAtaque.width, bAtaque.height));
                
                // La pintamos de amarillo semitransparente para diferenciarla del cuerpo
                hitboxAtaqueVisual.setFillColor(sf::Color(255, 255, 0, 150)); 
                hitboxAtaqueVisual.setOutlineThickness(2.0f);
                hitboxAtaqueVisual.setOutlineColor(sf::Color::Yellow);
                
                window.draw(hitboxAtaqueVisual);
            }
        }
    }

}

void World::crearContenidoDelMapa(const std::string& rutaTmx) {
    enemigos.clear();
    recogibles.clear();
    peligros.clear();
    plataformasRompibles.clear();
    npcs.clear();
    monedasRecogidas = 0;
    enemigosDerrotados = 0;
    dialogoNPCActual.clear();
    npcDialogoActual = nullptr;

    // --- Plataformas rompibles (sin cambios) ---
    const std::vector<sf::FloatRect> rectsRompibles = colisiones.getRompibles();
    for (int i = 0; i < static_cast<int>(rectsRompibles.size()); i++) {
        PlataformaRompible p;
        p.rect   = rectsRompibles[i];
        p.indice = i;
        p.pisadas = 0;
        p.rota    = false;
        p.jugadorEncimaAntes = false;
        p.visual.setPosition(p.rect.left, p.rect.top);
        p.visual.setSize(sf::Vector2f(p.rect.width, p.rect.height));
        p.visual.setFillColor(sf::Color::Transparent);
        p.visual.setOutlineColor(sf::Color(255, 160, 0, 180));
        p.visual.setOutlineThickness(2.f);
        p.tilesOriginales = mapa.guardarTilesEnArea(p.rect);
        p.timerRegeneracion = 0.f;
        plataformasRompibles.push_back(p);
    }

    // --- Enemigos (sin cambios) ---
    for (const EntidadDelMapa& ent : entidades.obtenerEnemigos()) {
        EnemigoSimple enemigo;
        enemigo.sprite.setTexture(texturaEnemigo);
        enemigo.sprite.setTextureRect(sf::IntRect(0, 0, kSlimeFrameW, kSlimeFrameH));
        enemigo.sprite.setScale(kSlimeEscala, kSlimeEscala);
        enemigo.sprite.setPosition(ent.posicion.x, ent.posicion.y);
        enemigo.velocidad = sf::Vector2f(kSlimeVel, 0.f);
        enemigo.velY      = 0.f;
        enemigo.timerAnim = 0.f;
        enemigo.frameAnim = 0;
        enemigo.vivo = true;
        enemigos.push_back(enemigo);
    }

    // --- Recogibles via factory ---
    // Añadir un nuevo tipo en el futuro: obtener su lista de entidades,
    // cargar su textura, y llamar a ObjetoFactory::crear con el TipoObjetoMapa correspondiente.

    for (const EntidadDelMapa& ent : entidades.obtenerNectares())
        recogibles.push_back(std::make_unique<Nectar>(texturaNectar, ent.posicion));

    for (const EntidadDelMapa& ent : entidades.obtenerMonedas())
        recogibles.push_back(std::make_unique<Moneda>(texturaMoneda, ent.posicion));

    const bool esNivel1 = rutaActiva.find("nivel 1") != std::string::npos
        || rutaActiva.find("nivel1") != std::string::npos;
    const bool esNivel3 = rutaActiva.find("nivel 3") != std::string::npos
        || rutaActiva.find("nivel3") != std::string::npos;

    for (const EntidadDelMapa& ent : entidades.obtenerNPCs()) {
        sf::Vector2f tamanyo = ent.tamanyo;
        if (tamanyo.x <= 0.f) tamanyo.x = 32.f;
        if (tamanyo.y <= 0.f) tamanyo.y = 48.f;

        std::string nombre = aMinusculas(ent.nombre);
        if (!nombre.empty() && nombre.find("hades") != std::string::npos) {
            npcs.push_back(std::make_unique<Hades>(ent.posicion, tamanyo));
        } else if (!nombre.empty() && nombre.find("hermes") != std::string::npos) {
            npcs.push_back(std::make_unique<Hermes>(ent.posicion, tamanyo));
        } else if (!nombre.empty() && nombre.find("zeus") != std::string::npos) {
            npcs.push_back(std::make_unique<Zeus>(ent.posicion, tamanyo));
        } else if (nombre.empty() || nombre.find("npc") != std::string::npos) {
            if (esNivel1) {
                npcs.push_back(std::make_unique<Hermes>(ent.posicion, tamanyo));
            } else if (esNivel3) {
                npcs.push_back(std::make_unique<Zeus>(ent.posicion, tamanyo));
            } else {
                npcs.push_back(std::make_unique<Zeus>(ent.posicion, tamanyo));
            }
        } else {
            npcs.push_back(std::make_unique<Hermes>(ent.posicion, tamanyo));
        }

        
    }

    for (const EntidadDelMapa& ent : entidades.obtenerBosses()) {
        // Cargar texturas del boss o seta según el nivel
        if (rutaTmx.find("nivel2") != std::string::npos) {
            // Nivel 2: usar la nueva criatura "seta"
            miBoss.cargarTexturas("resources/enemigos y monedas/seta/Idle.png", 4, 0.15f);
            miBoss.cargarTexturaAtaque("resources/enemigos y monedas/seta/Attack.png", 8, 0.08f);
            miBoss.cargarTexturaAtaque2("resources/enemigos y monedas/seta/Attack2.png", 8, 0.07f);
            miBoss.cargarTexturaHit("resources/enemigos y monedas/seta/Take Hit.png", 4, 0.1f);
            miBoss.cargarTexturaRun("resources/enemigos y monedas/seta/Run.png", 8, 0.1f);
            miBoss.cargarTexturaDeath("resources/enemigos y monedas/seta/Death.png", 4, 0.15f);
        } else {
            // Nivel 1 u otros niveles: usar el boss goblin predeterminado
            miBoss.cargarTexturas("resources/enemigos y monedas/goblin/Idle.png", 4, 0.15f);
            miBoss.cargarTexturaAtaque("resources/enemigos y monedas/goblin/Attack.png", 8, 0.08f);
            miBoss.cargarTexturaAtaque2("resources/enemigos y monedas/goblin/Attack2.png", 8, 0.07f);
            miBoss.cargarTexturaHit("resources/enemigos y monedas/goblin/Take Hit.png", 4, 0.1f);
            miBoss.cargarTexturaRun("resources/enemigos y monedas/goblin/Run.png", 8, 0.1f);
            miBoss.cargarTexturaDeath("resources/enemigos y monedas/goblin/Death.png", 4, 0.15f);
        }        
        float compensacionY = 110.f;
        if (rutaTmx.find("nivel2") != std::string::npos) {
            compensacionY = 125.f; // ajuste para nivel 2 (seta)
        }
        miBoss.setPosition(ent.posicion.x, ent.posicion.y - compensacionY);

        //QUITAR ESTO MÁS TARDE, SOLO PARA TESTEAR EL BOSS
        /*
        float debugX = ent.posicion.x - 100.f;
        float debugY = ent.posicion.y;
        
        // 2. Movemos al muñeco
        jugador.setPosition(debugX, debugY);
        
        // 3. ¡IMPORTANTE! Guardamos esto como checkpoint para que, si te mata, 
        // revivas ahí mismo y no al principio del mapa.
        checkpointActual = sf::Vector2f(debugX, debugY);
        */
        
        
        
    }
}

// ─── Resto de métodos sin cambios estructurales ────────────────────────────────

void World::resolverColisionesRecogibles() {
    sf::FloatRect hitboxJugador = jugador.getHitbox();

    for (auto& recogible : recogibles) {
        if (!recogible->estaActivo()) continue;

        if (seTocan(hitboxJugador, recogible->getHitbox())) {
            recogible->desactivar();

            // Distinguimos el efecto según el tipo concreto.
            // dynamic_cast es seguro aquí: si falla devuelve nullptr y no hacemos nada.
            if (dynamic_cast<Moneda*>(recogible.get())) {
                monedasRecogidas++;
            } else {
                // Nectar (y cualquier otro recogible que cure al jugador)
                int v = Juego::getInstance().getVidas();
                if (v < 5) Juego::getInstance().resetVidas(v + 1);
                vidasJugador = Juego::getInstance().getVidas();
            }
        }
    }
}

int World::getMonedasRecogidas() const {
    return monedasRecogidas;
}

int World::getEnemigosDerrotados() const {
    return enemigosDerrotados;
}

void World::resolverColisionesCombate(float dt) {
    (void)dt;
    sf::FloatRect hitboxJugador = jugador.getHitbox();

    for (EnemigoSimple& enemigo : enemigos) {
        if (!enemigo.vivo) continue;

        sf::FloatRect gbEnemigo = enemigo.sprite.getGlobalBounds();
        sf::FloatRect hitboxEnemigo(gbEnemigo.left + 4.f, gbEnemigo.top + 4.f,
                                    gbEnemigo.width - 8.f, gbEnemigo.height - 8.f);
        if (seTocan(hitboxJugador, hitboxEnemigo) && temporizadorInvulnerable <= 0.0f) {
            Juego::getInstance().restarVida();
            vidasJugador = Juego::getInstance().getVidas();
            temporizadorInvulnerable = 0.5f;
            temporizadorParpadeoAgua = 0.5f;
            acumuladorParpadeoAgua  = 0.0f;
            jugadorVisible          = false;
            jugador.activarHurt(0.6f);

            if (enemigo.sprite.getPosition().x >= jugador.getHitbox().left)
                jugador.getFisicas().vel.x = -220.0f;
            else
                jugador.getFisicas().vel.x = 220.0f;
            jugador.getFisicas().vel.y = -220.0f;
        }
    }

    for (PeligroSimple& peligro : peligros) {
        if (!peligro.activo) continue;

        if (seTocan(hitboxJugador, peligro.sprite.getGlobalBounds()) && temporizadorInvulnerable <= 0.0f) {
            Juego::getInstance().restarVida();
            vidasJugador = Juego::getInstance().getVidas();
            temporizadorInvulnerable = 1.0f;
            jugador.activarHurt(0.6f);
            jugador.getFisicas().vel.y = -260.0f;
        }
    }

    for (auto& proyectil : proyectiles) {
        if (!proyectil->estaVivo()) continue;

        for (EnemigoSimple& enemigo : enemigos) {
            if (!enemigo.vivo) continue;

            if (seTocan(proyectil->getHitbox(), enemigo.sprite.getGlobalBounds())) {
                proyectil->update(10.0f);
                enemigo.vivo = false;
                enemigosDerrotados++;
                break;
            }
        }
    }

    if (jugador.estaAtacando()) {
        sf::FloatRect hitboxMelee = jugador.getHitboxAtaque();
        for (EnemigoSimple& enemigo : enemigos) {
            if (!enemigo.vivo) continue;
            if (seTocan(hitboxMelee, enemigo.sprite.getGlobalBounds())) {
                enemigo.vivo = false;
                enemigosDerrotados++;
            }
        }

        if (bossInicializado && miBoss.estaVivo() && seTocan(hitboxMelee, miBoss.getHitbox())) {
            miBoss.recibirDanyo(1); // Le mandamos 1 de daño
        }
    }

    // --- DAÑO POR CONTACTO CON EL CUERPO DEL BOSS ---
    // Si el jugador toca la hitbox del boss, recibe daño como con un enemigo normal.
    if (bossInicializado && miBoss.estaVivo() &&
        seTocan(hitboxJugador, miBoss.getHitbox()) &&
        temporizadorInvulnerable <= 0.0f) {

        Juego::getInstance().restarVida();
        vidasJugador = Juego::getInstance().getVidas();
        temporizadorInvulnerable = 0.5f;
        temporizadorParpadeoAgua = 0.5f;
        acumuladorParpadeoAgua = 0.0f;
        jugadorVisible = false;
        jugador.activarHurt(0.6f);

        float direccion = (jugador.getHitbox().left < miBoss.getHitbox().left) ? -1.f : 1.f;
        jugador.getFisicas().vel.x = direccion * 220.0f;
        jugador.getFisicas().vel.y = -220.0f;
    }

    // --- COLISIÓN CON EL ATAQUE DEL BOSS ---
    // Si el ataque está en sus frames activos Y toca al jugador Y el jugador no es invulnerable ahora mismo
    if (bossInicializado && miBoss.estaVivo() &&
        miBoss.isHitboxAtaqueActiva() && 
        seTocan(miBoss.getHitboxAtaque(), jugador.getHitbox()) && 
        temporizadorInvulnerable <= 0.0f) {
        
        // 1. ¡Quitamos vida!
        Juego::getInstance().restarVida();
        
        // 2. Actualizamos tus variables locales de vida para que el HUD se entere
        vidasJugador = Juego::getInstance().getVidas();

        // 3. Disparamos la animación de hurt del jugador, igual que con enemigos normales
        jugador.activarHurt(0.6f);
        
        // 4. Le damos al jugador un tiempo de invulnerabilidad para que no muera en un frame
        temporizadorInvulnerable = 1.5f; 
        temporizadorParpadeoAgua = 1.5f;
        jugadorVisible = false;

        // 5. (Opcional) Un pequeño empujón (Knockback) para que el jugador salga volando al recibir el tajo
        float direccion = (jugador.getHitbox().left < miBoss.getHitbox().left) ? -1.f : 1.f;
        jugador.getFisicas().vel.x = direccion * 400.0f; // Lo manda lejos
        jugador.getFisicas().vel.y = -300.0f;           // Lo manda un poco arriba
    }

    if (vidasJugador < 0) vidasJugador = 0;
}

void World::actualizarDisparo(float dt) {
    if (enfriamientoDisparo > 0.0f) {
        enfriamientoDisparo -= dt;
    }

    bool teclaDisparo = sf::Keyboard::isKeyPressed(sf::Keyboard::R);
    bool disparoNuevo = teclaDisparo && !teclaDisparoAnterior;
    teclaDisparoAnterior = teclaDisparo;

    if (!disparoNuevo || enfriamientoDisparo > 0.0f) {
        return;
    }

    sf::FloatRect hitboxJugador = jugador.getHitbox();
    float centroX = hitboxJugador.left + hitboxJugador.width * 0.5f;
    float centroY = hitboxJugador.top + hitboxJugador.height * 0.5f;
    bool mirandoDerecha = jugador.getMirandoDerecha();

    int direccion = mirandoDerecha ? 1 : -1;
    
    float offsetX = mirandoDerecha ? hitboxJugador.width * 0.4f : -hitboxJugador.width * 0.4f;
    float posXProyectil = centroX + offsetX;
    auto nuevoProyectil = std::make_shared<Proyectil>(posXProyectil, centroY, direccion);
    proyectiles.push_back(nuevoProyectil);

    enfriamientoDisparo = 0.35f;
}

void World::actualizarEnemigos(float dt) {
    for (EnemigoSimple& enemigo : enemigos) {
        if (!enemigo.vivo) continue;

        // --- Gravedad vertical ---
        enemigo.velY += kSlimeGravedad * dt;
        if (enemigo.velY > kSlimeVelYMax) enemigo.velY = kSlimeVelYMax;

        float moverY = enemigo.velY * dt;
        if (colisiones.verificarColision(enemigo.sprite, 0.f, moverY)) {
            float paso = (moverY > 0) ? 1.f : -1.f;
            float avanzado = 0.f;
            while (std::abs(avanzado) < std::abs(moverY)) {
                if (colisiones.verificarColision(enemigo.sprite, 0.f, paso)) break;
                enemigo.sprite.move(0.f, paso);
                avanzado += std::abs(paso);
            }
            enemigo.velY = 0.f;
        } else {
            enemigo.sprite.move(0.f, moverY);
        }

        // --- Movimiento horizontal con rebote en paredes y detección de borde ---
        float moverX = enemigo.velocidad.x * dt;

        {
            sf::FloatRect b = enemigo.sprite.getGlobalBounds();
            float sondaX = (moverX > 0) ? b.left + b.width + 1.f : b.left - 1.f;
            sf::FloatRect sonda(sondaX, b.top + b.height, 2.f, 2.f);
            if (!colisiones.verificarColisionRect(sonda)) {
                enemigo.velocidad.x *= -1.0f;
                moverX = enemigo.velocidad.x * dt;
            }
        }

        if (colisiones.verificarColision(enemigo.sprite, moverX, 0.f)) {
            enemigo.velocidad.x *= -1.0f;
            moverX = enemigo.velocidad.x * dt;
            if (colisiones.verificarColision(enemigo.sprite, moverX, 0.f)) moverX = 0.f;
        }
        enemigo.sprite.move(moverX, 0.f);

        // --- Animación ---
        enemigo.timerAnim += dt;
        if (enemigo.timerAnim >= kSlimeFrameDt) {
            enemigo.timerAnim -= kSlimeFrameDt;
            enemigo.frameAnim = (enemigo.frameAnim + 1) % kSlimeFrames;
        }

        int fx = enemigo.frameAnim * kSlimeFrameW;
        if (enemigo.velocidad.x > 0)
            enemigo.sprite.setTextureRect(sf::IntRect(fx, 0, kSlimeFrameW, kSlimeFrameH));
        else
            enemigo.sprite.setTextureRect(sf::IntRect(fx + kSlimeFrameW, 0, -kSlimeFrameW, kSlimeFrameH));
    }
}

void World::actualizarProyectiles(float dt) {
    for (auto& proyectil : proyectiles) {
        if (!proyectil->estaVivo()) continue;
        proyectil->update(dt);
        // Si choca con el mapa, destruir el proyectil
        if (colisiones.verificarColisionRect(proyectil->getHitbox())) {
            proyectil->update(10.0f); // fuerza tiempoDeVida a negativo → muere
        }
    }

    proyectiles.erase(
        std::remove_if(proyectiles.begin(), proyectiles.end(),
                       [](const std::shared_ptr<Proyectil>& p) { return !p->estaVivo(); }),
        proyectiles.end());
}

void World::actualizarPlataformasRompibles(float dt) {
    sf::FloatRect hitbox = jugador.getHitbox();
    float playerBottom = hitbox.top + hitbox.height;

    for (PlataformaRompible& p : plataformasRompibles) {
        if (p.rota) {
            p.timerRegeneracion -= dt;
            if (p.timerRegeneracion <= 0.f) {
                p.rota = false;
                p.pisadas = 0;
                p.jugadorEncimaAntes = false;
                p.timerRegeneracion = 0.f;
                colisiones.restaurarPlataforma(p.indice);
                mapa.restaurarTiles(p.tilesOriginales);
                p.visual.setFillColor(sf::Color::Transparent);
                p.visual.setOutlineColor(sf::Color(255, 160, 0, 180));
            }
            continue;
        }

        bool enEncima =
            (playerBottom >= p.rect.top - 2.f) &&
            (playerBottom <= p.rect.top + 5.f) &&
            (hitbox.left + hitbox.width > p.rect.left + 2.f) &&
            (hitbox.left < p.rect.left + p.rect.width - 2.f);

        if (enEncima && !p.jugadorEncimaAntes) {
            p.pisadas++;
            if (p.pisadas >= 2) {
                p.rota = true;
                p.timerRegeneracion = 3.f;
                colisiones.romperPlataforma(p.indice);
                mapa.borrarTilesEnArea(p.rect);
            } else {
                p.visual.setFillColor(sf::Color(255, 60, 0, 120));
                p.visual.setOutlineColor(sf::Color(255, 0, 0, 230));
            }
        }
        p.jugadorEncimaAntes = enEncima;
    }
}

bool World::seTocan(const sf::FloatRect& a, const sf::FloatRect& b) const {
    return a.intersects(b);
}

void World::actualizarCheckpoint() {
    sf::FloatRect checkpointTocado;
    if (colisiones.obtenerCheckpointTocado(jugador.getHitbox(), checkpointTocado)) {
        checkpointActual = sf::Vector2f(checkpointTocado.left, checkpointTocado.top - kRespawnOffsetY);
    }
}

void World::aplicarRespawnCheckpoint() {
    jugador.getFisicas().vel = sf::Vector2f(0.0f, 0.0f);
    jugador.getFisicas().saltosRestantes = 2;
    jugador.getFisicas().teclaSaltoAnterior = false;
    jugador.setPosition(checkpointActual.x, checkpointActual.y);

    temporizadorParpadeoAgua = kDuracionParpadeoAgua;
    acumuladorParpadeoAgua = 0.0f;
    jugadorVisible = false;
}