#include "CargadorEntidades.h"
#include "tinyxml2.h"
#include <iostream>
#include <sstream>

CargadorEntidades::CargadorEntidades() {}

CargadorEntidades::~CargadorEntidades() {}

bool CargadorEntidades::cargarDelTMX(const std::string& rutaTmx) {
    enemigos.clear();
    nectares.clear();
    peligros.clear();
    monedas.clear();
    npcs.clear();

    tinyxml2::XMLDocument doc;
    if (doc.LoadFile(rutaTmx.c_str()) != tinyxml2::XML_SUCCESS) {
        std::cerr << "✗ No se pudo cargar TMX: " << rutaTmx << std::endl;
        return false;
    }

    tinyxml2::XMLElement* root = doc.FirstChildElement("map");
    if (!root) {
        std::cerr << "✗ No hay elemento 'map' en el TMX" << std::endl;
        return false;
    }

    // Buscar todos los objectgroups
    tinyxml2::XMLElement* og = root->FirstChildElement("objectgroup");
    while (og != nullptr) {
        const char* nombreOG = og->Attribute("name");
        if (nombreOG == nullptr) {
            og = og->NextSiblingElement("objectgroup");
            continue;
        }

        std::string tipoOG = nombreOG;
        std::vector<EntidadDelMapa>* destino = nullptr;

        // Determinar a qué vector añadir según el nombre del objectgroup
        if (tipoOG == "ENEMIGOS" || tipoOG == "Enemigos" || tipoOG == "enemigos") {
            destino = &enemigos;
        } else if (tipoOG == "BOSSES" || tipoOG == "Bosses" || tipoOG == "bosses" ||
                   tipoOG == "SETA" || tipoOG == "Seta" || tipoOG == "seta") {
            destino = &bosses;
        } else if (tipoOG == "NECTARES" || tipoOG == "Nectares" || tipoOG == "nectares") {
            destino = &nectares;
        } else if (tipoOG == "PELIGROS" || tipoOG == "Peligros" || tipoOG == "peligros") {
            destino = &peligros;
        } else if (tipoOG == "MONEDAS" || tipoOG == "Monedas" || tipoOG == "monedas") {
            destino = &monedas;
        } else if (tipoOG == "NPC" || tipoOG == "Npc" || tipoOG == "npc") {
            destino = &npcs;
        }

        // Si encontramos un objectgroup válido, cargar sus objetos
        if (destino != nullptr) {
            tinyxml2::XMLElement* obj = og->FirstChildElement("object");
            while (obj != nullptr) {
                float x = obj->FloatAttribute("x", 0.f);
                float y = obj->FloatAttribute("y", 0.f);
                float w = obj->FloatAttribute("width", 32.f);
                float h = obj->FloatAttribute("height", 32.f);
                const char* nombreObj = obj->Attribute("name");

                if (obj->Attribute("gid") != nullptr) {
                    if (w <= 0.f) w = 32.f;
                    if (h <= 0.f) h = 32.f;
                    y -= h;
                }

                EntidadDelMapa entidad;
                entidad.tipo = tipoOG;
                entidad.posicion = sf::Vector2f(x, y);
                entidad.tamanyo = sf::Vector2f(w, h);
                entidad.nombre = (nombreObj != nullptr) ? nombreObj : "";

                destino->push_back(entidad);

                obj = obj->NextSiblingElement("object");
            }
        }

        og = og->NextSiblingElement("objectgroup");
    }

    std::cout << "✓ Entidades cargadas:" << std::endl;
    std::cout << "  - Enemigos: " << enemigos.size() << std::endl;
    std::cout << "  - Nectares: " << nectares.size() << std::endl;
    std::cout << "  - Peligros: " << peligros.size() << std::endl;
    std::cout << "  - Monedas:  " << monedas.size()  << std::endl;
    std::cout << "  - NPCs:     " << npcs.size()  << std::endl;

    return true;
}
