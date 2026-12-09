#include "Personaje.h"

Personaje::Personaje(const sf::Vector2f& tamanyo, const sf::Color& color)
{
    forma_.setSize(tamanyo);
    forma_.setFillColor(color);
}

sf::RectangleShape& Personaje::forma()
{
    return forma_;
}

sf::Vector2f& Personaje::velocidad()
{
    return velocidad_;
}

const sf::Vector2f& Personaje::velocidad() const
{
    return velocidad_;
}

bool Personaje::estaVivo() const
{
    return vivo_;
}

void Personaje::establecerVivo(bool valor)
{
    vivo_ = valor;
}

Proyectil::Proyectil() {

    forma_.setSize({18.f,8.f});
    forma_.setFillColor(sf::Color(255,230,120));
}

sf::RectangleShape& Proyectil::forma(){
    return forma_;
}

sf::Vector2f& Proyectil::velocidad(){
    return velocidad_;
}

float& Proyectil::vida(){
    return vida_;
}

bool Proyectil::vivo() const{
    return vivo_;
}

void Proyectil::establecerVivo(bool valor){
    vivo_ = valor;
}