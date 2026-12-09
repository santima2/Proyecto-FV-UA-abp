#include "NPCStrategy.h"

#include <algorithm>
#include <iostream>

NPCStrategy::NPCStrategy(const sf::Vector2f& posicion, const sf::Vector2f& tamanyo,
						 const sf::Color& color, float rango)
	: frameTime(0.12f)
	, timerAnim(0.f)
	, frameActual(0u)
	, rangoDialogo(rango)
	, spriteDisponible(false)
	, spriteScaleFactor(1.f)
{
	cuerpo.setPosition(posicion);
	cuerpo.setSize(tamanyo);
	cuerpo.setFillColor(color);
	cuerpo.setOutlineColor(sf::Color::Black);
	cuerpo.setOutlineThickness(2.f);
}

void NPCStrategy::actualizar(float dt) {
	if (!spriteDisponible || frames.size() < 2) {
		return;
	}

	timerAnim += dt;
	if (timerAnim >= frameTime) {
		timerAnim -= frameTime;
		frameActual = (frameActual + 1) % frames.size();
		sprite.setTexture(frames[frameActual], true);
	}
}

void NPCStrategy::dibujar(sf::RenderWindow& window) const {
	if (spriteDisponible) {
		window.draw(sprite);
		return;
	}

	window.draw(cuerpo);
}

const std::string& NPCStrategy::getRetratoRuta() const {
	return retratoRuta;
}

sf::FloatRect NPCStrategy::getHitbox() const {
	return cuerpo.getGlobalBounds();
}

bool NPCStrategy::estaActivo() const {
	return true;
}

void NPCStrategy::desactivar() {
}

bool NPCStrategy::jugadorCerca(const sf::FloatRect& hitboxJugador) const {
	sf::FloatRect zona = getHitbox();
	zona.left -= rangoDialogo;
	zona.top -= rangoDialogo;
	zona.width += rangoDialogo * 2.f;
	zona.height += rangoDialogo * 2.f;
	return zona.intersects(hitboxJugador);
}

void NPCStrategy::actualizarProximidadJugador(const sf::FloatRect& hitboxJugador) {
	bool cercaAhora = jugadorCerca(hitboxJugador);
	if (jugadorCercaAntes && !cercaAhora) {
		siguienteVisita();
	}
	jugadorCercaAntes = cercaAhora;
}

void NPCStrategy::setSpriteScaleFactor(float factor) {
	spriteScaleFactor = (factor > 0.f) ? factor : 1.f;
	ajustarSpriteAlHitbox();
}

bool NPCStrategy::cargarAnimacion(const std::vector<std::string>& rutas, float frameTimeNuevo) {
	frames.clear();
	frameActual = 0u;
	timerAnim = 0.f;
	frameTime = frameTimeNuevo;

	for (const std::string& ruta : rutas) {
		frames.emplace_back();
		if (!frames.back().loadFromFile(ruta)) {
			frames.clear();
			spriteDisponible = false;
			return false;
		}
	}

	if (frames.empty()) {
		spriteDisponible = false;
		return false;
	}

	sprite.setTexture(frames[0], true);
	ajustarSpriteAlHitbox();
	spriteDisponible = true;
	return true;
}

void NPCStrategy::ajustarSpriteAlHitbox() {
	if (!sprite.getTexture()) {
		return;
	}

	const sf::Vector2f tamanyo = cuerpo.getSize();
	const sf::Vector2u texSize = sprite.getTexture()->getSize();
	if (texSize.x == 0 || texSize.y == 0) {
		return;
	}

	const float escalaX = tamanyo.x / static_cast<float>(texSize.x);
	const float escalaY = tamanyo.y / static_cast<float>(texSize.y);
	const float escala = std::min(escalaX, escalaY) * spriteScaleFactor;

	sprite.setScale(escala, escala);
	sprite.setOrigin(static_cast<float>(texSize.x) * 0.5f, static_cast<float>(texSize.y));

	const sf::Vector2f pos = cuerpo.getPosition();
	sprite.setPosition(pos.x + tamanyo.x * 0.5f, pos.y + tamanyo.y);
}

Hermes::Hermes(const sf::Vector2f& posicion, const sf::Vector2f& tamanyo)
	: NPCStrategy(posicion, tamanyo, sf::Color(240, 210, 70))
	, indiceMensaje(0)
{
	NPCStrategy::retratoRuta = "resources/hermes/fire_knight.png";
	mensajes = {
		"Hermes: Hercules, lleva este mensaje a Zeus. El camino al Olimpo esta abandonado, pero no puedes detenerte. Sigue ascendiendo y no mires atras."
	};
	std::cerr << "[NPCStrategy] Hermes portrait=" << NPCStrategy::getRetratoRuta() << std::endl;

	setSpriteScaleFactor(6.0f);
	const std::string base = "resources/hermes/png/fire_knight/01_idle/idle_";
	std::vector<std::string> rutas;
	for (int i = 1; i <= 8; ++i) {
		rutas.push_back(base + std::to_string(i) + ".png");
	}
	(void)cargarAnimacion(rutas, 0.12f);
}

const std::string& Hermes::getDialogo() const {
	return mensajes[indiceMensaje];
}

void Hermes::siguienteVisita() {}

Zeus::Zeus(const sf::Vector2f& posicion, const sf::Vector2f& tamanyo)
	: NPCStrategy(posicion, tamanyo, sf::Color(220, 220, 255))
	, dialogo("Zeus: Traes el mensaje que Hermes te dio. Lo he recibido, Hercules; el Olimpo te espera. Sigue ascendiendo, ya estas casi en el Olimpo.")
{
	NPCStrategy::retratoRuta = "resources/Zeus/crystal_mauler.png";
	std::cerr << "[NPCStrategy] Zeus portrait=" << NPCStrategy::getRetratoRuta() << std::endl;
	setSpriteScaleFactor(6.0f);
	const std::string base = "resources/Zeus/animations/PNG/idle/idle_";
	std::vector<std::string> rutas;
	for (int i = 1; i <= 8; ++i) {
		rutas.push_back(base + std::to_string(i) + ".png");
	}
	(void)cargarAnimacion(rutas, 0.12f);
}

const std::string& Zeus::getDialogo() const {
	return dialogo;
}

Hades::Hades(const sf::Vector2f& posicion, const sf::Vector2f& tamanyo)
	: NPCStrategy(posicion, tamanyo, sf::Color(160, 60, 60))
	, dialogo("Hades: Cada paso te acerca a mi reino.")
{
}

const std::string& Hades::getDialogo() const {
	return dialogo;
}
