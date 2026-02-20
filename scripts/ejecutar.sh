#!/bin/bash

# Script para ejecutar el ejemplo de OpenCV
# Determinar la carpeta raíz del proyecto
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

echo "======================================"
echo "  Ejemplo de OpenCV con C++"
echo "======================================"
echo ""

# Compilar siempre (incremental) para detectar cambios
echo "Compilando..."
mkdir -p "$PROJECT_ROOT/build"
cd "$PROJECT_ROOT/build"
cmake ..
make
cd "$PROJECT_ROOT"

# Verificar si la compilación fue exitosa
if [ ! -f "$PROJECT_ROOT/build/ejemplo_opencv" ]; then
    echo "Error: La compilación falló."
    exit 1
fi

# Ejecutar el programa
echo "Ejecutando el programa..."
echo ""
"$PROJECT_ROOT/build/ejemplo_opencv"
