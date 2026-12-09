#include "ColisionesSimples.h"
#include "ColisionMapa.h"

#include <algorithm>
#include <cmath>

namespace {

sf::FloatRect crearSensorVertical(const sf::Sprite& sprite)
{
    sf::FloatRect sensor = sprite.getGlobalBounds();
    const float margen = std::min(4.0f, sensor.width * 0.2f);

    sensor.left += margen;
    sensor.width = std::max(1.0f, sensor.width - (2.0f * margen));
    return sensor;
}

sf::FloatRect crearSensorSuelo(const sf::Sprite& sprite, float distancia)
{
    sf::FloatRect bounds = sprite.getGlobalBounds();
    const float margenLateral = std::min(4.0f, bounds.width * 0.2f);

    sf::FloatRect sensor;
    sensor.left = bounds.left + margenLateral;
    sensor.width = std::max(1.0f, bounds.width - (2.0f * margenLateral));
    sensor.height = 0.1f;
    sensor.top = bounds.top + bounds.height + distancia;
    return sensor;
}

sf::FloatRect crearSensorPared(const sf::Sprite& sprite, float distancia, bool izquierda)
{
    sf::FloatRect bounds = sprite.getGlobalBounds();
    const float margenVertical = std::min(4.0f, bounds.height * 0.2f);

    sf::FloatRect sensor;
    sensor.top = bounds.top + margenVertical;
    sensor.height = std::max(1.0f, bounds.height - (2.0f * margenVertical));
    sensor.width = 2.0f;
    sensor.left = izquierda
        ? (bounds.left - distancia - sensor.width)
        : (bounds.left + bounds.width + distancia);
    return sensor;
}

float ajustarDesplazamientoPorEje(const sf::Sprite& sprite,
                                  const ColisionMapa& colisiones,
                                  float desplazamiento,
                                  bool ejeX)
{
    if (desplazamiento == 0.0f) {
        return 0.0f;
    }

    const auto hayColision = [&](float intento) {
        if (ejeX) {
            return colisiones.verificarColision(sprite, intento, 0.0f);
        }

        sf::FloatRect sensorVertical = crearSensorVertical(sprite);
        sensorVertical.top += intento;
        return colisiones.verificarColisionRect(sensorVertical);
    };

    if (!hayColision(desplazamiento)) {
        return desplazamiento;
    }

    const float direccion = (desplazamiento > 0.0f) ? 1.0f : -1.0f;
    float restante = std::abs(desplazamiento);
    float desplazamientoSeguro = 0.0f;

    while (restante > 0.0f) {
        const float paso = (restante > 1.0f) ? 1.0f : restante;
        const float intento = desplazamientoSeguro + direccion * paso;

        if (hayColision(intento)) {
            // Acercamiento fino para no dejar un hueco de hasta 1 pixel
            float subRestante = paso;
            while (subRestante > 0.0f) {
                float subPaso = (subRestante > 0.1f) ? 0.1f : subRestante;
                float subIntento = desplazamientoSeguro + direccion * subPaso;
                if (hayColision(subIntento)) break;
                desplazamientoSeguro = subIntento;
                subRestante -= subPaso;
            }
            break;
        }

        desplazamientoSeguro = intento;
        restante -= paso;
    }

    return desplazamientoSeguro;
}

} // namespace

namespace ColisionesSimples {

bool estaEnSuelo(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia)
{
    if (distancia < 0.0f) {
        distancia = 0.0f;
    }

    // Sensor horizontal fino en la base para evitar falsos positivos con paredes laterales.
    sf::FloatRect sensorSuelo = crearSensorSuelo(sprite, distancia);
    return colisiones.verificarColisionRect(sensorSuelo);
}
bool hayParedIzquierda(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia)
{
    if (distancia < 0.0f) {
        distancia = 0.0f;
    }

    sf::FloatRect sensorPared = crearSensorPared(sprite, distancia, true);
    return colisiones.verificarColisionRect(sensorPared);
}

bool hayParedDerecha(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia)
{
    if (distancia < 0.0f) {
        distancia = 0.0f;
    }

    sf::FloatRect sensorPared = crearSensorPared(sprite, distancia, false);
    return colisiones.verificarColisionRect(sensorPared);
}

bool estaEnPared(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia)
{
    return hayParedIzquierda(sprite, colisiones, distancia) || hayParedDerecha(sprite, colisiones, distancia);
}

bool hayParedEscalableIzquierda(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia)
{
    if (distancia < 0.0f) {
        distancia = 0.0f;
    }

    sf::FloatRect sensorPared = crearSensorPared(sprite, distancia, true);
    return colisiones.verificarEscalableRect(sensorPared);
}

bool hayParedEscalableDerecha(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia)
{
    if (distancia < 0.0f) {
        distancia = 0.0f;
    }

    sf::FloatRect sensorPared = crearSensorPared(sprite, distancia, false);
    return colisiones.verificarEscalableRect(sensorPared);
}

bool estaEnParedEscalable(const sf::Sprite& sprite, const ColisionMapa& colisiones, float distancia)
{
    return hayParedEscalableIzquierda(sprite, colisiones, distancia) ||
           hayParedEscalableDerecha(sprite, colisiones, distancia);
}

float ajustarDesplazamientoX(const sf::Sprite& sprite, const ColisionMapa& colisiones, float desplazamientoX)
{
    return ajustarDesplazamientoPorEje(sprite, colisiones, desplazamientoX, true);
}

float ajustarDesplazamientoY(const sf::Sprite& sprite, const ColisionMapa& colisiones, float desplazamientoY)
{
    return ajustarDesplazamientoPorEje(sprite, colisiones, desplazamientoY, false);
}

} // namespace ColisionesSimples
