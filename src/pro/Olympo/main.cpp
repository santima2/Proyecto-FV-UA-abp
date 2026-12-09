#include "Juego.h"
#include "Jugando.h"
#include "MenuPrincipal.h"

int main() {
    Juego& juego = Juego::getInstance();

    //resolucion
    float ancho = 1920.f;
    float alto = 1080.f;
    
    // Creamos la escena y se la enchufamos al juego
    MenuPrincipal* menu = new MenuPrincipal(ancho, alto);
    juego.cambiarEscena(menu);
    
    juego.run();
    
    return 0;
}