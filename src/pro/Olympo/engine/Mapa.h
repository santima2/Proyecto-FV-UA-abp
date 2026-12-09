#ifndef CARGADO_MAPA_H
#define CARGADO_MAPA_H

#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "tinyxml2.h"
#include <cstdint>

struct Tileset {
    int firstgid;
    int tileWidth;
    int tileHeight;
    int columnas;
    sf::Texture textura;
};

struct MapLayer {
    std::string name;
    bool visible;
    int width, height;
    std::vector<long> tileData; // sin unsigned int
};

struct TiledMap {
    int mapWidth;
    int mapHeight;
    int tileWidth;
    int tileHeight;
    std::vector<Tileset> tilesets;
    std::vector<MapLayer> layers;
};

class CargadorMapa {
public:
    CargadorMapa();
    ~CargadorMapa();
    
    bool cargarMapa(const std::string& rutaMapa);
    const TiledMap& obtenerMapa() const { return mapa; }
    
    const Tileset* obtenerTileset(int gid) const;
    int obtenerTileEnTileset(int gid) const;
    
    void dibujar(sf::RenderWindow& ventana);
    void dibujarCapa(sf::RenderWindow& ventana, int indiceCapa);
    void borrarTilesEnArea(const sf::FloatRect& area);

    struct TileGuardado { int indiceCapa; int indiceTile; long gid; };
    std::vector<TileGuardado> guardarTilesEnArea(const sf::FloatRect& area);
    void restaurarTiles(const std::vector<TileGuardado>& tiles);
    
private:
    TiledMap mapa;
    std::string rutaBase;
    
    bool parsearXML(const std::string& rutaXML);
    bool cargarTileset(const std::string& archivoTsx, Tileset& tilesetOut);  // ← Cambio
    std::string buscarImagen(const std::string& nombre);
};

#endif