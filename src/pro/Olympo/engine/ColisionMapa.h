#ifndef COLISION_MAPA_H
#define COLISION_MAPA_H

#include <vector>
#include <string>
#include <limits>
#include <cmath>
#include <SFML/Graphics.hpp>

class ColisionMapa {
public:
    ColisionMapa();
    ~ColisionMapa();

    bool cargarColisiones(const std::string& rutaTmx);
    bool verificarColision(const sf::Sprite& sprite, float offsetX = 0.f, float offsetY = 0.f) const;
    bool verificarColisionRect(const sf::FloatRect& rectangulo) const;
    bool verificarEscalableRect(const sf::FloatRect& rectangulo) const;
    bool verificarAguaRect(const sf::FloatRect& rectangulo) const;
    bool obtenerCheckpointTocado(const sf::FloatRect& rectangulo, sf::FloatRect& checkpoint) const;
    bool tieneCheckpoints() const;
    sf::FloatRect obtenerPrimerCheckpoint() const;

    // Rampas: devuelve la Y de la superficie en X dada (NaN si no hay)
    float obtenerAlturaRampa(float x, float cercaY) const;
    bool  hayRampa(float x, float cercaY) const;

    // Zona de camara boss: cada nivel puede tener su propio cy_offset_factor (propiedad Tiled)
    struct ZonaCamara { sf::FloatRect rect; float cyOffsetFactor = 0.35f; };
    bool obtenerZonaCamara(const sf::FloatRect& jugador, ZonaCamara& zonaOut) const;
    const std::vector<ZonaCamara>& getZonasCamara() const { return zonasCamara; }

    std::vector<sf::FloatRect> getRompibles() const;
    void romperPlataforma(int index);
    void restaurarPlataforma(int index);

    // Añade un rectángulo solido en runtime (ej: sellar puerta boss)
    void agregarRectangulo(const sf::FloatRect& r) { rectangulos.push_back(r); }

    float getMapaAnchoPx() const { return mapaAnchoPx; }
    float getMapaAltoPx()  const { return mapaAltoPx; }

private:
    struct EntradaRompible { sf::FloatRect rect; bool activo; };

    std::vector<sf::FloatRect>              rectangulos;
    std::vector<std::vector<sf::Vector2f>>  poligonos;
    std::vector<std::vector<sf::Vector2f>>  rampas;       // capa RAMPAS de Tiled
    std::vector<sf::FloatRect>              elipses;
    std::vector<sf::FloatRect>              escalables;
    std::vector<sf::FloatRect>              aguas;
    std::vector<sf::FloatRect>              checkpoints;
    std::vector<ZonaCamara>                 zonasCamara;  // capa CAMARA de Tiled
    std::vector<EntradaRompible>            entradaRompibles;

    float mapaAnchoPx;
    float mapaAltoPx;

    void agregarBordesMapa(float grosor);

    static bool intersecaRectanguloPoligono(const sf::FloatRect& rectangulo, const std::vector<sf::Vector2f>& poligono);
    static bool puntoEnPoligono(const sf::Vector2f& punto, const std::vector<sf::Vector2f>& poligono);
    static bool segmentosSeCruzan(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Vector2f d);
    static bool intersecaRectanguloElipse(const sf::FloatRect& rectangulo, const sf::FloatRect& elipse);
};

#endif