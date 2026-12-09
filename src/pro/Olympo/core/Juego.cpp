#include "Juego.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <cstdlib>
#include <vector>

Juego* Juego::instancia = nullptr;

namespace {
const char* kArchivoAudioDefault = "resources/audio_settings.cfg";
const char* kArchivoAudioDefaultAlt = "../resources/audio_settings.cfg";

std::string rutaConfiguracionAudio() {
    const char* home = std::getenv("HOME");
    if (home == nullptr || *home == '\0') {
        return "audio_settings.cfg";
    }
    return std::string(home) + "/audio_settings.cfg";
}
}

Juego& Juego::getInstance() {
    if (instancia == nullptr) {
        instancia = new Juego();
    }
    return *instancia;
}

Juego::Juego() {
    const std::vector<sf::VideoMode> modosFullscreen = sf::VideoMode::getFullscreenModes();

    if (!modosFullscreen.empty()) {
        const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
        auto modoElegido = std::find_if(modosFullscreen.begin(), modosFullscreen.end(),
            [&](const sf::VideoMode& modo) {
                return modo.width == desktop.width &&
                       modo.height == desktop.height &&
                       modo.bitsPerPixel == desktop.bitsPerPixel;
            });

        if (modoElegido == modosFullscreen.end()) {
            modoElegido = modosFullscreen.begin();
        }

        window.create(*modoElegido, "Olympo", sf::Style::Fullscreen);
    } else {
        window.create(sf::VideoMode(1280, 720), "Olympo", sf::Style::Titlebar | sf::Style::Close);
    }

    window.setFramerateLimit(60);
    escenaActual = nullptr;

    cargarPreferenciasAudio();
}

void Juego::cambiarEscena(EscenaState* nuevaEscena) {
    if (escenaActual == nullptr) {
        escenaActual = nuevaEscena;
        if (escenaActual != nullptr) {
            escenaActual->entrar();
        }
        return;
    }

    if (escenaPendiente != nullptr) {
        delete escenaPendiente;
        escenaPendiente = nullptr;
    }

    escenaPendiente = nuevaEscena;
}

void Juego::aplicarEscenaPendiente() {
    if (escenaPendiente == nullptr) {
        return;
    }

    if (escenaActual != nullptr) {
        escenaActual->salir();
        delete escenaActual;
    }

    escenaActual = escenaPendiente;
    escenaPendiente = nullptr;

    if (escenaActual != nullptr) {
        escenaActual->entrar();
    }
}

void Juego::run() {
    while (window.isOpen()) {
        // 1. EVENTOS GLOBALES DE VENTANA
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // NUEVO: Pasamos el evento a la escena actual (Menú, Jugando, Pausa...)
            if (escenaActual != nullptr) {
                escenaActual->manejarEventos(window, event);
            } 
        }

        // 2. ACTUALIZACIÓN A TICK FIJO (FÍSICAS Y LÓGICA)
        float frameTime = std::min((float)clock.restart().asMilliseconds(), 250.0f); 
        accumulator += frameTime; 

        while (accumulator >= dt) {
            if (escenaActual != nullptr) {
                escenaActual->actualizarTick(dt); // La escena se actualiza
            }
            if (escenaPendiente != nullptr) {
                accumulator = 0.0f;
                break;
            }
            accumulator -= dt;
        }

        aplicarEscenaPendiente();

        // 3. RENDERIZADO E INTERPOLACIÓN
        float percentTick = accumulator / dt;
        
        window.clear();
        if (escenaActual != nullptr) {
            escenaActual->dibujar(window, percentTick); // La escena se dibuja
        }
        window.display();
    }
}

void Juego::cargarMusica(const std::string& ruta) {
    if (rutaMusicaActual == ruta && musicaFondo.getStatus() == sf::Music::Playing) {
        musicaFondo.setVolume(volumenGlobal);
        return;
    }

    if (musicaFondo.getStatus() != sf::Music::Stopped) {
        musicaFondo.stop();
    }

    if (musicaFondo.openFromFile(ruta)) {
        rutaMusicaActual = ruta;
        musicaFondo.setLoop(true);
        musicaFondo.setVolume(volumenGlobal);
        musicaFondo.play();
    } else {
        std::cerr << "No se pudo abrir la musica: " << ruta << std::endl;
    }
}

void Juego::restarVida() {
    vidasJugador--;
}

void Juego::setVolumen(float vol) {
    volumenGlobal = std::max(0.f, std::min(100.f, vol));
    musicaFondo.setVolume(volumenGlobal);
    guardarPreferenciasAudio();
}

void Juego::detenerMusica() {
    if (musicaFondo.getStatus() != sf::Music::Stopped) {
        musicaFondo.stop(); // Esto detiene la música
    }
}

void Juego::cargarPreferenciasAudio() {
    const std::string ruta = rutaConfiguracionAudio();
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        // Si no hay configuración personalizada, usamos el valor por defecto del proyecto.
        std::ifstream archivoDefault(kArchivoAudioDefault);
        if (!archivoDefault.is_open()) {
            archivoDefault.open(kArchivoAudioDefaultAlt);
        }
        float volumenDefault = volumenGlobal;
        if (archivoDefault >> volumenDefault) {
            volumenGlobal = std::max(0.f, std::min(100.f, volumenDefault));
        }

        musicaFondo.setVolume(volumenGlobal);
        guardarPreferenciasAudio();
        return;
    }

    float volumenGuardado = volumenGlobal;
    if (archivo >> volumenGuardado) {
        volumenGlobal = std::max(0.f, std::min(100.f, volumenGuardado));
    }

    musicaFondo.setVolume(volumenGlobal);
}

void Juego::guardarPreferenciasAudio() const {
    const std::string ruta = rutaConfiguracionAudio();
    std::ofstream archivo(ruta, std::ios::trunc);
    if (!archivo.is_open()) {
        std::cerr << "No se pudo guardar el volumen en " << ruta << std::endl;
        return;
    }

    archivo << volumenGlobal << '\n';
}