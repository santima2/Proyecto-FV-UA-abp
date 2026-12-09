# Creamos la librería para las entidades
add_library(libEntities STATIC)

# Añadimos los .cpp que haya dentro de entities
target_sources(libEntities PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Jugador.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/Enemigo.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Personaje.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Proyectil.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Moneda.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Nectar.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Boss.cpp"

)

# Indicamos dónde están los .h de esta carpeta
target_include_directories(libEntities PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}"
)
