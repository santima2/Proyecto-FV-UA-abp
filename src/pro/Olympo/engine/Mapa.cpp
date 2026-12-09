#include "Mapa.h"
#include <iostream>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <cstdint>
#include <limits>

CargadorMapa::CargadorMapa() : mapa{}, rutaBase("") {}

CargadorMapa::~CargadorMapa() {}

// "carpeta/archivo.png" → "archivo"
std::string quitarRutaYExtension(std::string ruta) {
    int posicionBarra = ruta.find_last_of("/\\");
    if (posicionBarra != (int)std::string::npos) {
        ruta = ruta.substr(posicionBarra + 1);
    }
    int posicionPunto = ruta.find_last_of('.');
    if (posicionPunto != (int)std::string::npos) {
        ruta = ruta.substr(0, posicionPunto);
    }
    return ruta;
}

// Busca imagen en carpetas relativas al nivel
std::string CargadorMapa::buscarImagen(const std::string& nombre) {
    std::vector<std::string> carpetas;
    
    // Primero buscar relativo al nivel
    carpetas.push_back(rutaBase + "Tileset/");
    carpetas.push_back(rutaBase + "Platformer - desert/Tileset/");
    carpetas.push_back(rutaBase + "../Platformer - desert/Tileset/");
    carpetas.push_back(rutaBase + "recursos/");
    carpetas.push_back(rutaBase);
    carpetas.push_back("resources/nivel 2/recursos/");
    carpetas.push_back("resources/nivel 1/Platformer - desert/Tileset/");
    carpetas.push_back("resources/nivel3/recursos/");
    carpetas.push_back("resources/Tileset/");
    carpetas.push_back("resources/");

    for (const auto& carpeta : carpetas) {
        std::string rutaCompleta = carpeta + nombre + ".png";
        std::ifstream archivo(rutaCompleta);
        if (archivo.good()) {
            std::cout << "    ✓ Imagen encontrada: " << rutaCompleta << std::endl;
            return rutaCompleta;
        }
    }


    std::vector<std::string> variantes = {nombre + "_", nombre + " "};
        if (nombre == "background_glacial_mountains_lightened") {
            variantes.push_back("background_glacial_mountains");
        }
    if (nombre.size() > 10 && nombre.rfind("_lightened") == nombre.size() - 10) {
        variantes.push_back(nombre.substr(0, nombre.size() - 10));
    }
    for (const auto& carpeta : carpetas) {
        for (const auto& var : variantes) {
            std::string rutaCompletaVar = carpeta + var + ".png";
            std::ifstream archivoVar(rutaCompletaVar);
            if (archivoVar.good()) {
                std::cout << "    ✓ Imagen encontrada (variante): " << rutaCompletaVar << std::endl;
                return rutaCompletaVar;
            }
        }
    }
    
    std::cerr << "    ✗ No se encontró imagen PNG: " << nombre << std::endl;
    return "";
}

bool CargadorMapa::cargarTileset(const std::string& archivoTsx, Tileset& tilesetOut) {
    std::string nombre = quitarRutaYExtension(archivoTsx);
    std::string nombreImagen = "";
    std::string rutaImagenRelativa = "";
    std::string rutaTsxEncontrada = "";

    // ✅ NO FILTRAR NADA - CARGAR TODO
    
    // Buscar el archivo .tsx
    std::vector<std::string> posiblesRutas;
    posiblesRutas.push_back(rutaBase + "Tileset/" + nombre + ".tsx");
    posiblesRutas.push_back(rutaBase + "Platformer - desert/Tileset/" + nombre + ".tsx");
    posiblesRutas.push_back(rutaBase + "Platformer - desert/props/" + nombre + ".tsx");
    posiblesRutas.push_back(rutaBase + "recursos/" + nombre + ".tsx");
    posiblesRutas.push_back(rutaBase + nombre + ".tsx");
    posiblesRutas.push_back(rutaBase + archivoTsx);

    bool encontrado = false;
    for (const auto& ruta : posiblesRutas) {
        tinyxml2::XMLDocument documento;
        if (documento.LoadFile(ruta.c_str()) != tinyxml2::XML_SUCCESS) {
            continue;
        }

        tinyxml2::XMLElement* elemTileset = documento.FirstChildElement("tileset");
        if (elemTileset == nullptr) {
            continue;
        }

        // Buscar elemento image
        tinyxml2::XMLElement* elemImagen = elemTileset->FirstChildElement("image");
        if (elemImagen != nullptr) {
            const char* sourcePtr = elemImagen->Attribute("source");
            if (sourcePtr != nullptr) {
                rutaImagenRelativa = sourcePtr;
                nombreImagen = quitarRutaYExtension(sourcePtr);
                rutaTsxEncontrada = ruta;
                encontrado = true;
                break;
            }
        }
    }

    if (nombreImagen.empty()) {
        nombreImagen = nombre;
    }

    std::string rutaImagen = "";
    
    if (!rutaImagenRelativa.empty() && !rutaTsxEncontrada.empty()) {
        // Calcular la carpeta donde se encontró el .tsx
        size_t lastSlash = rutaTsxEncontrada.find_last_of("/\\");
        std::string carpetaTsx = (lastSlash != std::string::npos) 
            ? rutaTsxEncontrada.substr(0, lastSlash + 1)
            : "";
        
        // Resolver la ruta de la imagen relativa a la carpeta del .tsx
        rutaImagen = carpetaTsx + rutaImagenRelativa;
        
        std::ifstream archivo(rutaImagen);
        if (!archivo.good()) {
            rutaImagen = buscarImagen(nombreImagen);
        }
    } else {
        rutaImagen = buscarImagen(nombreImagen);
    }
    
    if (rutaImagen.empty()) {
        return false;
    }

    if (!tilesetOut.textura.loadFromFile(rutaImagen)) {
        std::cerr << "  ✗ Error cargando textura: " << rutaImagen << std::endl;
        return false;
    }

    int anchoImagen = tilesetOut.textura.getSize().x;
    int anchoTileDefault = mapa.tileWidth;
    tilesetOut.columnas = anchoImagen / anchoTileDefault;
    if (tilesetOut.columnas < 1) {
        tilesetOut.columnas = 1;
    }

    std::cout << "  ✓ Tileset: " << nombre << " (GID " << tilesetOut.firstgid 
              << ", " << tilesetOut.columnas << " cols)" << std::endl;

    return true;
}

bool CargadorMapa::cargarMapa(const std::string& rutaMapa) {
    // Guardar ruta base
    size_t lastSlash = rutaMapa.find_last_of("/\\");
    rutaBase = (lastSlash != std::string::npos) 
        ? rutaMapa.substr(0, lastSlash + 1) 
        : "";

    std::cout << "\n📁 Cargando mapa: " << rutaMapa << std::endl;
    std::cout << "📁 Ruta base: " << rutaBase << std::endl;

    return parsearXML(rutaMapa);
}

bool CargadorMapa::parsearXML(const std::string& rutaXML) {
    tinyxml2::XMLDocument doc;

    if (doc.LoadFile(rutaXML.c_str()) != tinyxml2::XML_SUCCESS) {
        std::cerr << "✗ No se pudo abrir: " << rutaXML << std::endl;
        return false;
    }

    tinyxml2::XMLElement* root = doc.RootElement();
    if (!root || std::string(root->Name()) != "map") {
        std::cerr << "✗ El archivo no tiene elemento <map>" << std::endl;
        return false;
    }

    mapa.mapWidth = root->IntAttribute("width");
    mapa.mapHeight = root->IntAttribute("height");
    mapa.tileWidth = root->IntAttribute("tilewidth");
    mapa.tileHeight = root->IntAttribute("tileheight");

    std::cout << "\n═══════════════════════════════════════" << std::endl;
    std::cout << "✓ MAPA DETECTADO" << std::endl;
    std::cout << "  Dimensiones: " << mapa.mapWidth << "x" << mapa.mapHeight << std::endl;
    std::cout << "  Tamaño tile: " << mapa.tileWidth << "x" << mapa.tileHeight << std::endl;
    std::cout << "═══════════════════════════════════════" << std::endl;

    int tilesetNum = 0;
    tinyxml2::XMLElement* elemTS = root->FirstChildElement("tileset");
    while (elemTS != nullptr) {
        const char* src = elemTS->Attribute("source");
        if (src != nullptr) {
            int firstgid = elemTS->IntAttribute("firstgid");
            
            Tileset tileset;
            tileset.firstgid = firstgid;
            tileset.tileWidth = mapa.tileWidth;
            tileset.tileHeight = mapa.tileHeight;
            
            if (cargarTileset(src, tileset)) {
                mapa.tilesets.push_back(tileset);
                tilesetNum++;
            }
        }
        elemTS = elemTS->NextSiblingElement("tileset");
    }

    std::cout << "\n✓ Tilesets cargados: " << mapa.tilesets.size() << std::endl;
    for (size_t i = 0; i < mapa.tilesets.size(); i++) {
        std::cout << "  Tileset " << i << ": firstgid=" << mapa.tilesets[i].firstgid 
                  << ", columnas=" << mapa.tilesets[i].columnas << std::endl;
    }

    tinyxml2::XMLElement* elemCapa = root->FirstChildElement("layer");
    int capaNum = 0;
    
    while (elemCapa != nullptr) {
        MapLayer layer;
        
        const char* namePtr = elemCapa->Attribute("name");
        layer.name = (namePtr != nullptr) ? namePtr : "Sin nombre";
        
        layer.width = elemCapa->IntAttribute("width", mapa.mapWidth);
        layer.height = elemCapa->IntAttribute("height", mapa.mapHeight);

        tinyxml2::XMLElement* elemData = elemCapa->FirstChildElement("data");
        if (elemData != nullptr) {
            const char* encoding = elemData->Attribute("encoding");
            if (encoding != nullptr && std::string(encoding) == "csv") {
                const char* textPtr = elemData->GetText();
                if (textPtr != nullptr && strlen(textPtr) > 0) {
                    std::string csvText(textPtr);
                    std::stringstream ss(csvText);
                    std::string tile;
                    
                    while (std::getline(ss, tile, ',')) {
                        tile.erase(0, tile.find_first_not_of(" \n\r\t"));
                        tile.erase(tile.find_last_not_of(" \n\r\t") + 1);

                        if (!tile.empty()) {
                            try {
                                long raw = std::stol(tile);
                                layer.tileData.push_back(raw);
                            } catch (...) {}
                        }
                    }
                }
            } else {
                tinyxml2::XMLElement* elemTile = elemData->FirstChildElement("tile");
                while (elemTile != nullptr) {
                    const char* gidTxt = elemTile->Attribute("gid");
                    long raw = 0;
                    if (gidTxt != nullptr) {
                        try { raw = std::stol(gidTxt); } catch (...) { raw = 0; }
                    }
                    layer.tileData.push_back(raw);
                    elemTile = elemTile->NextSiblingElement("tile");
                }
            }
        }

        if (!layer.tileData.empty()) {
            mapa.layers.push_back(layer);
            capaNum++;
        }
        
        elemCapa = elemCapa->NextSiblingElement("layer");
    }

    if (mapa.layers.empty()) {
        std::cerr << "✗ No se cargaron capas" << std::endl;
        return false;
    }

    return true;
}

const Tileset* CargadorMapa::obtenerTileset(int gid) const {
    // Buscar desde el FINAL hacia el INICIO (orden correcto)
    for (int i = (int)mapa.tilesets.size() - 1; i >= 0; --i) {
        if (gid >= mapa.tilesets[i].firstgid) {
            return &mapa.tilesets[i];
        }
    }
    return nullptr;
}

int CargadorMapa::obtenerTileEnTileset(int gid) const {
    const Tileset* ts = obtenerTileset(gid);
    if (ts) {
        return gid - ts->firstgid;
    }
    return 0;
}

static bool esCapaFondo(const std::string& nombre) {
    return nombre.rfind("Fondo", 0) == 0 || nombre == "agua" || nombre == "Fondo especial 1";
}

std::vector<CargadorMapa::TileGuardado> CargadorMapa::guardarTilesEnArea(const sf::FloatRect& area) {
    std::vector<TileGuardado> guardados;
    for (int c = 0; c < static_cast<int>(mapa.layers.size()); c++) {
        const MapLayer& capa = mapa.layers[c];
        if (esCapaFondo(capa.name)) continue;
        for (int i = 0; i < static_cast<int>(capa.tileData.size()); i++) {
            if (capa.tileData[i] == 0) continue;
            int col = i % capa.width;
            int row = i / capa.width;
            sf::FloatRect tileRect(
                static_cast<float>(col * mapa.tileWidth),
                static_cast<float>(row * mapa.tileHeight),
                static_cast<float>(mapa.tileWidth),
                static_cast<float>(mapa.tileHeight)
            );
            if (tileRect.intersects(area)) {
                guardados.push_back({c, i, capa.tileData[i]});
            }
        }
    }
    return guardados;
}

void CargadorMapa::restaurarTiles(const std::vector<TileGuardado>& tiles) {
    for (const TileGuardado& t : tiles) {
        if (t.indiceCapa < static_cast<int>(mapa.layers.size()) &&
            t.indiceTile < static_cast<int>(mapa.layers[t.indiceCapa].tileData.size())) {
            mapa.layers[t.indiceCapa].tileData[t.indiceTile] = t.gid;
        }
    }
}

void CargadorMapa::borrarTilesEnArea(const sf::FloatRect& area) {
    for (MapLayer& capa : mapa.layers) {
        if (esCapaFondo(capa.name)) continue;
        for (int i = 0; i < static_cast<int>(capa.tileData.size()); i++) {
            if (capa.tileData[i] == 0) continue;
            int col = i % capa.width;
            int row = i / capa.width;
            sf::FloatRect tileRect(
                static_cast<float>(col * mapa.tileWidth),
                static_cast<float>(row * mapa.tileHeight),
                static_cast<float>(mapa.tileWidth),
                static_cast<float>(mapa.tileHeight)
            );
            if (tileRect.intersects(area)) {
                capa.tileData[i] = 0;
            }
        }
    }
}

void CargadorMapa::dibujar(sf::RenderWindow& ventana) {
    for (int i = 0; i < (int)mapa.layers.size(); i++) {
        dibujarCapa(ventana, i);
    }
}

void CargadorMapa::dibujarCapa(sf::RenderWindow& ventana, int indiceCapa) {
    if (indiceCapa < 0 || indiceCapa >= (int)mapa.layers.size()) {
        return;
    }

    const MapLayer& capa = mapa.layers[indiceCapa];
    sf::Sprite sprite;

    int totalTiles = capa.width * capa.height;

    for (int i = 0; i < totalTiles && i < (int)capa.tileData.size(); i++) {
        std::uint32_t gidConFlags = capa.tileData[i];

        if (gidConFlags == 0) { // <- antes <= 0
            continue;
        }

        constexpr std::uint32_t FLIP_H = 0x80000000u;
        constexpr std::uint32_t FLIP_V = 0x40000000u;
        constexpr std::uint32_t FLIP_D = 0x20000000u;

        bool flipH = (gidConFlags & FLIP_H) != 0;
        bool flipV = (gidConFlags & FLIP_V) != 0;
        bool flipD = (gidConFlags & FLIP_D) != 0;

        std::uint32_t gid = gidConFlags & 0x0FFFFFFFu;
        if (gid == 0) continue;

        const Tileset* ts = obtenerTileset(static_cast<int>(gid));
        if (!ts) continue;

        int idLocal = static_cast<int>(gid) - ts->firstgid;
        
        // ✅ VALIDACIÓN CORRECTA
        // Un tileset puede tener múltiples filas
        int anchoTileset = ts->textura.getSize().x;
        int altoTileset = ts->textura.getSize().y;
        
        int totalTilesEnTileset = (anchoTileset / mapa.tileWidth) * (altoTileset / mapa.tileHeight);
        
        if (idLocal < 0 || idLocal >= totalTilesEnTileset) {
            continue;  // Skip sin mostrar error
        }
        
        // ✅ Calcular columna y fila correctamente
        int tilesAncho = anchoTileset / mapa.tileWidth;  // Tiles por fila
        int columna = idLocal % tilesAncho;
        int fila = idLocal / tilesAncho;

        sf::IntRect recorte(
            columna * mapa.tileWidth,
            fila * mapa.tileHeight,
            mapa.tileWidth,
            mapa.tileHeight
        );
        
        // Validar que el recorte cabe en la textura
        if (recorte.left + recorte.width > anchoTileset ||
            recorte.top + recorte.height > altoTileset) {
            continue;
        }

        int posX = (i % capa.width) * mapa.tileWidth;
        int posY = (i / capa.width) * mapa.tileHeight;

        sprite.setTexture(ts->textura);
        sprite.setTextureRect(recorte);
        sprite.setPosition((float)posX + mapa.tileWidth / 2, (float)posY + mapa.tileHeight / 2);
        sprite.setOrigin(mapa.tileWidth / 2, mapa.tileHeight / 2);
        sprite.setRotation(0);
        sprite.setScale(1, 1);

        // ✅ Aplicar transformaciones
        float rotacion = 0;
        
        if (flipD && flipH && flipV) {
            rotacion = 270;
        } 
        else if (flipD && flipH) {
            rotacion = 90;
        } 
        else if (flipD && flipV) {
            rotacion = 270;
        } 
        else if (flipD) {
            rotacion = 90;
        } 
        else if (flipH && flipV) {
            rotacion = 180;
        } 
        else if (flipH) {
            sprite.setScale(-1, 1);
        } 
        else if (flipV) {
            sprite.setScale(1, -1);
        }

        sprite.setRotation(rotacion);
        ventana.draw(sprite);
    }
}