# Creamos la librería para el motor
add_library(libCore STATIC)

# Añadimos los .cpp que haya dentro de engine (como tus físicas)
target_sources(libCore PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Juego.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Jugando.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/MenuPrincipal.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Pausa.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Resultados.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/World.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/subInterfaz/boton.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Opciones.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/PantallaFinal.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../strategies/NPCStrategy.cpp"


    # Si luego añades Motor2D.cpp, lo pones aquí debajo
)

# Indicamos dónde están los .h de esta carpeta
target_include_directories(libCore PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(libCore PUBLIC
    libEntities
    libEngine
)