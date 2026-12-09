#include "Boss.h"
#include <iostream>

Boss::Boss() {
    vidas = 5;
    estadoActual = EstadoBoss::Idle;
    temporizadorEstado = 0.0f;
    frameActual = 0;
    tiempoAnim = 0.0f;
    mirandoDerecha = false; // Por defecto, el Boss mira a la derecha
    enfriamientoAtaque = 0.0f;
    temporizadorInvulnerable = 0.0f;
    animacionMuerteTerminada = false;
    framesIdle = 1;
    frameTimeIdle = 0.1f;
    framesAtaque = 1;
    frameTimeAtaque = 0.1f;
    framesAtaque2 = 1;
    frameTimeAtaque2 = 0.1f;
    framesHit = 1;
    frameTimeHit = 0.1f;
    framesRun = 1;
    frameTimeRun = 0.1f;
    framesDeath = 1;
    frameTimeDeath = 0.1f;
    anchoFrame = 1;
    altoFrame = 1;
    sprite.setColor(sf::Color::White);
    // ... lo demás igual
}

Boss::~Boss() {}

void Boss::cargarTexturas(const std::string& rutaIdle, int numFrames, float tiempoPorFrame) {
    if (!texturaIdle.loadFromFile(rutaIdle)) {
        std::cerr << "✗ ERROR: No se encuentra la textura del Boss: " << rutaIdle << std::endl;
        return;
    }
    
    framesIdle = numFrames;
    frameTimeIdle = tiempoPorFrame;
    
    // Calculamos cuánto mide un solo fotograma
    anchoFrame = texturaIdle.getSize().x / framesIdle;
    altoFrame = texturaIdle.getSize().y;

    sprite.setTexture(texturaIdle);
    sprite.setTextureRect(sf::IntRect(0, 0, anchoFrame, altoFrame));
    
    // Opcional: Hacerlo más grande si el sprite original es enano
    sprite.setScale(1.5f, 1.5f); 
}

void Boss::cargarTexturaAtaque(const std::string& ruta, int numFrames, float tiempoPorFrame) {
    if (!texturaAtaque.loadFromFile(ruta)) {
        std::cerr << "✗ ERROR: No se encuentra la textura de Ataque: " << ruta << std::endl;
        return;
    }
    framesAtaque = numFrames;
    frameTimeAtaque = tiempoPorFrame;
}

void Boss::cargarTexturaAtaque2(const std::string& ruta, int numFrames, float tiempoPorFrame) {
    if (!texturaAtaque2.loadFromFile(ruta)) {
        std::cerr << "✗ ERROR: No se encuentra la textura de Ataque 2: " << ruta << std::endl;
        return;
    }
    framesAtaque2 = numFrames;
    frameTimeAtaque2 = tiempoPorFrame;
}

void Boss::cargarTexturaHit(const std::string& ruta, int numFrames, float tiempoPorFrame) {
    if (!texturaHit.loadFromFile(ruta)) {
        std::cerr << "✗ ERROR: No se encuentra la textura de Hit del Boss: " << ruta << std::endl;
        return;
    }
    framesHit = numFrames;
    frameTimeHit = tiempoPorFrame;
}

void Boss::cargarTexturaDeath(const std::string& ruta, int numFrames, float tiempoPorFrame) {
    if (!texturaDeath.loadFromFile(ruta)) {
        std::cerr << "✗ ERROR: No se encuentra textura Death: " << ruta << std::endl;
        return;
    }
    framesDeath = numFrames;
    frameTimeDeath = tiempoPorFrame;
}

void Boss::setPosition(float x, float y) {
    motorFisicas.pos = sf::Vector2f(x, y);
    posAnterior = motorFisicas.pos;
    sprite.setPosition(x, y);
}

void Boss::actualizar(float dt, const ColisionMapa& colisiones, const sf::FloatRect& hitboxJugador) {
    posAnterior = motorFisicas.pos;

    // ==========================================
    // ¿ESTÁ TIESO?
    // ==========================================
    if (estadoActual == EstadoBoss::Muerto) {

        if (temporizadorInvulnerable > 0.0f) {
            temporizadorInvulnerable -= dt; // Bajamos el cronómetro de 1.5 segundos
        } else {
            sprite.setColor(sf::Color(100, 100, 100)); // ¡Se tiñe solo cuando se acaba el tiempo!
        }
        if (!animacionMuerteTerminada) {
            sprite.setTexture(texturaDeath);
            tiempoAnim += dt;
            if (tiempoAnim >= frameTimeDeath) {
                tiempoAnim -= frameTimeDeath;
                frameActual++;
                
                // Si llega al final de la animación de muerte...
                if (frameActual >= framesDeath) {
                    frameActual = framesDeath - 1; // Se queda congelado en el último fotograma (tirado)
                    animacionMuerteTerminada = true;
                }
            }
            
            // Orientar el cadáver para que caiga hacia atrás de forma natural
            if (mirandoDerecha) {
                sprite.setTextureRect(sf::IntRect(frameActual * anchoFrame, 0, anchoFrame, altoFrame));
            } else {
                sprite.setTextureRect(sf::IntRect((frameActual * anchoFrame) + anchoFrame, 0, -anchoFrame, altoFrame));
            }
        }
        
        // ¡MUY IMPORTANTE! Salimos de la función aquí para que no siga pensando
        return; 
    }

    if (enfriamientoAtaque > 0.0f) {
        enfriamientoAtaque -= dt;
    }

    if (temporizadorInvulnerable > 0.0f) {
        temporizadorInvulnerable -= dt;
    }

    // ==========================================
    // CEREBRO DEL BOSS (IA y Decisiones)
    // ==========================================

    EstadoBoss estadoAnterior = estadoActual; // Para detectar cambios de estado

    float centroJugadorX = hitboxJugador.left + (hitboxJugador.width / 2.0f);
    float centroBossX = getHitbox().left + (getHitbox().width / 2.0f);

    // Calculamos a qué distancia está el jugador (en el eje X)
    float distanciaX = centroJugadorX - centroBossX;
    float distanciaAbsoluta = std::abs(distanciaX);

    if (estadoActual == EstadoBoss::Idle || estadoActual == EstadoBoss::Caminando) {
        
        mirandoDerecha = (distanciaX > 0); // Siempre te mira a la cara

        // 1. Rango de Ataque (Muy cerca)
        if (distanciaAbsoluta < 60.f) {
            if (enfriamientoAtaque <= 0.0f) {
                // Si puede atacar, ataca
                estadoActual = EstadoBoss::AtacandoMelee;
                frameActual = 0;
                tiempoAnim = 0.0f;
            } else {
                // Si el ataque está en cooldown, se queda quieto esperando
                estadoActual = EstadoBoss::Idle;
            }
        } 
        // 2. Rango de Persecución (Distancia media)
        else if (distanciaAbsoluta < 300.f) {
            estadoActual = EstadoBoss::Caminando;
        } 
        // 3. Fuera de rango (Muy lejos)
        else {
            estadoActual = EstadoBoss::Idle;
        }
    }

    if (estadoActual != estadoAnterior) {
        frameActual = 0;
        tiempoAnim = 0.0f;
    }

    // ==========================================
    // REPRODUCCIÓN DE ANIMACIONES
    // ==========================================

    // --- ESTADO: IDLE ---
    if (estadoActual == EstadoBoss::Idle) {
        sprite.setTexture(texturaIdle);
        tiempoAnim += dt;
        if (tiempoAnim >= frameTimeIdle) {
            tiempoAnim -= frameTimeIdle;
            frameActual = (frameActual + 1) % framesIdle; 
        }
    }
    // --- ESTADO: CAMINANDO ---
    else if (estadoActual == EstadoBoss::Caminando) {
        sprite.setTexture(texturaRun);
        tiempoAnim += dt;
        if (tiempoAnim >= frameTimeRun) {
            tiempoAnim -= frameTimeRun;
            frameActual = (frameActual + 1) % framesRun; 
        }
    }
    
    // --- ESTADO: ATACANDO MELEE ---
    else if (estadoActual == EstadoBoss::AtacandoMelee) {
        sprite.setTexture(texturaAtaque); // Cambiamos al PNG de la espada

        tiempoAnim += dt;
        if (tiempoAnim >= frameTimeAtaque) {
            tiempoAnim -= frameTimeAtaque;
            frameActual++; 

            // Si termina el tajo (llega al frame 8)...
            if (frameActual >= framesAtaque) {
                estadoActual = EstadoBoss::Idle; // Vuelve a estar quieto
                frameActual = 0;
                enfriamientoAtaque = 3.0f;
            }
        }

        // Dibujamos usando el anchoFrame GENERAL (gracias a tu descubrimiento)
        if (estadoActual == EstadoBoss::AtacandoMelee) {
            if (mirandoDerecha) {
                sprite.setTextureRect(sf::IntRect(frameActual * anchoFrame, 0, anchoFrame, altoFrame));
            } else {
                sprite.setTextureRect(sf::IntRect((frameActual * anchoFrame) + anchoFrame, 0, -anchoFrame, altoFrame));
            }
        }
    }
    
    // --- ESTADO: RECIBIENDO DAÑO ---
    else if (estadoActual == EstadoBoss::RecibiendoDanyo) {
        sprite.setTexture(texturaHit); 

        tiempoAnim += dt;
        if (tiempoAnim >= frameTimeHit) {
            tiempoAnim -= frameTimeHit;
            frameActual++; 

            // Si termina la animación de dolor (llega al frame 4)...
            if (frameActual >= framesHit) {
                estadoActual = EstadoBoss::AtacandoSecundario; // Vuelve a estar quieto/preparado
                frameActual = 0;
                tiempoAnim = 0.0f;
            }
        }

        if (estadoActual == EstadoBoss::RecibiendoDanyo) {
            if (mirandoDerecha) {
                sprite.setTextureRect(sf::IntRect(frameActual * anchoFrame, 0, anchoFrame, altoFrame));
            } else {
                sprite.setTextureRect(sf::IntRect((frameActual * anchoFrame) + anchoFrame, 0, -anchoFrame, altoFrame));
            }
        }
    }

    // --- ESTADO: ATACANDO SECUNDARIO (VOLTERETA) ---
    else if (estadoActual == EstadoBoss::AtacandoSecundario) {
        sprite.setTexture(texturaAtaque2); 

        tiempoAnim += dt;
        if (tiempoAnim >= frameTimeAtaque2) {
            tiempoAnim -= frameTimeAtaque2;
            frameActual++; 

            // Cuando termina el contraataque...
            if (frameActual >= framesAtaque2) {
                estadoActual = EstadoBoss::Idle; // Ahora sí descansa
                frameActual = 0;
                enfriamientoAtaque = 1.0f; // Reiniciamos su reloj de ataques normales
            }
        }

        if (estadoActual == EstadoBoss::AtacandoSecundario) {
            if (mirandoDerecha) {
                sprite.setTextureRect(sf::IntRect(frameActual * anchoFrame, 0, anchoFrame, altoFrame));
            } else {
                sprite.setTextureRect(sf::IntRect((frameActual * anchoFrame) + anchoFrame, 0, -anchoFrame, altoFrame));
            }
        }
    }

    if (estadoActual == EstadoBoss::Idle || estadoActual == EstadoBoss::Caminando) {
        if (mirandoDerecha) {
            sprite.setTextureRect(sf::IntRect(frameActual * anchoFrame, 0, anchoFrame, altoFrame));
        } else {
            sprite.setTextureRect(sf::IntRect((frameActual * anchoFrame) + anchoFrame, 0, -anchoFrame, altoFrame));
        }
    }

    // ==========================================
    // FÍSICAS Y GRAVEDAD DEL BOSS
    // ==========================================
    
    float moverX = 0.f;
    if (estadoActual == EstadoBoss::Caminando) {
        float velocidadMovimiento = 110.f; // Ajusta esto para hacerlo más rápido o más lento
        moverX = (mirandoDerecha ? velocidadMovimiento : -velocidadMovimiento) * dt;
        
        // Comprobar paredes (Colisión Predictiva Horizontal)
        sf::FloatRect hitboxFuturaX = getHitbox();
        hitboxFuturaX.left += moverX;

        hitboxFuturaX.height -= 2.f;
        
        if (colisiones.verificarColisionRect(hitboxFuturaX)) {
            moverX = 0.f; // Si se choca con un muro, se para en seco
        } else {
            motorFisicas.pos.x += moverX;
        }
    }
    
    sprite.setPosition(motorFisicas.pos.x, motorFisicas.pos.y);
}



void Boss::cargarTexturaRun(const std::string& ruta, int numFrames, float tiempoPorFrame) {
    if (!texturaRun.loadFromFile(ruta)) {
        std::cerr << "✗ ERROR: No se encuentra la textura de Run: " << ruta << std::endl;
        return;
    }
    framesRun = numFrames;
    frameTimeRun = tiempoPorFrame;
}

void Boss::recibirDanyo(int cantidad) {
    // Si ya le acabamos de pegar o está haciendo la animación de daño, lo ignoramos
    if (temporizadorInvulnerable > 0.0f || estadoActual == EstadoBoss::RecibiendoDanyo || !estaVivo() || estadoActual == EstadoBoss::AtacandoSecundario) {
        return; 
    }

    vidas -= cantidad;
    
    if (vidas <= 0) {
        // estadoActual = EstadoBoss::Muerto; (Ya programaremos su muerte luego)
        estadoActual = EstadoBoss::Muerto;
        frameActual = 0;
        tiempoAnim = 0.0f;
        
        animacionMuerteTerminada = false; // Reiniciamos la animación de muerte por si acaso

        temporizadorInvulnerable = 1.5f;
    } else {
        // Cambiamos al estado de dolor
        estadoActual = EstadoBoss::RecibiendoDanyo;
        frameActual = 0;
        tiempoAnim = 0.0f;
        temporizadorInvulnerable = 1.5f;
        // Cancelamos su ataque si le pegamos justo cuando iba a atacar
        enfriamientoAtaque = 3.0f; 
    }
}

void Boss::dibujar(sf::RenderWindow& ventana, float percentTick) {
    sf::Vector2f interpPos;
    interpPos.x = posAnterior.x * (1.0f - percentTick) + motorFisicas.pos.x * percentTick;
    interpPos.y = posAnterior.y * (1.0f - percentTick) + motorFisicas.pos.y * percentTick;

    sprite.setPosition(interpPos);
    ventana.draw(sprite);
}

sf::FloatRect Boss::getHitbox() const {
    sf::FloatRect bounds = sprite.getGlobalBounds();

    // Vamos a recortar los bordes para ajustarnos al cuerpo real
    // Estos valores dependen de tu sprite, ve probando:
    float recorteX = bounds.width * 0.4f;  // Quitamos el 30% de cada lado
    float recorteY = bounds.height * 0.4f; // Quitamos el 15% de arriba y abajo

    float offsetY = 16.f;

    return sf::FloatRect(
        bounds.left + recorteX, 
        bounds.top + recorteY + offsetY, 
        bounds.width - (recorteX * 2.f), 
        bounds.height - (recorteY * 2.f)
    );
}

// 1. ¿CUÁNDO ESTÁ ACTIVA?
bool Boss::isHitboxAtaqueActiva() const {
    bool ataqueNormal = (estadoActual == EstadoBoss::AtacandoMelee) && (frameActual >= framesAtaque - 2);
    bool ataqueSecundario = (estadoActual == EstadoBoss::AtacandoSecundario) && (frameActual >= framesAtaque2 - 2);
    
    return ataqueNormal || ataqueSecundario;
}

// 2. ¿DÓNDE ESTÁ Y CUÁNTO MIDE?
sf::FloatRect Boss::getHitboxAtaque() const {
    sf::FloatRect cuerpo = getHitbox();

    // --- CAJA PARA EL ATAQUE 2 (VOLTERETA FRONTAL) ---
    if (estadoActual == EstadoBoss::AtacandoSecundario) {
        float anchoAtaque = 100.f; // Cuánto de largo es el espadazo hacia adelante
        
        float empujeLateral = 0.f;

        if (mirandoDerecha) {
            // Si mira a la derecha, la caja nace en la espalda/centro y sale hacia la derecha
            return sf::FloatRect(
                cuerpo.left + (cuerpo.width / 2.f) + empujeLateral, 
                cuerpo.top, 
                anchoAtaque, 
                cuerpo.height
            );
        } else {
            // Si mira a la izquierda, la caja sale hacia la izquierda
            return sf::FloatRect(
                cuerpo.left + (cuerpo.width / 2.f) - anchoAtaque - empujeLateral, 
                cuerpo.top, 
                anchoAtaque, 
                cuerpo.height
            );
        }
    } 
    // --- CAJA PARA EL ATAQUE 1 (EL BÁSICO A LOS DOS LADOS) ---
    else {
        float alcanceExtra = 35.f; 
        return sf::FloatRect(
            cuerpo.left - alcanceExtra, 
            cuerpo.top, 
            cuerpo.width + (alcanceExtra * 2.f), 
            cuerpo.height
        );
    }
}