# Creamos la librería para el motor
add_library(libEngine STATIC)

# Añadimos los .cpp que haya dentro de engine (como tus físicas)
target_sources(libEngine PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/MotorFisicas.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/HUD.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Mapa.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/ColisionMapa.cc"
    "${CMAKE_CURRENT_SOURCE_DIR}/ColisionesSimples.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/CargadorEntidades.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/tinyxml2.cpp"
)

# Indicamos dónde están los .h de esta carpeta
target_include_directories(libEngine PUBLIC 
    "${CMAKE_CURRENT_SOURCE_DIR}"
)