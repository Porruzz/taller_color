#!/bin/bash

# Determinar la carpeta raíz del proyecto
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

echo "==========================================="
echo "  Creando video de prueba"
echo "==========================================="
echo ""

# Verificar si ffmpeg está instalado
if ! command -v ffmpeg &> /dev/null; then
    echo "ffmpeg no está instalado. Instalando..."
    sudo apt update
    sudo apt install -y ffmpeg
fi

echo "Generando video de prueba con patrón en la raíz del proyecto..."
echo ""

# Crear un video de prueba de 10 segundos
ffmpeg -f lavfi -i testsrc=duration=10:size=640x480:rate=30 \
       -f lavfi -i sine=frequency=1000:duration=10 \
       -pix_fmt yuv420p "$PROJECT_ROOT/video_prueba.mp4" -y

if [ $? -eq 0 ]; then
    echo ""
    echo "✓ Video creado: $PROJECT_ROOT/video_prueba.mp4"
    echo ""
    echo "Ahora puedes:"
    echo "1. Abrir el video con el programa modificado"
    echo "2. Usar el video con una cámara virtual:"
    echo "   ffmpeg -re -i \"$PROJECT_ROOT/video_prueba.mp4\" -f v4l2 /dev/video10"
    echo ""
    ls -lh "$PROJECT_ROOT/video_prueba.mp4"
else
    echo ""
    echo "✗ Error al crear el video"
fi

echo ""
echo "==========================================="
