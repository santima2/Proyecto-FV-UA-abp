#!/bin/bash

# 1. Limpiar recursos antiguos
echo "Limpiando recursos antiguos..."
rm -rf src/pro/Olympo/resources/*

# 2. Descargar desde Dropbox
# He usado el enlace que aparece en tu log de terminal
echo "Descargando recursos desde Dropbox..."
wget -O recursos.zip "https://www.dropbox.com/scl/fo/5lytd3w1fd9m8twi1fpil/AB5M6Q5jr0IoUFHiAXalJRU?rlkey=tg4qirezs03onj33k7s4g2i5t&st=i9egfgsj&dl=1"

# 3. Descomprimir
# Usamos -o para que sobrescriba sin preguntar
echo "Descomprimiendo..."
unzip -o recursos.zip -d src/pro/Olympo/resources/

# 4. Limpiar temporal
rm recursos.zip

echo "Recursos listos para usar."