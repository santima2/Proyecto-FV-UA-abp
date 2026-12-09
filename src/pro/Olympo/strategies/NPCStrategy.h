#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "../entities/ObjetoMapa.h"

class NPCStrategy : public ObjetoMapa {
public:
	NPCStrategy(const sf::Vector2f& posicion, const sf::Vector2f& tamanyo, const sf::Color& color,
				float rangoDialogo = 90.f);

	void actualizar(float dt) override;
	void dibujar(sf::RenderWindow& window) const override;
	sf::FloatRect getHitbox() const override;
	bool estaActivo() const override;
	void desactivar() override;

	bool jugadorCerca(const sf::FloatRect& hitboxJugador) const;
	virtual const std::string& getDialogo() const = 0;
	virtual const std::string& getRetratoRuta() const;
	virtual void siguienteVisita() {}
	void actualizarProximidadJugador(const sf::FloatRect& hitboxJugador);
	void setSpriteScaleFactor(float factor);

protected:
	bool cargarAnimacion(const std::vector<std::string>& rutas, float frameTime);
	void ajustarSpriteAlHitbox();

	sf::RectangleShape cuerpo;
	sf::Sprite sprite;
	std::vector<sf::Texture> frames;
	float frameTime;
	float timerAnim;
	std::size_t frameActual;
	float rangoDialogo;
	bool spriteDisponible;
	float spriteScaleFactor;
	bool jugadorCercaAntes = false;
	std::string retratoRuta;
};

class Hermes : public NPCStrategy {
public:
	Hermes(const sf::Vector2f& posicion, const sf::Vector2f& tamanyo);
	const std::string& getDialogo() const override;
	void siguienteVisita() override;

private:
	std::vector<std::string> mensajes;
	mutable std::size_t indiceMensaje = 0;
};

class Zeus : public NPCStrategy {
public:
	Zeus(const sf::Vector2f& posicion, const sf::Vector2f& tamanyo);
	const std::string& getDialogo() const override;

private:
	std::string dialogo;
};

class Hades : public NPCStrategy {
public:
	Hades(const sf::Vector2f& posicion, const sf::Vector2f& tamanyo);
	const std::string& getDialogo() const override;

private:
	std::string dialogo;
};
