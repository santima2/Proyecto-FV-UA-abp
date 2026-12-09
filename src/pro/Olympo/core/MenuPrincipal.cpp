//santi

#include "MenuPrincipal.h"
#include "Juego.h"
#include "Jugando.h"
#include "Opciones.h"


MenuPrincipal::MenuPrincipal(float width, float height){
    anchoV = width;
    altoV = height;
    clickAnterior = false;
}

void MenuPrincipal::entrar(){
    // 1. Cargar recursos
    if (!textFondo.loadFromFile("resources/MenuPrincipal/Fondo.png")) {
        std::cerr << "Error cargando la imagen Fondo.png";
        exit(0);
    }
    
    if (!textLogo.loadFromFile("resources/MenuPrincipal/logo.png")) {
        std::cerr << "Error cargando la imagen logo.png";
        exit(0);
    }

    if (!textBotones.loadFromFile("resources/MenuPrincipal/BotonesMenu.png")) {
        std::cerr << "Error cargando la imagen BotonesMenu.png";
        exit(0);
    }
    Juego::getInstance().cargarMusica("resources/MenuPrincipal/MusicaMenu.mp3");


    spriteFondo.setTexture(textFondo);
    spriteFondo.setScale(
        anchoV / static_cast<float>(textFondo.getSize().x), 
        altoV / static_cast<float>(textFondo.getSize().y)
    );

    spriteLogo.setTexture(textLogo);
    spriteLogo.setScale(1.1f, 1.1f);
    spriteLogo.setPosition(anchoV / 2.f - spriteLogo.getGlobalBounds().width / 2.f, 50.f);

    btnNuevaPartida = Boton(textBotones, sf::IntRect(25, 105,       225, 44), sf::IntRect(265, 105,       225, 44), {anchoV/2.f, 480.f}, {2.0f, 2.0f});
    btnOpciones         = Boton(textBotones, sf::IntRect(25, 105+88,    225, 42), sf::IntRect(265, 105+88,    225, 42), {anchoV/2.f, 560.f}, {2.0f, 2.0f});
    btnSalir            = Boton(textBotones, sf::IntRect(25, 105+132,   225, 44), sf::IntRect(265, 105+132,   225, 44), {anchoV/2.f, 640.f}, {2.0f, 2.0f});

}

void MenuPrincipal::actualizarTick(float dt) {
    sf::RenderWindow& window = Juego::getInstance().getWindow();
    sf::Vector2i mousePosI = sf::Mouse::getPosition(window);
    sf::Vector2f mousePos(static_cast<float>(mousePosI.x), static_cast<float>(mousePosI.y));

    bool clickActual = sf::Mouse::isButtonPressed(sf::Mouse::Left);
    int botonHover = checkClick(mousePos);

    if (clickActual && !clickAnterior) {
        if (botonHover != 0) {
            presionarBoton(botonHover);
        }
    }
    else if (!clickActual && clickAnterior) {
        liberarBoton();
        
        if (botonHover == 1) {
            Juego::getInstance().resetVidas(3);
            Juego::getInstance().cambiarEscena(new Jugando("resources/nivel 1/nivel1.tmx"));
        } 
        else if (botonHover == 2) { // Opciones
            Juego::getInstance().cambiarEscena(new Opciones(anchoV, altoV));
            return; // OBLIGATORIO
        }
        else if (botonHover == 3) {
            Juego::getInstance().cambiarEscena(new Opciones(anchoV, altoV));        
        }
        else if (botonHover == 4) {
            window.close();
        }
    } // Aquí se cerraba mal en tu código original

    clickAnterior = clickActual; // Ahora esta línea está dentro de la función
}


void MenuPrincipal::dibujar(sf::RenderWindow& window, float percentTick){
    window.setView(window.getDefaultView());//restaura camara

    window.draw(spriteFondo);
    window.draw(spriteLogo);
    btnNuevaPartida.draw(window);
    btnOpciones.draw(window);
    btnSalir.draw(window);
}

void MenuPrincipal::salir(){
    // Liberar memoria si hiciera falta
}



/*
//Dibuja el menu inicial
void MenuPrincipal::draw(sf::RenderWindow &window) {
    window.draw(spriteFondo);
    window.draw(spriteLogo);
    btnNuevaPartida.draw(window);
    btnContinuarPartida.draw(window);
    btnOpciones.draw(window);
    btnSalir.draw(window);

}*/
/*
1- Nueva Partida
2- Continuar
3- Opciones
4- Salir
*/

int MenuPrincipal::checkClick(sf::Vector2f mousePos) {
    if (btnNuevaPartida.contienePunto(mousePos))
        return 1;
    else if (btnOpciones.contienePunto(mousePos)) 
        return 3;
    else if (btnSalir.contienePunto(mousePos)) 
        return 4;
    else 
        return 0;
}

void MenuPrincipal::presionarBoton(int boton) {
    // Solo cambia el TextureRect, NO el Origin
    if (boton == 1) {
        btnNuevaPartida.presionar();
    } else if (boton == 3) {
        btnOpciones.presionar();
    } else if (boton == 4) {
        btnSalir.presionar();
    }
}

void MenuPrincipal::liberarBoton() {
    // Restaurar a las posiciones originales de la textura
    btnNuevaPartida.soltar();
    btnOpciones.soltar();
    btnSalir.soltar();
}

void MenuPrincipal::manejarEventos(sf::RenderWindow& window, const sf::Event& event) {
    // Si necesitas manejar eventos específicos de la ventana para el menú, hazlo aquí.
    // De momento se puede quedar vacío ya que el ratón se gestiona en actualizarTick().
}