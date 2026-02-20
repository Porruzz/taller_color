#!/bin/bash

# Determinar la carpeta raíz del proyecto
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

echo "============================================"
echo "  SOLUCIONES PARA PROBLEMAS DE CÁMARA"
echo "============================================"
echo ""

# Check 1: Verificar dispositivos de video
echo "1. Verificando dispositivos de video..."
if ls /dev/video* 2>/dev/null; then
    echo "   ✓ Dispositivos encontrados"
else
    echo "   ✗ No hay dispositivos /dev/video*"
    echo ""
    echo "   SOLUCIÓN A: Si tienes cámara física:"
    echo "   - Verifica que esté conectada (USB o integrada)"
    echo "   - Reinicia el sistema"
    echo "   - Prueba: sudo modprobe uvcvideo"
    echo ""
    echo "   SOLUCIÓN B: Para crear cámara virtual (pruebas):"
    echo "   - sudo apt install v4l2loopback-dkms"
    echo "   - sudo modprobe v4l2loopback"
    echo ""
fi

echo ""
echo "2. Verificando permisos de usuario..."
if groups | grep -q video; then
    echo "   ✓ Usuario está en el grupo 'video'"
else
    echo "   ✗ Usuario NO está en el grupo 'video'"
    echo "   SOLUCIÓN: sudo usermod -a -G video $USER"
    echo "   (Luego cierra sesión y vuelve a entrar)"
fi

echo ""
echo "3. Verificando herramientas v4l..."
if command -v v4l2-ctl &> /dev/null; then
    echo "   ✓ v4l-utils instalado"
    echo ""
    echo "   Dispositivos detectados:"
    v4l2-ctl --list-devices 2>/dev/null || echo "   (ninguno)"
else
    echo "   ✗ v4l-utils NO instalado"
    echo "   SOLUCIÓN: sudo apt install v4l-utils"
fi

echo ""
echo "============================================"
echo "  DIAGNÓSTICO AUTOMÁTICO DE CÁMARA"
echo "============================================"
echo ""

# Compilar herramienta de diagnóstico si no existe
if [ ! -f "$PROJECT_ROOT/build/diagnostico_camara" ]; then
    echo "Compilando herramienta de diagnóstico..."
    mkdir -p "$PROJECT_ROOT/build"
    cd "$PROJECT_ROOT/build"
    cmake ..
    make diagnostico_camara
    cd "$PROJECT_ROOT"
fi

"$PROJECT_ROOT/build/diagnostico_camara"

echo ""
echo "============================================"
echo "  ALTERNATIVAS SIN CÁMARA FÍSICA"
echo "============================================"
echo ""
echo "1. Usar archivos de imagen (ya disponible en main.cpp)"
echo "   - Opción 1 del menú principal"
echo ""
echo "2. Crear video de prueba con ffmpeg:"
echo "   $PROJECT_ROOT/scripts/crear_video_prueba.sh"
echo ""
echo "3. Usar cámara virtual con v4l2loopback:"
echo "   $PROJECT_ROOT/scripts/instalar_camara_virtual.sh"
echo ""
echo "============================================"
