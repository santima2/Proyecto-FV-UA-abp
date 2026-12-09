# SHEET 1

## TÍTULO JUEGO
Olympo

## SISTEMA DEL JUEGO
Olympo es un videojuego de plataformas donde controlas a un joven Hércules en su ascenso hacia el Olimpo. El movimiento principal se basa en las Sandalias de Hermes, que te permiten dar saltos mágicos en el aire para esquivar trampas y enemigos. El Rayo de Zeus (distancia) y Espada (cuerpo a cuerpo) como armas principales para lanzar ataques y derrotar a las criaturas que encuentra por el camino. Para recuperar salud, el jugador debe recolectar Néctar de los Dioses esparcido por el mapa o protegido por enemigos.  

## PÚBLICO AL QUE VA DIRIGIDO
Dirigido a un público infantil y juvenil (8–18 años) aficionado a los videojuegos de plataformas y acción, con interés en mecánicas de movimiento dinámicas, combates accesibles y aventuras inspiradas en la mitología griega.

## RESUMEN DE LA HISTORIA DEL JUEGO
Hércules recibe el encargo de Hermes de llevar un mensaje hasta el Olimpo y entregárselo directamente a Zeus. No le explican qué contiene ni por qué no puede enviarse de otra manera; solo le dicen que tiene que llegar a sus manos. El problema es que el antiguo camino al Olimpo lleva años sin usarse y está muy deteriorado. Los dioses ya no bajan por allí y nadie se ha ocupado de mantenerlo. La única forma de llegar es subir por ese trayecto abandonado. Hércules comienza el ascenso usando lo que queda del camino y la propia montaña. No hay ceremonias ni pruebas formales: simplemente tiene que avanzar y no caer. Cuanto más sube, más evidente es que ese sendero no estaba pensado para recorrer a menudo.

## PUNTOS ÚNICOS DEL JUEGO
* Plataformas que recuerdan tus acciones: por ejemplo si ya has saltado una vez, al volver a pisar se rompe.
* Objetos que te ayudan a pasar los niveles para saltar más o para matar a los enemigos.
* Rompe la cuarta pared diciendo comentarios el juego sobre las cosas que haces.
* Historia única basada en la mitología griega.

## JUEGOS PARECIDOS
* Super Mario Bros: Wonder
* Celeste
* Katana Zero
* Ori and the blind Forest 
* Hollow Knight
* Sea of Stars

---

# SHEET 2

## JUGABILIDAD

### Como se progresa en el juego
El jugador progresa superando niveles de plataformas, avanzando verticalmente en su ascenso hacia el Olimpo. Cada nivel introduce nuevas trampas, enemigos y desafíos que requieren dominar el movimiento aéreo mediante las Sandalias de Hermes y el uso estratégico del Rayo de Zeus.

### Misiones y estructura de retos
Los retos se basan en la superación de secciones de plataformas, esquiva de trampas, eliminación de enemigos y exploración del entorno. Los niveles están diseñados con una dificultad progresiva, combinando fases de precisión en el salto con enfrentamientos sencillos que aumentan en complejidad conforme avanza el juego.

### Estructuras de puzzle
El juego incorpora puzzles ambientales sencillos basados en el uso del movimiento aéreo y la observación del entorno. Estos puzzles requieren calcular saltos, tiempos para avanzar, sin romper el ritmo de la acción.

### Objetivos del juego
El objetivo principal del jugador es guiar al joven Hércules hasta el Olimpo, superando los desafíos del ascenso. A nivel jugable, el jugador debe completar niveles, derrotar enemigos, evitar trampas y recolectar Néctar de los Dioses para mantener la salud y avanzar en la aventura.

## CUANTIFICACIÓN

### Lugares en los que se desarrolla el juego
El juego se desarrolla en tres grandes lugares:
* Las Faldas del Monte
* El Paso de las Nubes
* Las Puertas de Oro

### Número de niveles
En nuestro Olympo constarán 3 niveles diferentes.

### Número de NPC’s
En Olympo hay un protagonista que es Hércules y 3 secundarios como Hermes el que entrega el paquete, Hades uno de los enemigos y Zeus.

### Número de armas
El jugador podrá usar 2 tipos diferentes de armas en los niveles. Estos dos serán: el Rayo de Zeus y el otro es la Espada.

---

# SHEET 3

## SISTEMA VISUAL
En cuanto al apartado de HUD, aparece un contador de las monedas recogidas durante la partida, el número de vidas que te quedan (puedes recoger más durante la partida), y el botón de pausa.
El apartado gráfico estaría inspirado en juegos como celeste o katana zero, es decir, juegos en 2D con estilo pixel art, la cámara seguirá al personaje y no cambiará de vista en ningún momento. 

## CONTROLES
Los controles del juego serían lo estándar en juegos hoy en día:

### Movilidad 
* **W / Espacio / FlechaArriba:** Moverse en vertical hacia arriba.
* **D / FlechaDerecha:** Moverse en horizontal hacia la derecha.
* **A / FlechaIzquierda:** Moverse en horizontal hacia la izquierda.
* **Tecla espaciadora:** Salto.

### Otras mecánicas
* **Doble salto:** darle dos veces a la tecla espaciadora
* **R:** Lanzar Rayo de Zeus.
* **F:** Ataque cuerpo a cuerpo.

## SONIDO
Se ha implementado distinta música para el menú principal y para cada uno de los niveles. También tenemos una opción para subir y bajar el volumen en el menú principal y durante estás jugando al juego.

---

# SHEET 4

## REGLAS DEL JUEGO

### FÍSICAS
Gravedad constante, distinta fricción en suelo y aire para desacelerar el movimiento horizontal, inercia en cambios de dirección. Sistema de colisiones con hitboxes rectangulares entre Hércules, entorno, enemigos y objetos.

### MOVIMIENTO
* Saltar
* Lanzar Rayo de Zeus
* Atacar cuerpo a cuerpo
* Mecánicas especiales: Doble salto (Sandalias de Hermes) y escalar

### OBJETOS
Néctar de los Dioses (+1 vida), Monedas (coleccionables), Checkpoints (guardado). Plataformas: que se rompen al segundo uso y reaparecen.

### ACCIONES
Combate: Rayo de Zeus (proyectil, 1 daño). Daño por contacto (1 punto, 1s invulnerabilidad). Interacciones: Recoger objetos (automático), romper la cuarta pared (comentarios de los personajes).

## TRANSICIÓN DE PANTALLAS

### DIAGRAMA DE TRANSICIÓN DE PANTALLAS
Flujo: Título → Menú Principal → Nivel → Pausa/Resultados → Siguiente/Menú. 

### DESCRIPCIÓN DE LAS PANTALLAS
* **Título:** Logo OLYMPO, fondo Monte Olimpo, música épica.
* **Menú Principal:** Nueva Partida, Opciones, Salir.
* **Gameplay:** HUD(corazones, monedas, pausa). Cámara sigue a Hércules.
* **Pausa:** Semi-transparente. Reanudar, Opciones, Salir.
* **Resultados:** Puntuación, Continuar, Salir.
* **Opciones:** Volumen, controles.

## PANTALLAS DEL JUEGO
1. Faldas del Monte
2. Paso de las Nubes
3. Puertas de Oro

## MENÚS

### OPCIONES DEL JUEGO
Opciones: Audio (subir volumen, bajar volumen).

### REJUGAR Y SALVAR
Checkpoints. Si mueres y aún te quedan vidas, pero has cogido un checkpoint, reapareces desde ahí.
Cuando te pasas los niveles acabas con una puntuación que puedes mejorar volviendo a jugar el juego.

---

# SHEET 5

## HISTORIA

### HISTORIA DE FONDO
Hace milenios que los dioses no interactúan con los mortales. El  sendero al Olimpo, en su día majestuoso, ha sido empobrecido y reclamado por la naturaleza salvaje y las criaturas que han anidado en sus ruinas. Hércules, un joven con una fuerza increíble es elegido por Hermes para entregar un mensaje sellado a Zeus en el Olimpo.

### ELEMENTOS PRINCIPALES
El Mensaje Sellado (un objeto que Hércules porta y nunca debe abrir), las Sandalias de Hermes (el motor de la jugabilidad), la espada (arma principal de cuerpo a cuerpo del protagonista), el Rayo de Zeus y el Néctar de los Dioses (esparcidos por el camino y que harán recuperar vida a nuestro protagonista), las monedas (coleccionable para aumentar la puntuación).

El viaje se divide en tres actos:
* **Las faldas del monte:** Ruinas, vegetación y criaturas salvajes.
* **El paso de las nubes:** Tormentas y plataformas flotantes inestables.
* **Las Puertas de Oro:** La entrada al Olimpo, protegida por los antiguos guardianes del frío.

## MUNDO DEL JUEGO

### APARIENCIA GENERAL
El mundo debe traer la cultura y estética característica de la antigua Grecia y los dioses mitológicos a la pantalla. Ropajes, columnas, otras estructuras, debe de ser claro la época en la que está basado y no pasar por alto ni incluir modernidades que no existieran en esos tiempos.

### ÁREA 1: Las faldas del monte
* **Descripción:** Es la primera etapa del trayecto, está basado en un camino montañero “poco fiable” y con alguna criatura salvaje.
* **Características físicas:** Un paisaje de monte, poca luz. Vegetación y naturaleza. Partes peligrosas por acantilados u otras caídas a la muerte.
* **Niveles que usan esta área:** 1 (Nivel 1)
* **Conexión con otras áreas:** Conecta con el paso de las nubes.

### ÁREA 2: El paso de las nubes
* **Descripción:** Es la segunda etapa, caracterizada por su excitante plataformeo.
* **Características físicas:** Un gran cielo morado ilumina la escena, este área es básicamente muchas plataformas en distintas posiciones y de distintos tamaños.
* **Niveles que usan esta área:** 1 (Nivel 2)
* **Conexión con otras áreas:** Conecta con las faldas del monte y Las Puertas de Oro.

### ÁREA 3: Las Puertas de Oro
* **Descripción:** Es la última etapa y más complicada. Te enfrentas a guardianes que no quieren dejarte pasar.
* **Características físicas:** Poca variación de plataforma, está más centrado en el combate.
* **Niveles que usan esta área:** 1 (Nivel 3)
* **Conexión con otras áreas:** Conecta con el paso de las nubes.

## PERSONAJES

### PERSONAJE 1: HÉRCULES
* **Historia de fondo:** Es un joven con aspiración de héroe, con grandes aptitudes físicas. Un poco torpe pero decidido y valiente.
* **Personalidad:** Optimista, valiente y algo parlanchín (rompe la cuarta pared)
* **Apariencia y Características físicas:** Túnica roja, pelo revuelto, sandalias.
* **Animaciones:** Caminar, saltar, atacar a distancia, atacar cuerpo a cuerpo, ser dañado.
* **Habilidades:** Doble salto, ataque cuerpo a cuerpo, ataque a distancia
* **Relevancia:** Es el protagonista de la historia y el que los jugadores controlan.
* **Relación con otros personajes:** Tiene relación con “Hades”, cuya intención es interceptar el mensaje. También tiene relación con “Hermes”, quien le envía la tarea de enviar el mensaje al Olimpo.

### PERSONAJE 2: HERMES
* **Historia de fondo:** El Mensajero de los Dioses y el más rápido del Olimpo. En mal estado (no sabemos por qué), decide confiar una misión crucial a un joven aspirante a héroe ya que él no puede completarla.
* **Personalidad:** Es un negociador nato que siempre tiene un truco bajo la manga. Se comunica con el jugador mediante mensajes rápidos y pistas ingeniosas, mostrando una actitud de "hermano mayor" relajado pero exigente.
* **Apariencia y Características físicas:** Musculoso con una armadura roja y dorada. 
* **Animaciones:** Levitar a pocos centímetros del suelo, estar quieto.
* **Relevancia:** Es el que encomienda la aventura a nuestro protagonista
* **Relación con otros personajes:** Tiene relación con “Hércules”.

### PERSONAJE 3: HADES
* **Historia de fondo:** No aparece físicamente en el juego, pero es mencionado. Es el soberano del Inframundo, un dios sofisticado que se siente injustamente relegado a las sombras. Su objetivo es evitar que el mensaje de Hermes llegue a su destino para alterar el orden del Olimpo a su favor.
* **Habilidades:** Enviar enemigos a Hércules.
* **Relevancia:** Intenta arrebatarle el mensaje a Hércules.
* **Relación con otros personajes:** Tiene relación con “Hércules”.

### PERSONAJE 4: ZEUS
* **Historia de fondo:** Es el “jefe” del Olimpo y el padre de Hércules, no va a hacer algo que los demás puedan hacer por él.
* **Personalidad:** Arrogancia y una pereza estratégica; se considera demasiado importante para mover un dedo si puede dar una orden, delegando cualquier esfuerzo en sus subordinados o en su hijo.
* **Apariencia y Características físicas:** Musculoso con una armadura azul, pelirrojo con una gran barba y un gran martillo.
* **Animaciones:** Estar quieto, hablar con el protagonista.
* **Relevancia:** Es el personaje que recibe el mensaje a las puertas del Olimpo
* **Relación con otros personajes:** Tiene relación con “Hércules”.

---

# SHEET 6

## Nivel 1

### Resumen
Es el inicio de la aventura. Hércules se encuentra con Hermes y acepta la misión. Este nivel funciona como tutorial, donde el jugador aprende a moverse por un terreno irregular, usar el doble salto y defenderse de las primeras criaturas salvajes.

### Material de introducción
Hermes frente a Hércules. Le hace entrega del Mensaje Sellado y le advierte que el camino está en ruinas.

* **Objetivos:**
    * Aprender los controles básicos: movimiento, salto y doble salto.
    * Eliminar a los primeros enemigos usando la Espada y el Rayo de Zeus.
    * Recoger el primer frasco de Néctar de los Dioses.
* **Descripción física:** Un entorno de montaña con mucha vegetación y ruinas. La iluminación es tenue (poca luz), transmitiendo la sensación de un camino olvidado.

### Guía del nivel
* **1-1 El Encuentro:** Zona segura para practicar el movimiento. Hércules habla con Hermes y recibe el equipo inicial.
* **1-2 Sendero de Ruinas:** Primeros desfiladeros y plataformas estables. Aparecen enemigos básicos que el jugador debe derrotar para desbloquear el camino. 

### Encuentros
Criaturas salvajes y sombras menores enviadas por Hades para observar al protagonista.

### Material de cierre
Hércules llega a un riesgo elevado. La cámara hace un zoom para la pelea contra el primer jefe, indicando que el ascenso real comienza ahora.

## Nivel 2

### Resumen
El ascenso se vuelve más complicado. Este nivel pone a prueba la maestría con las Sandalias de Hermes y el cálculo de tiempos sobre elementos que desaparecen.

### Material de introducción
* **Objetivos:**
    * Dominar el plataformeo sobre plataformas que se rompen al segundo uso.
* **Descripción física:** Cielo de tonos morados. Multitud de nubes de distintos tamaños.

### Guía del nivel
* **2-1 Tormentas y Viento:** El jugador debe moverse rápido; si pisa dos veces en una plataforma, esta cede.
* **2-2 El Puente Etéreo:** Introducción de plataformas que aparecen y desaparecen. Requiere precisión quirúrgica en el doble salto.

### Encuentros
Criaturas salvajes y sombras menores enviadas por Hades para observar al protagonista.

### Material de cierre
Hércules alcanza una zona donde se encuentra con otro jefe, otro enemigo enviado por Hades para frenar la misión del protagonista.

## Nivel 3

### Resumen
El clímax del juego. Un área lineal centrada en el combate contra los defensores del Olimpo y el enviado final de Hades. Es el nivel más complicado, ya que encima si pierdes todas las vidas tienes que empezar desde el principio.

### Material de introducción
* **Objetivos:**
    * Derrotar al boss
    * Entregar el mensaje a Zeus.
* **Descripción física:** Es un nivel con ambientación gélida ya que cada vez estamos más altos, cerca del Olimpo.

### Guía del nivel
* **3-1 El Patio de los Guardianes:** Combate intenso. El jugador debe usar el Rayo de Zeus para enemigos lejanos y la Espada para los cercanos.
* **3-2 El Ascenso Final:** Última zona donde debes llegar saltando para entregarle el mensaje a Zeus

### Encuentros
Criaturas salvajes y sombras menores enviadas por Hades para observar al protagonista.

### Material de cierre
Hércules entra al Olimpo y encuentra a Zeus. Tras entregar el mensaje, Zeus hace un comentario sarcástico sobre la tardanza. Pantalla de resultados finales (puntos, tiempo y muertes).

---

# SHEET 7

## Implementación IA
### Jefes
La Inteligencia Artificial se aplica exclusivamente a los Jefes que se encuentran al final de los niveles en el juego. El sistema se ha diseñado mediante una máquina de estados que evalúa constantemente el entorno (la posición del jugador y los temporizadores internos) para tomar decisiones en tiempo real.

**Estados de la IA:**
* **Caminando:** Estados neutros de espera o persecución horizontal activa (a velocidad de 110.f). Cuenta con colisión para no atravesar paredes.
* **AtacandoMelee:** Ataque básico con espada de corto alcance.
* **RecibiendoDanyo:** Estado que otorga 1.5 segundos de invulnerabilidad.
* **AtacandoSecundario:** Contraataque especial automático e invulnerable justo tras recibir daño.
* **Muerto:** Desactiva la IA y congela el último frame de la animación en la que aparece en el suelo.

---

# SHEET 8 y 9

## Patrones de diseño

### Singleton
Está implementado en la clase principal Juego, la cual privatiza su constructor y elimina tanto el constructor de copia como el operador de asignación para impedir la creación de instancias externas. El acceso global y controlado al ciclo de vida del motor se realiza mediante el método estático Juego::getInstance(), el cual garantiza que exista una única instancia activa en toda la ejecución del programa encargada de coordinar la ventana, el audio y el bucle principal.

### State
Se ve reflejado en la arquitectura de escenas a través de la clase abstracta EscenaState, permitiendo al Juego delegar el manejo de eventos, la actualización de físicas y el renderizado a la escena que se encuentre activa en cada momento. Además, se aplica de forma interna en la lógica del Boss, donde el comportamiento, las hitboxes de peligro y las animaciones de la inteligencia artificial cambian dinámicamente mediante una máquina de estados controlada por el enumerado EstadoBoss (Idle, Caminando, AtacandoMelee, etc.).

### Factories
Se implementa utilizando la jerarquía polimórfica del juego, donde ObjetoMapa actúa como la clase abstracta de la que heredan entidades concretas como Moneda, Nectar y Enemigo. Las clases creadoras (Factories) encapsulan la lógica de nacimiento de estos objetos: reciben los datos extraídos del archivo .tmx por el CargadorEntidades y evalúan el tipo de entidad para instanciar dinámicamente (new) la subclase específica. Al devolver la entidad instanciada bajo el puntero de su clase, el patrón oculta la complejidad del operador new y desacopla por completo la creación del objeto de su posterior actualización en el motor del nivel.

### Strategy
Se implementa mediante la clase base NPCStrategy, que define una interfaz e infraestructura común para el comportamiento e interacción de los personajes del mapa. Las clases derivadas como Hermes o Zeus actúan como las estrategias intercambiables concretas, encapsulando sus propios algoritmos específicos al sobrescribir funciones virtuales como getDialogo() o siguienteVisita(), permitiendo al motor interactuar con cualquier NPC de forma unificada sin conocer su identidad exacta. Además dentro del código tenemos también la clase Hades pero como no la hemos utilizado no está en el diagrama presente.

### Fachada
Está implementado en la clase Jugando, actúa como una interfaz unificada y simplificada del "motor" interno del nivel de cara al ciclo de vida global controlado por Juego. Al encapsular dentro de sí misma subsistemas sumamente complejos (como el Mapa, la física, el CargadorEntidades, las colisiones y el HUD), evita que la clase central de la aplicación tenga que interactuar con cada uno de ellos de forma individual. De este modo, Juego solo necesita comunicarse con la interfaz simple de Jugando (actualizarTick y dibujar), delegándole por completo la orquestación interna del escenario.

### Diagrama de clases
![](../otros/img/diagrama.jpeg)
---

# SHEET 10

## PLANIFICACIÓN

### Carmen
* **Hito 1:** Desarrollo del prototipo inicial de colisiones (suelo, paredes y detección básica).
* **Hito 2:** Implementación de las plataformas rompibles, colocación de ítems (monedas y néctar) en el mapa y lógica de gestión de vidas/daño. Ajuste de colisiones en rampas.
* **Hito 3:** Creación de la pantalla final y créditos. Selección y gestión de la música ambiental para los tres mapas y las transiciones de victoria/derrota.

### Raúl
* **Hito 1:** Desarrollo del prototipo de físicas y movimiento horizontal/vertical del jugador.
* **Hito 2:** Estructuración de la arquitectura de archivos del proyecto, refactorización de patrones de diseño e integración de sistemas.
* **Hito 3:** Desarrollo íntegro del Boss Goblin (IA, estados de combate y animaciones de muerte). Solución de bugs críticos y crasheos de memoria.

### Álvaro
* **Hito 1:** Desarrollo del prototipo del bucle principal de juego (Main Loop) y gestión del DeltaTime.
* **Hito 2:** Integración del bucle con el motor de físicas, sistema básico de proyectiles y búsqueda de assets visuales.
* **Hito 3:** Perfeccionamiento del sistema de proyectiles (rayo), optimización de hitboxes de ataque y representación visual del disparo.

### Santiago
* **Hito 1:** Desarrollo del prototipo de interfaz de usuario y navegación entre menús.
* **Hito 2:** Implementación de la máquina de estados global, creación del sistema de NPCs con diálogos e integración del HUD.
* **Hito 3:** Gestión avanzada de sonido y volumen global. Soporte en la música de los mapas y efectos sonoros finales.

### Juan
* **Hito 1:** Desarrollo del prototipo de carga de mapas y dibujado de tiles base.
* **Hito 2:** Diseño y montaje del primer nivel completo. Implementación del sistema de animación por frames para el sprite del jugador (Idle, Run, Jump).
* **Hito 3:** Implementación del ataque Melee (cuerpo a cuerpo) del protagonista y pulido estético de los niveles.