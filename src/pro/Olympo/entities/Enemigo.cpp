#include "Enemigo.h"

Enemy::Enemy() : Personaje({30.f,30.f}, sf::Color(240,100,120)) {
}

sf::RectangleShape& Enemy::forma() {
    return Personaje::forma();
}

sf::Vector2f& Enemy::velocidad() {
    return Personaje::velocidad();
}

bool Enemy::vivo() const {
    return estaVivo();
}

void Enemy::establecerEstado(bool valor) {
    establecerVivo(valor);
}

bool Enemy::estaVivo() const
{
    return Personaje::estaVivo();
}

void Enemy::establecerVivo(bool valor)
{
    Personaje::establecerVivo(valor);
}