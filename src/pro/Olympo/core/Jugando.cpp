#include "Jugando.h"
#include "Pausa.h" // Para poder crear el menú de pausa
#include "Juego.h"
#include "Resultados.h"
#include <iostream>
#include <algorithm>
#include <sstream>
#include <cctype>

namespace {
std::string trimTexto(const std::string& texto) {
    std::size_t inicio = 0;
    while (inicio < texto.size() && std::isspace(static_cast<unsigned char>(texto[inicio])) != 0) {
        ++inicio;
    }
    if (inicio == texto.size()) {
        return "";
    }
    std::size_t fin = texto.size() - 1;
    while (fin > inicio && std::isspace(static_cast<unsigned char>(texto[fin])) != 0) {
        --fin;
    }
    return texto.substr(inicio, fin - inicio + 1);
}

std::string extraerNombreNPC(const std::string& texto) {
    const std::size_t dosPuntos = texto.find(':');
    if (dosPuntos == std::string::npos) {
        return texto;
    }
    return trimTexto(texto.substr(0, dosPuntos));
}

std::vector<std::string> partirDialogo(const std::string& texto, std::size_t maxChars) {
    std::vector<std::string> partes;
    std::string actual;

    for (char c : texto) {
        actual.push_back(c);
        if (c == '.' || c == '!' || c == '?') {
            std::string trozo = trimTexto(actual);
            if (!trozo.empty()) {
                partes.push_back(trozo);
            }
            actual.clear();
        }
    }

    std::string remanente = trimTexto(actual);
    if (!remanente.empty()) {
        partes.push_back(remanente);
    }

    if (partes.empty()) {
        std::string limpio = trimTexto(texto);
        if (!limpio.empty()) {
            partes.push_back(limpio);
        }
    }

    std::vector<std::string> resultado;
    for (const std::string& parte : partes) {
        if (parte.size() <= maxChars) {
            resultado.push_back(parte);
            continue;
        }

        std::istringstream iss(parte);
        std::string palabra;
        std::string linea;
        while (iss >> palabra) {
            if (linea.empty()) {
                linea = palabra;
            } else if (linea.size() + 1 + palabra.size() <= maxChars) {
                linea += " " + palabra;
            } else {
                resultado.push_back(linea);
                linea = palabra;
            }
        }
        if (!linea.empty()) {
            resultado.push_back(linea);
        }
    }

    return resultado;
}

std::string envolverTexto(const std::string& texto, sf::Text& plantilla, float maxWidth) {
    std::istringstream iss(texto);
    std::string palabra;
    std::string linea;
    std::string resultado;

    while (iss >> palabra) {
        std::string prueba = linea.empty() ? palabra : linea + " " + palabra;
        plantilla.setString(prueba);
        if (plantilla.getLocalBounds().width > maxWidth && !linea.empty()) {
            if (!resultado.empty()) {
                resultado += "\n";
            }
            resultado += linea;
            linea = palabra;
        } else {
            linea = prueba;
        }
    }

    if (!linea.empty()) {
        if (!resultado.empty()) {
            resultado += "\n";
        }
        resultado += linea;
    }

    return resultado;
}

bool cargarFuenteDialogo(sf::Font& fuente) {
    // Prefer the project-provided font
    if (fuente.loadFromFile("resources/Salmon Typewriter 9 Regular.ttf")) {
        return true;
    }
    // Fall back to common system monospace fonts
    if (fuente.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf")) {
        return true;
    }
    if (fuente.loadFromFile("/usr/share/fonts/truetype/noto/NotoSansMono-Regular.ttf")) {
        return true;
    }
    if (fuente.loadFromFile("/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf")) {
        return true;
    }
    // Last resort: original retro font if present
    return fuente.loadFromFile("resources/Retro Pixel.otf");
}
}

Jugando::Jugando(const std::string& rutaNivel) {
    mundo = nullptr;
    hud = nullptr;
    menuPausa = nullptr;
    pausado = false;
    rutaNivelActivo = rutaNivel;
}

void Jugando::entrar() {
    mundo = std::make_unique<World>();
    mundo->cargarNivel(rutaNivelActivo);

    mundo->getPlayer().actualizarCamara(
        mundo->getMapWidthTiles(),
        mundo->getMapHeightTiles(),
        mundo->getTileSize(),
        0.0f
    ); // Configura la cámara al entrar

    hud = std::make_unique<HUD>(1920.f, 1080.f); // Crea el HUD al entrar
    menuPausa = std::make_unique<Pausa>(this); // Crea el menú de pausa al entrar

    Juego::getInstance().detenerMusica();
    if (rutaNivelActivo.find("nivel 2") != std::string::npos || rutaNivelActivo.find("nivel2") != std::string::npos) {
        Juego::getInstance().cargarMusica("resources/nivel 2/musica_nivel2.mp3");
    } else if (rutaNivelActivo.find("nivel 3") != std::string::npos || rutaNivelActivo.find("nivel3") != std::string::npos) {
        Juego::getInstance().cargarMusica("resources/nivel3/musica_nivel3.mp3");
    } else {
        Juego::getInstance().cargarMusica("resources/nivel 1/musica_nivel1.mp3");
    }


    //Fuente y texto para el diálogo de muerte
    if (!cargarFuenteDialogo(fuente)) {
        // Si no carga la fuente, seguimos con la fuente por defecto sin logs
    }
    else{
        textoMuerte.setFont(fuente);
        textoMuerte.setCharacterSize(36);
        textoMuerte.setFillColor(sf::Color::White);
        textoMuerte.setOutlineColor(sf::Color::Black);
        textoMuerte.setOutlineThickness(2.f);

        textoNPC.setFont(fuente);
        textoNPC.setCharacterSize(16);
        textoNPC.setFillColor(sf::Color::Black);
        textoNPC.setOutlineColor(sf::Color::White);
        textoNPC.setOutlineThickness(1.5f);

        textoBotonDialogoNPC.setFont(fuente);
        textoBotonDialogoNPC.setCharacterSize(16);
        textoBotonDialogoNPC.setFillColor(sf::Color::Black);

        textoNombreNPC.setFont(fuente);
        textoNombreNPC.setCharacterSize(18);
        textoNombreNPC.setFillColor(sf::Color::White);
        textoNombreNPC.setOutlineColor(sf::Color::Black);
        textoNombreNPC.setOutlineThickness(1.5f);

        cuadroDialogoNPC.setFillColor(sf::Color(241, 229, 199, 240));
        cuadroDialogoNPC.setOutlineColor(sf::Color::Black);
        cuadroDialogoNPC.setOutlineThickness(3.f);

        nombreBoxNPC.setFillColor(sf::Color(92, 62, 107, 248));
        nombreBoxNPC.setOutlineColor(sf::Color::Black);
        nombreBoxNPC.setOutlineThickness(3.f);

            marcoRetratoNPC.setFillColor(sf::Color(245, 236, 210, 255));
        marcoRetratoNPC.setOutlineColor(sf::Color::Black);
            marcoRetratoNPC.setOutlineThickness(3.f);

        botonDialogoNPC.setFillColor(sf::Color(244, 206, 79));
        botonDialogoNPC.setOutlineColor(sf::Color::Black);
        botonDialogoNPC.setOutlineThickness(3.f);
        spriteRetratoNPC.setColor(sf::Color::White);
        
    }

    

}

void Jugando::actualizarTick(float dt) {
    if (mundo == nullptr) {
        return;
    }

    if (hud == nullptr) {
        return;
    }

    if (!pausado) {
        int vidasAntes = Juego::getInstance().getVidas(); //
        mundo->actualizar(dt / 1000.0f);
        int vidasAhora = Juego::getInstance().getVidas(); //

        if (vidasAhora < vidasAntes && vidasAhora > 0) {
            // 1. Elegir frase aleatoria
            int indice = rand() % frasesMuerte.size();
            textoMuerte.setString(frasesMuerte[indice]);

            // 2. Reposicionar (un poco más abajo del centro: 1080/2 + 150)
            sf::FloatRect bounds = textoMuerte.getLocalBounds();
            textoMuerte.setOrigin(bounds.width / 2.f, bounds.height / 2.f);
            textoMuerte.setPosition(1920.f / 2.f, (1080.f / 2.f) + 150.f);

            mostrarDialogoMuerte = true;
            temporizadorDialogo = 2500.f; // 2.5 segundos
        }

        // Manejar el tiempo que se muestra el diálogo
        if (mostrarDialogoMuerte) {
            temporizadorDialogo -= dt;
            if (temporizadorDialogo <= 0) {
                mostrarDialogoMuerte = false;
            }
        }

        // CADA TICK: El HUD le pregunta a Juego cuántas vidas quedan
        hud->actualizarVidas(Juego::getInstance().getVidas());
        hud->actualizarMonedas(mundo->getMonedasRecogidas());
        

        const std::string dialogoNPC = mundo->getDialogoNPC();
        const NPCStrategy* npcDialogoActual = mundo->getDialogoNPCActual();
        if (dialogoNPC.empty()) {
            dialogoNPCCompleto.clear();
            dialogoNPCPartes.clear();
            dialogoNPCIndice = 0;
            dialogoNPCOculto = false;
            retratoNPCVisible = false;
            rutaRetratoNPC.clear();
        } else if (dialogoNPCCompleto != dialogoNPC) {
            if (dialogosCompletados.count(dialogoNPC) == 0) {
                dialogoNPCCompleto = dialogoNPC;
                nombreNPCActual = extraerNombreNPC(dialogoNPCCompleto);
                rutaRetratoNPC = (npcDialogoActual != nullptr) ? npcDialogoActual->getRetratoRuta() : "";
                retratoNPCVisible = !rutaRetratoNPC.empty() && texturaRetratoNPC.loadFromFile(rutaRetratoNPC);
                if (retratoNPCVisible) {
                    spriteRetratoNPC.setTexture(texturaRetratoNPC, true);
                }
                dialogoNPCPartes = partirDialogo(dialogoNPCCompleto, 90);
                if (dialogoNPCPartes.empty()) {
                    dialogoNPCPartes.push_back(dialogoNPCCompleto);
                }
                dialogoNPCIndice = 0;
                dialogoNPCOculto = false;
            } else {
                dialogoNPCCompleto.clear();
                nombreNPCActual.clear();
            }
        }

        // Comprobar muerte para cambiar a escena de Resultados
        if (Juego::getInstance().getVidas() <= 0) {
            Juego::getInstance().cambiarEscena(new Resultados(1920.f, 1080.f, 0, rutaNivelActivo));
        } else {
            // Comprobar victoria (llegar al extremo derecho del mapa)
            sf::FloatRect bounds = mundo->getPlayer().getHitbox();
            float rightEdge = mundo->getMapWidthTiles() * mundo->getTileSize() - 50.0f;
            bool esNivel1 = rutaNivelActivo.find("nivel 1") != std::string::npos;
            bool esNivel2 = rutaNivelActivo.find("nivel 2") != std::string::npos || rutaNivelActivo.find("nivel2") != std::string::npos;

            // En los niveles 1 y 2 bloqueamos el borde derecho mientras el boss siga vivo
            if ((esNivel1 || esNivel2) && mundo->isBossVivo() && bounds.left >= rightEdge) {
                // Borde invisible del final del nivel 1 mientras el boss siga vivo
                mundo->getPlayer().setPosition(rightEdge - 1.0f, bounds.top);
                mundo->getPlayer().getFisicas().vel.x = 0.0f;
            }

            bool bloqueoPorBoss = (esNivel1 || esNivel2) && mundo->isBossVivo();

            if (!bloqueoPorBoss && bounds.left >= rightEdge) {
                int score = mundo->getMonedasRecogidas() * 100 + mundo->getEnemigosDerrotados() * 150;
                Juego::getInstance().cambiarEscena(new Resultados(1920.f, 1080.f, score, rutaNivelActivo));
            }
        }
    }

    if (pausado && menuPausa != nullptr) {
        menuPausa->actualizarTick(dt);
    }
}

void Jugando::manejarEventos(sf::RenderWindow& window, const sf::Event& event) {
    // Toggle pause with Escape
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
        if (pausado) {
            reanudarJuego();
        } else {
            pausado = true;
            if (menuPausa != nullptr) menuPausa->entrar();
        }
        return;
    }

    if (pausado) {
        if (menuPausa != nullptr) menuPausa->manejarEventos(window, event);
        return;
    } else {
        // Lógica para detectar clic en el botón de pausa del HUD
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::E) {
            if (mundo != nullptr && !dialogoNPCCompleto.empty() && !dialogoNPCOculto
                && !dialogoNPCPartes.empty() && dialogoNPCIndice < dialogoNPCPartes.size()) {
                if (dialogoNPCIndice + 1 < dialogoNPCPartes.size()) {
                    dialogoNPCIndice++;
                } else {
                    dialogoNPCOculto = true;
                    dialogosCompletados.insert(dialogoNPCCompleto);
                }
                return;
            }
        }

        if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
            if (mundo != nullptr && !dialogoNPCCompleto.empty() && !dialogoNPCOculto
                && !dialogoNPCPartes.empty() && dialogoNPCIndice < dialogoNPCPartes.size()) {
                sf::Vector2f mouseWorld = window.mapPixelToCoords(
                    sf::Mouse::getPosition(window),
                    mundo->getPlayer().getCamaraVista());
                if (botonDialogoNPC.getGlobalBounds().contains(mouseWorld)) {
                    if (dialogoNPCIndice + 1 < dialogoNPCPartes.size()) {
                        dialogoNPCIndice++;
                    } else {
                        dialogoNPCOculto = true;
                        dialogosCompletados.insert(dialogoNPCCompleto);
                    }
                    return;
                }
            }

            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window), window.getDefaultView());
            if (hud->getBotonPausa().contienePunto(mousePos)) {
                pausado = true; // ¡ACTIVAMOS PAUSA!
            }
        }
    }
}

void Jugando::dibujar(sf::RenderWindow& window, float percentTick) {
    if (mundo != nullptr) {
        // 1. Primero dibujamos el mundo (esto actualiza la posición del sprite del jugador por interpolación)
        mundo->dibujar(window, percentTick);
        window.setView(window.getDefaultView());

        if (!pausado && !dialogoNPCCompleto.empty() && !dialogoNPCOculto
            && !dialogoNPCPartes.empty() && dialogoNPCIndice < dialogoNPCPartes.size()) {
            const float guiW = window.getDefaultView().getSize().x;
            const float guiH = window.getDefaultView().getSize().y;
            const float boxW = std::min(1320.f, guiW * 0.8f);
            const float boxH = 250.f;
            const float boxX = (guiW - boxW) * 0.5f;
            const float boxY = guiH - boxH - 42.f;
            const float padding = 20.f;
            const float portraitSize = 220.f;
            const float portraitX = boxX + padding;
            const float portraitY = boxY + (boxH - portraitSize) * 0.5f;
            const float textX = portraitX + portraitSize + 36.f;
            const float textY = boxY + 48.f;
            const float buttonWidth = 138.f;
            const float buttonHeight = 34.f;

            const std::string textoEnvuelto = envolverTexto(
                dialogoNPCPartes[dialogoNPCIndice], textoNPC, boxW - (textX - boxX) - padding - 8.f);
            textoNPC.setString(textoEnvuelto);

            sf::FloatRect textoBounds = textoNPC.getLocalBounds();
            cuadroDialogoNPC.setSize(sf::Vector2f(boxW, boxH));
            cuadroDialogoNPC.setPosition(boxX, boxY);

            nombreBoxNPC.setSize(sf::Vector2f(190.f, 34.f));
            nombreBoxNPC.setPosition(boxX + 22.f, boxY - 14.f);

            textoNombreNPC.setString(nombreNPCActual);
            sf::FloatRect nombreBounds = textoNombreNPC.getLocalBounds();
            textoNombreNPC.setOrigin(
                nombreBounds.left + nombreBounds.width / 2.f,
                nombreBounds.top + nombreBounds.height / 2.f);
            textoNombreNPC.setPosition(
                nombreBoxNPC.getPosition().x + nombreBoxNPC.getSize().x / 2.f,
                nombreBoxNPC.getPosition().y + nombreBoxNPC.getSize().y / 2.f - 2.f);

            marcoRetratoNPC.setSize(sf::Vector2f(portraitSize, portraitSize));
            marcoRetratoNPC.setPosition(portraitX, portraitY);

            textoNPC.setOrigin(0.f, 0.f);
            textoNPC.setPosition(textX, textY - textoBounds.top);

            if (retratoNPCVisible) {
                const sf::Vector2u retratoSize = texturaRetratoNPC.getSize();
                if (retratoSize.x > 0 && retratoSize.y > 0) {
                    const float areaRetrato = portraitSize - 18.f;
                    const float escalaX = areaRetrato / static_cast<float>(retratoSize.x);
                    const float escalaY = areaRetrato / static_cast<float>(retratoSize.y);
                    const float escala = std::min(escalaX, escalaY);
                        spriteRetratoNPC.setScale(escala, escala);
                        // Center the sprite inside the portrait frame
                        const float spriteW = retratoSize.x * escala;
                        const float spriteH = retratoSize.y * escala;
                        const float spriteX = portraitX + (portraitSize - spriteW) * 0.5f;
                        const float spriteY = portraitY + (portraitSize - spriteH) * 0.5f;
                        spriteRetratoNPC.setPosition(spriteX, spriteY);
                }
            }

            botonDialogoNPC.setSize(sf::Vector2f(buttonWidth, buttonHeight));
            botonDialogoNPC.setPosition(boxX + boxW - buttonWidth - padding, boxY + boxH - buttonHeight - 14.f);

            textoBotonDialogoNPC.setString("E  Cerrar");
            sf::FloatRect botonBounds = textoBotonDialogoNPC.getLocalBounds();
            textoBotonDialogoNPC.setOrigin(
                botonBounds.left + botonBounds.width  / 2.f,
                botonBounds.top  + botonBounds.height / 2.f);
            textoBotonDialogoNPC.setPosition(
                botonDialogoNPC.getPosition().x + buttonWidth / 2.f,
                botonDialogoNPC.getPosition().y + buttonHeight / 2.f - 4.f);

            window.draw(cuadroDialogoNPC);
            window.draw(marcoRetratoNPC);
            if (retratoNPCVisible) {
                window.draw(spriteRetratoNPC);
            }
            window.draw(nombreBoxNPC);
            window.draw(textoNombreNPC);
            window.draw(textoNPC);
            window.draw(botonDialogoNPC);
            window.draw(textoBotonDialogoNPC);
        }

        if(hud != nullptr) {
            hud->draw(window); // Dibuja el HUD sobre el mundo
        }

        if (mostrarDialogoMuerte) {
            window.draw(textoMuerte);
        }

        if (pausado && menuPausa != nullptr) {
            menuPausa->dibujar(window, percentTick);
        }//menu pausa si esta activado

        // 2. CÁMARA: zona boss fija (irreversible) o seguimiento normal
        ColisionMapa::ZonaCamara zonaTmp;
        if (!modoBoss && mundo->getCamaraZonaBoss(zonaTmp)) {
            modoBoss = true;
            zonaBossGuardada  = zonaTmp.rect;
            cyBossOffset      = zonaTmp.cyOffsetFactor;  // factor por nivel desde Tiled
            mundo->activarModoBoss(zonaBossGuardada);
            Juego::getInstance().detenerMusica();
            Juego::getInstance().cargarMusica("resources/nivel 1/musica_boss.mp3");

            // Calcular Y fijo: suelo del jugador desplazado segun el factor del nivel
            float arenaAlto = (zonaBossGuardada.height > 1.f)
                              ? zonaBossGuardada.height
                              : (static_cast<float>(mundo->getMapWidthTiles() * mundo->getTileSize()) - zonaBossGuardada.left) / (800.f / 400.f);
            sf::FloatRect hb = mundo->getPlayer().getHitbox();
            float sueloY = hb.top + hb.height;
            float mapaAlto = static_cast<float>(mundo->getMapHeightTiles() * mundo->getTileSize());
            cyBoss = sueloY - arenaAlto * cyBossOffset;
            cyBoss = std::min(cyBoss, mapaAlto - arenaAlto * 0.5f);
            cyBoss = std::max(cyBoss, arenaAlto * 0.5f);
        }

        if (modoBoss) {
            // No necesitamos la camara base para Y; solo para compatibilidad
            mundo->getPlayer().actualizarCamara(
                mundo->getMapWidthTiles(),
                mundo->getMapHeightTiles(),
                mundo->getTileSize(),
                percentTick
            );

            float mapaAncho  = static_cast<float>(mundo->getMapWidthTiles() * mundo->getTileSize());
            float arenaAncho = mapaAncho - zonaBossGuardada.left;
            float arenaAlto  = (zonaBossGuardada.height > 1.f)
                                ? zonaBossGuardada.height
                                : arenaAncho / (800.f / 400.f);
            float viewW = arenaAlto * (800.f / 400.f);

            // Si el view es mas ancho que el arena, capar para no salirse del trigger
            if (viewW > arenaAncho) {
                viewW    = arenaAncho;
                arenaAlto = viewW / (800.f / 400.f);
            }

            // Centrar en el arena (ahora viewW <= arenaAncho, siempre cabe)
            float cx = zonaBossGuardada.left + arenaAncho * 0.5f;
            // Clampear al mapa por si acaso
            if (cx + viewW * 0.5f > mapaAncho) cx = mapaAncho - viewW * 0.5f;
            if (cx - viewW * 0.5f < 0.f)       cx = viewW * 0.5f;

            sf::View vistaBoss;
            vistaBoss.setSize(viewW, arenaAlto);
            vistaBoss.setCenter(cx, cyBoss);
            window.setView(vistaBoss);
        } else {
            mundo->getPlayer().actualizarCamara(
                mundo->getMapWidthTiles(),
                mundo->getMapHeightTiles(),
                mundo->getTileSize(),
                percentTick
            );
            window.setView(mundo->getPlayer().getCamaraVista());
        }

        
    }
}

void Jugando::reanudarJuego() {
    pausado = false;
}

void Jugando::salir() {
    mundo.reset();
    hud.reset();
    menuPausa.reset();
}

