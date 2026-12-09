#include "ColisionMapa.h"
#include "tinyxml2.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cmath>

ColisionMapa::ColisionMapa() : mapaAnchoPx(0.f), mapaAltoPx(0.f) {}
ColisionMapa::~ColisionMapa() {}

namespace {

constexpr long MASCARA_GID = 268435455L; // 0x0FFFFFFF
constexpr float EPSILON = 0.00001f;

void recortarEspacios(std::string& texto) {
    const std::size_t inicio = texto.find_first_not_of(" \n\r\t");
    if (inicio == std::string::npos) {
        texto.clear();
        return;
    }

    const std::size_t fin = texto.find_last_not_of(" \n\r\t");
    texto = texto.substr(inicio, fin - inicio + 1);
}

std::vector<sf::Vector2f> parsearPuntos(const std::string& textoPuntos, float origenX, float origenY) {
    std::vector<sf::Vector2f> puntos;
    std::stringstream flujo(textoPuntos);
    std::string token;

    while (std::getline(flujo, token, ' ')) {
        if (token.empty()) {
            continue;
        }

        const std::size_t separador = token.find(',');
        if (separador == std::string::npos) {
            continue;
        }

        try {
            const float x = std::stof(token.substr(0, separador));
            const float y = std::stof(token.substr(separador + 1));
            puntos.push_back(sf::Vector2f(origenX + x, origenY + y));
        } catch (...) {
        }
    }

    return puntos;
}

float orientacion(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

} // namespace

bool ColisionMapa::cargarColisiones(const std::string& rutaTmx) {
    rectangulos.clear();
    poligonos.clear();
    rampas.clear();
    elipses.clear();
    escalables.clear();
    aguas.clear();
    checkpoints.clear();
    zonasCamara.clear();
    entradaRompibles.clear();

    tinyxml2::XMLDocument documento;
    if (documento.LoadFile(rutaTmx.c_str()) != tinyxml2::XML_SUCCESS) {
        std::cerr << "✗ No se pudo abrir TMX: " << rutaTmx << std::endl;
        return false;
    }

    tinyxml2::XMLElement* mapa = documento.FirstChildElement("map");
    if (!mapa) {
        return false;
    }

    const int anchoMapaTiles = mapa->IntAttribute("width", 0);
    const int altoMapaTiles = mapa->IntAttribute("height", 0);
    const int anchoTile = mapa->IntAttribute("tilewidth", 16);
    const int altoTile = mapa->IntAttribute("tileheight", 16);

    mapaAnchoPx = static_cast<float>(anchoMapaTiles * anchoTile);
    mapaAltoPx = static_cast<float>(altoMapaTiles * altoTile);

    for (tinyxml2::XMLElement* capa = mapa->FirstChildElement("layer"); capa != nullptr; capa = capa->NextSiblingElement("layer")) {
        const char* nombre = capa->Attribute("name");
        if (nombre == nullptr) {
            continue;
        }

        std::string nombreCapa = nombre;
        recortarEspacios(nombreCapa);
        const bool capaColisiones = (nombreCapa == "COLISIONES");
        const bool capaAgua = (nombreCapa == "agua" || nombreCapa == "AGUA_MUERTE");

        if (!capaColisiones && !capaAgua) {
            continue;
        }

        const int anchoCapa = capa->IntAttribute("width", 0);
        if (anchoCapa <= 0) {
            continue;
        }

        tinyxml2::XMLElement* datos = capa->FirstChildElement("data");
        if (datos == nullptr || datos->GetText() == nullptr) {
            continue;
        }

        std::stringstream flujoGids(datos->GetText());
        std::string token;
        int indice = 0;

        while (std::getline(flujoGids, token, ',')) {
            recortarEspacios(token);

            long gidCrudo = 0;
            try {
                gidCrudo = std::stol(token);
            } catch (...) {
                gidCrudo = 0;
            }

            const int gid = static_cast<int>(gidCrudo & MASCARA_GID);
            if (gid > 0) {
                const int tileX = indice % anchoCapa;
                const int tileY = indice / anchoCapa;
                sf::FloatRect rect(
                    static_cast<float>(tileX * anchoTile),
                    static_cast<float>(tileY * altoTile),
                    static_cast<float>(anchoTile),
                    static_cast<float>(altoTile));

                if (capaColisiones) {
                    rectangulos.push_back(rect);
                }
                if (capaAgua) {
                    aguas.push_back(rect);
                }
            }

            ++indice;
        }
    }

    for (tinyxml2::XMLElement* grupoObjetos = mapa->FirstChildElement("objectgroup"); grupoObjetos != nullptr; grupoObjetos = grupoObjetos->NextSiblingElement("objectgroup")) {
        const char* nombreGrupo = grupoObjetos->Attribute("name");
        if (nombreGrupo == nullptr) {
            continue;
        }

        std::string nombre = nombreGrupo;
        recortarEspacios(nombre);

        bool esColision   = (nombre == "COLISIONES");
        bool esEscalable  = (nombre == "ESCALABLES");
        bool esCheckpoint = (nombre == "CHECKPOINT");
        bool esRompible   = (nombre == "ROMPIBLES");
        bool esAgua       = (nombre == "agua" || nombre == "AGUA_MUERTE");
        bool esRampa      = (nombre == "RAMPAS");
        bool esCamara     = (nombre == "CAMARA");

        if (!esColision && !esEscalable && !esCheckpoint && !esRompible && !esAgua && !esRampa && !esCamara) {
            continue;
        }

        for (tinyxml2::XMLElement* objeto = grupoObjetos->FirstChildElement("object"); objeto != nullptr; objeto = objeto->NextSiblingElement("object")) {
            float x = objeto->FloatAttribute("x", 0.f);
            float y = objeto->FloatAttribute("y", 0.f);
            float ancho = objeto->FloatAttribute("width", 0.f);
            float alto = objeto->FloatAttribute("height", 0.f);

            // Breakable platforms: compute bounding box and store separately
            if (esRompible) {
                tinyxml2::XMLElement* pol = objeto->FirstChildElement("polygon");
                if (pol && pol->Attribute("points")) {
                    std::vector<sf::Vector2f> pts = parsearPuntos(pol->Attribute("points"), x, y);
                    if (pts.size() >= 2) {
                        float minX = pts[0].x, maxX = pts[0].x;
                        float minY = pts[0].y, maxY = pts[0].y;
                        for (const sf::Vector2f& p : pts) {
                            minX = std::min(minX, p.x);
                            maxX = std::max(maxX, p.x);
                            minY = std::min(minY, p.y);
                            maxY = std::max(maxY, p.y);
                        }
                        entradaRompibles.push_back({sf::FloatRect(minX, minY, maxX - minX, maxY - minY), true});
                    }
                } else if (ancho > 0.f && alto > 0.f) {
                    entradaRompibles.push_back({sf::FloatRect(x, y, ancho, alto), true});
                }
                continue;
            }

            const auto registrarRect = [&](float left, float top, float w, float h) {
                if (w <= 0.f || h <= 0.f) {
                    return;
                }

                if (esColision || esEscalable) {
                    rectangulos.push_back(sf::FloatRect(left, top, w, h));
                }
                if (esEscalable) {
                    escalables.push_back(sf::FloatRect(left, top, w, h));
                }
                if (esAgua) {
                    aguas.push_back(sf::FloatRect(left, top, w, h));
                }
                if (esCheckpoint) {
                    checkpoints.push_back(sf::FloatRect(left, top, w, h));
                }
                if (esCamara) {
                    float factor = 0.35f;  // default
                    // Leer propiedad personalizada cy_offset_factor si existe
                    tinyxml2::XMLElement* props = objeto->FirstChildElement("properties");
                    if (props) {
                        for (auto* p = props->FirstChildElement("property"); p; p = p->NextSiblingElement("property")) {
                            const char* nombre = p->Attribute("name");
                            if (nombre && std::string(nombre) == "cy_offset_factor") {
                                p->QueryFloatAttribute("value", &factor);
                            }
                        }
                    }
                    zonasCamara.push_back({ sf::FloatRect(left, top, w, h), factor });
                }
            };

            if (objeto->Attribute("gid") != nullptr) {
                if (ancho <= 0.f) {
                    ancho = static_cast<float>(anchoTile);
                }
                if (alto <= 0.f) {
                    alto = static_cast<float>(altoTile);
                }
                y -= alto;
                registrarRect(x, y, ancho, alto);
                continue;
            }

            tinyxml2::XMLElement* poligono = objeto->FirstChildElement("polygon");
            if (poligono != nullptr && poligono->Attribute("points") != nullptr && (esColision || esEscalable || esRampa)) {
                std::vector<sf::Vector2f> puntos = parsearPuntos(poligono->Attribute("points"), x, y);
                if (puntos.size() >= 3) {
                    if (esRampa) {
                        // Solo para slope-physics: NO se bloquea movimiento horizontal
                        rampas.push_back(puntos);
                    } else {
                        poligonos.push_back(puntos);
                        if (esEscalable) {
                            float minX = puntos[0].x, maxX = puntos[0].x;
                            float minY = puntos[0].y, maxY = puntos[0].y;
                            for (const auto& p : puntos) {
                                if (p.x < minX) minX = p.x;
                                if (p.x > maxX) maxX = p.x;
                                if (p.y < minY) minY = p.y;
                                if (p.y > maxY) maxY = p.y;
                            }
                            escalables.push_back(sf::FloatRect(minX, minY, maxX - minX, maxY - minY));
                        }
                    }
                }
                continue;
            }

            tinyxml2::XMLElement* elipse = objeto->FirstChildElement("ellipse");
            if (elipse != nullptr && ancho > 0.f && alto > 0.f && esColision) {
                elipses.push_back(sf::FloatRect(x, y, ancho, alto));
                continue;
            }

            registrarRect(x, y, ancho, alto);
        }
    }

    agregarBordesMapa(64.f);

    std::cout << "✓ Colisiones: rect=" << rectangulos.size()
              << " poly=" << poligonos.size()
              << " rampas=" << rampas.size()
              << " ellipse=" << elipses.size() << std::endl;
    std::cout << "✓ Extra colisiones: escalables=" << escalables.size()
              << " checkpoints=" << checkpoints.size()
              << " agua=" << aguas.size()
              << " zonasCamara=" << zonasCamara.size() << std::endl;

    return true;
}

void ColisionMapa::agregarBordesMapa(float grosor) {
    rectangulos.push_back(sf::FloatRect(-grosor, 0.f, grosor, mapaAltoPx));
    rectangulos.push_back(sf::FloatRect(mapaAnchoPx, 0.f, grosor, mapaAltoPx));
    rectangulos.push_back(sf::FloatRect(0.f, -grosor, mapaAnchoPx, grosor));

    const float sueloY = std::max(mapaAltoPx, 1000.0f);
    rectangulos.push_back(sf::FloatRect(-grosor, sueloY, mapaAnchoPx + 2 * grosor, grosor));
}

bool ColisionMapa::verificarColision(const sf::Sprite& sprite, float offsetX, float offsetY) const {
    //colisión AABB con rectángulos, polígonos y elipses
    sf::FloatRect rectanguloSprite = sprite.getGlobalBounds();
    rectanguloSprite.left += offsetX;
    rectanguloSprite.top += offsetY;

    return verificarColisionRect(rectanguloSprite);
}

bool ColisionMapa::verificarColisionRect(const sf::FloatRect& rectanguloSprite) const {
    //colisión AABB con rectángulos, polígonos y elipses

    for (const sf::FloatRect& rectangulo : rectangulos) {
        if (rectanguloSprite.intersects(rectangulo)) {
            return true;
        }
    }

    for (const std::vector<sf::Vector2f>& poligono : poligonos) {
        if (intersecaRectanguloPoligono(rectanguloSprite, poligono)) {
            return true;
        }
    }

    for (const sf::FloatRect& elipse : elipses) {
        if (intersecaRectanguloElipse(rectanguloSprite, elipse)) {
            return true;
        }
    }

    for (const EntradaRompible& er : entradaRompibles) {
        if (er.activo && rectanguloSprite.intersects(er.rect)) {
            return true;
        }
    }

    return false;
}

// ── Rampas ──────────────────────────────────────────────────────────────────
float ColisionMapa::obtenerAlturaRampa(float x, float cercaY) const {
    float mejorY    = std::numeric_limits<float>::quiet_NaN();
    float mejorDist = 8.f;   // maximo px por debajo del pie para activar snap

    for (const auto& rampa : rampas) {
        float rMinX = rampa[0].x, rMaxX = rampa[0].x;
        for (const auto& p : rampa) {
            rMinX = std::min(rMinX, p.x);
            rMaxX = std::max(rMaxX, p.x);
        }
        if (x < rMinX - 1.f || x > rMaxX + 1.f) continue;

        const int n = static_cast<int>(rampa.size());
        float topYEnX = std::numeric_limits<float>::max();
        for (int i = 0; i < n; ++i) {
            const sf::Vector2f& a = rampa[i];
            const sf::Vector2f& b = rampa[(i + 1) % n];
            float xMin = std::min(a.x, b.x);
            float xMax = std::max(a.x, b.x);
            if (x < xMin - 0.5f || x > xMax + 0.5f) continue;
            float span = b.x - a.x;
            if (std::abs(span) < 0.01f) continue;
            float t = (x - a.x) / span;
            float y = a.y + t * (b.y - a.y);
            if (y < topYEnX) topYEnX = y;
        }
        if (topYEnX == std::numeric_limits<float>::max()) continue;

        // Positivo -> rampa debajo; negativo -> rampa por encima (subiendo)
        float dist = topYEnX - cercaY;
        if (dist >= -24.f && dist < mejorDist) {
            mejorDist = dist;
            mejorY    = topYEnX;
        }
    }
    return mejorY;
}

bool ColisionMapa::hayRampa(float x, float cercaY) const {
    return !std::isnan(obtenerAlturaRampa(x, cercaY));
}

bool ColisionMapa::obtenerZonaCamara(const sf::FloatRect& jugador, ZonaCamara& zonaOut) const {
    for (const ZonaCamara& zona : zonasCamara) {
        if (jugador.intersects(zona.rect) || jugador.left >= zona.rect.left) {
            zonaOut = zona;
            return true;
        }
    }
    return false;
}
// ──────────────────────────────────────────────────────────────────

std::vector<sf::FloatRect> ColisionMapa::getRompibles() const {
    std::vector<sf::FloatRect> resultado;
    for (const EntradaRompible& er : entradaRompibles) {
        resultado.push_back(er.rect);
    }
    return resultado;
}

void ColisionMapa::romperPlataforma(int index) {
    if (index >= 0 && index < static_cast<int>(entradaRompibles.size())) {
        entradaRompibles[index].activo = false;
    }
}

void ColisionMapa::restaurarPlataforma(int index) {
    if (index >= 0 && index < static_cast<int>(entradaRompibles.size())) {
        entradaRompibles[index].activo = true;
    }
}

bool ColisionMapa::verificarEscalableRect(const sf::FloatRect& rectangulo) const {
    for (const sf::FloatRect& escalable : escalables) {
        if (rectangulo.intersects(escalable)) {
            return true;
        }
    }
    return false;
}

bool ColisionMapa::verificarAguaRect(const sf::FloatRect& rectangulo) const {
    for (const sf::FloatRect& agua : aguas) {
        if (rectangulo.intersects(agua)) {
            return true;
        }
    }
    return false;
}

bool ColisionMapa::obtenerCheckpointTocado(const sf::FloatRect& rectangulo, sf::FloatRect& checkpoint) const {
    for (const sf::FloatRect& cp : checkpoints) {
        if (rectangulo.intersects(cp)) {
            checkpoint = cp;
            return true;
        }
    }
    return false;
}

bool ColisionMapa::tieneCheckpoints() const {
    return !checkpoints.empty();
}

sf::FloatRect ColisionMapa::obtenerPrimerCheckpoint() const {
    if (checkpoints.empty()) {
        return sf::FloatRect();
    }
    return checkpoints.front();
}

bool ColisionMapa::puntoEnPoligono(const sf::Vector2f& punto, const std::vector<sf::Vector2f>& poligono) {
    bool dentro = false;
    const int totalVertices = static_cast<int>(poligono.size());

    for (int i = 0, j = totalVertices - 1; i < totalVertices; j = i++) {
        const sf::Vector2f& a = poligono[i];
        const sf::Vector2f& b = poligono[j];

        const bool cruzaY = (a.y > punto.y) != (b.y > punto.y);
        const bool cruzaX = punto.x < (b.x - a.x) * (punto.y - a.y) / ((b.y - a.y) + EPSILON) + a.x;

        if (cruzaY && cruzaX) {
            dentro = !dentro;
        }
    }

    return dentro;
}

bool ColisionMapa::segmentosSeCruzan(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Vector2f d) {
    const float o1 = orientacion(a, b, c);
    const float o2 = orientacion(a, b, d);
    const float o3 = orientacion(c, d, a);
    const float o4 = orientacion(c, d, b);
    return (o1 * o2 < 0.f && o3 * o4 < 0.f);
}

bool ColisionMapa::intersecaRectanguloPoligono(const sf::FloatRect& rectangulo, const std::vector<sf::Vector2f>& poligono) {
    sf::Vector2f esquinas[4] = {
        sf::Vector2f(rectangulo.left, rectangulo.top),
        sf::Vector2f(rectangulo.left + rectangulo.width, rectangulo.top),
        sf::Vector2f(rectangulo.left + rectangulo.width, rectangulo.top + rectangulo.height),
        sf::Vector2f(rectangulo.left, rectangulo.top + rectangulo.height)
    };

    for (const sf::Vector2f& esquina : esquinas) {
        if (puntoEnPoligono(esquina, poligono)) {
            return true;
        }
    }

    for (const sf::Vector2f& punto : poligono) {
        if (rectangulo.contains(punto.x, punto.y)) {
            return true;
        }
    }

    sf::Vector2f ladosRectangulo[4][2] = {
        {esquinas[0], esquinas[1]},
        {esquinas[1], esquinas[2]},
        {esquinas[2], esquinas[3]},
        {esquinas[3], esquinas[0]}
    };

    const int totalVertices = static_cast<int>(poligono.size());
    for (int i = 0; i < totalVertices; ++i) {
        const sf::Vector2f a = poligono[i];
        const sf::Vector2f b = poligono[(i + 1) % totalVertices];

        for (int lado = 0; lado < 4; ++lado) {
            if (segmentosSeCruzan(a, b, ladosRectangulo[lado][0], ladosRectangulo[lado][1])) {
                return true;
            }
        }
    }

    return false;
}

bool ColisionMapa::intersecaRectanguloElipse(const sf::FloatRect& rectangulo, const sf::FloatRect& elipse) {
    const float centroX = elipse.left + elipse.width * 0.5f;
    const float centroY = elipse.top + elipse.height * 0.5f;
    const float radioX = elipse.width * 0.5f;
    const float radioY = elipse.height * 0.5f;

    const float puntoX = std::max(rectangulo.left, std::min(centroX, rectangulo.left + rectangulo.width));
    const float puntoY = std::max(rectangulo.top, std::min(centroY, rectangulo.top + rectangulo.height));

    const float normalX = (puntoX - centroX) / (radioX + EPSILON);
    const float normalY = (puntoY - centroY) / (radioY + EPSILON);

    return (normalX * normalX + normalY * normalY) <= 1.f;
}