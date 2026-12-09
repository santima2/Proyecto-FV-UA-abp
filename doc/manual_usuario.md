# Manual de Usuario - Proyecto Olympo

Bienvenido al manual de usuario de Olympo. En este documento se detalla cómo instalar el juego, los controles básicos y los elementos principales que te encontrarás durante la partida.

## 1. Instalación y Ejecución
Para poder jugar a Olympo, necesitas compilar el proyecto en un entorno Linux, y haberte descargado los archivos binarios anteriormente.
1. Abre una terminal en la raíz del proyecto.
2. Ejecuta el script: `./setup.sh`
3. Hacer build del proyecto
4. Ejecutar MiJuego

## 2. Controles Básicos
El protagonista responde a los siguientes controles de teclado:
* **Movimiento:** Teclas `A` (Izquierda) y `D` (Derecha), o las flechas.
* **Salto:** Tecla `Espacio`, `W` o la flecha hacia arriba.
* **Ataque Cuerpo a Cuerpo (Melee):** Tecla `F`.
* **Ataque a Distancia (Rayo):** Tecla `R`.

## 3. Interfaz de Usuario (HUD)
Durante la partida, verás información vital en la pantalla:
* **Vidas:** Muestra la cantidad de impactos que puedes recibir antes de reaparecer en el último punto de control.
* **Monedas:** Un contador que registra la riqueza acumulada al explorar el nivel.

## 4. Elementos del Juego
A lo largo de los niveles (Mundo 1, Mundo 2, etc.), interactuarás con diversos elementos:

### 4.1. Recogibles (Items)
* **Monedas:** Repartidas por el mapa, aumentan tu puntuación final.
* **Néctar (Pociones):** Recuperan una vida perdida si has sufrido daño.

### 4.2. Entorno
* **Plataformas Rompibles:** Plataformas inestables que temblarán al pisarlas y se destruirán si te quedas sobre ellas demasiado tiempo.
* **Fosos y Agua:** Caer fuera de los límites del mapa o en ciertas zonas de agua restará una vida y te devolverá al último Checkpoint.
* **NPCs:** Personajes neutrales a los que te puedes acercar para leer sus diálogos.

### 4.3. Enemigos
* **Slimes (Enemigos básicos):** Patrullan de un lado a otro. Evita tocarlos o te quitarán vida. Puedes derrotarlos con tu ataque cuerpo a cuerpo o usando el rayo.
* **El Goblin (Boss):** Un enemigo formidable que te perseguirá si te acercas. Posee un ataque básico cuerpo a cuerpo y un contraataque frontal (voltereta) al recibir daño. Necesitarás asestarle varios golpes para acabar con él.