#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

struct EntidadDelMapa {
    std::string tipo;        // "enemigo", "nectar", "peligro", etc
    sf::Vector2f posicion;
    sf::Vector2f tamanyo;
    std::string nombre;      // Opcional: nombre del objeto en Tiled
};

class CargadorEntidades {
public:
    CargadorEntidades();
    ~CargadorEntidades();
    
    // Carga todas las entidades del archivo TMX
    // Busca objectgroups: "ENEMIGOS", "NECTARES", "PELIGROS"
    bool cargarDelTMX(const std::string& rutaTmx);
    
    const std::vector<EntidadDelMapa>& obtenerEnemigos() const { return enemigos; }
    const std::vector<EntidadDelMapa>& obtenerNectares() const { return nectares; }
    const std::vector<EntidadDelMapa>& obtenerPeligros() const { return peligros; }
    const std::vector<EntidadDelMapa>& obtenerMonedas()  const { return monedas; }
    const std::vector<EntidadDelMapa>& obtenerNPCs()     const { return npcs; }
    const std::vector<EntidadDelMapa>& obtenerBosses() const { return bosses; }

private:
    std::vector<EntidadDelMapa> enemigos;
    std::vector<EntidadDelMapa> nectares;
    std::vector<EntidadDelMapa> peligros;
    std::vector<EntidadDelMapa> monedas;
    std::vector<EntidadDelMapa> npcs;
    std::vector<EntidadDelMapa> bosses;
};
