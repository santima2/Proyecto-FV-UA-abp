#include "Proyectil.h"
#include <iostream>

// Inicializar variables estáticas
std::vector<sf::Texture> Proyectil::texturasRayo;
bool Proyectil::texturasCargadas = false;

Proyectil::Proyectil(float x, float y, int direccion) {
    posicion = sf::Vector2f(x, y); 
    velocidadX = direccion * VELOCIDAD_BASE;
    tiempoDeVida = TIEMPO_VIDA_INICIAL;
    
    tiempoAnimacion = 0.0f;
    frameActual = 0;

    // 1. Cargar las 13 texturas SOLO la primera vez que se crea un proyectil
    if (!texturasCargadas) {
        for (int i = 1; i <= 13; ++i) {
            sf::Texture tex;
            // Asegúrate de que esta ruta coincide con donde guardaste las imágenes
            std::string ruta = "resources/rayo/lightning_v2_" + std::to_string(i) + ".png";
            
            if (tex.loadFromFile(ruta)) {
                texturasRayo.push_back(tex);
            } else {
                std::cerr << "Error al cargar la textura del rayo: " << ruta << std::endl;
            }
        }
        texturasCargadas = true;
    }

    // 2. Configurar el sprite inicial si las texturas cargaron bien
    // 2. Configurar el sprite inicial si las texturas cargaron bien
    if (!texturasRayo.empty()) {
        sprite.setTexture(texturasRayo[0]);
        
        // Centrar el origen para poder voltearlo correctamente
        sf::FloatRect bounds = sprite.getLocalBounds();
        sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
        
        // --- AJUSTE DE TAMAÑO AQUÍ ---
        // 0.5f significa que será la mitad de grande. 
        // Si lo sigues viendo grande, prueba con 0.3f o 0.4f. 
        // Si lo ves muy pequeño, prueba con 0.7f o 0.8f.
        float escalaBase = 0.5f; 

        // Aplicar el tamaño y voltear el sprite si disparamos hacia la izquierda
        if (direccion == -1) {
            sprite.setScale(-escalaBase, escalaBase); // Mirando a la izquierda (negativo en X)
        } else {
            sprite.setScale(escalaBase, escalaBase);  // Mirando a la derecha
        }
    }
    
    sprite.setPosition(posicion);
}

void Proyectil::update(float dt) {
    // 1. Movimiento horizontal
    posicion.x += velocidadX * dt;
    sprite.setPosition(posicion);
    
    // 2. Actualizar animación
    if (!texturasRayo.empty()) {
        tiempoAnimacion += dt;
        if (tiempoAnimacion >= TIEMPO_POR_FRAME) {
            tiempoAnimacion -= TIEMPO_POR_FRAME;
            
            // Pasar al siguiente frame, y si llega al final, volver al principio
            frameActual = (frameActual + 1) % texturasRayo.size();
            sprite.setTexture(texturasRayo[frameActual]);
        }
    }
    
    // 3. Reducir tiempo de vida
    tiempoDeVida -= dt;
}

void Proyectil::render(sf::RenderWindow& window) {
    // 1. Dibujamos la imagen del rayo
    window.draw(sprite);
    
    // 2. MODO DEBUG: Dibujar la hitbox encima para ajustarla
    bool kMostrarHitbox = false; // Ponlo a false cuando termines de ajustarlo
    
    if (kMostrarHitbox) {
        sf::FloatRect rect = getHitbox();
        sf::RectangleShape debugShape;
        debugShape.setSize(sf::Vector2f(rect.width, rect.height));
        debugShape.setPosition(rect.left, rect.top);
        
        debugShape.setFillColor(sf::Color::Transparent); // Fondo transparente
        debugShape.setOutlineColor(sf::Color::Green);    // Borde verde
        debugShape.setOutlineThickness(1.0f);
        
        window.draw(debugShape);
    }
}

bool Proyectil::estaVivo() const {
    return tiempoDeVida > 0.0f;
}

sf::Vector2f Proyectil::getPosicion() const {
    return posicion;
}

sf::FloatRect Proyectil::getHitbox() const {
    // 1. Define el tamaño exacto que quieres para la colisión real (ajústalo a ojo)
    float anchoHitbox = 24.0f; 
    float altoHitbox = 8.0f;
    
    // 2. Como en el constructor centramos el origen del sprite (bounds.width / 2.0f),
    // la variable 'posicion' representa el CENTRO del rayo.
    // Para crear el FloatRect, necesitamos decirle dónde empieza la esquina superior izquierda.
    float xEsquina = posicion.x - (anchoHitbox / 2.0f);
    float yEsquina = posicion.y - (altoHitbox / 2.0f);
    
    // 3. Devolvemos la caja de colisión personalizada
    return sf::FloatRect(xEsquina, yEsquina, anchoHitbox, altoHitbox);
}