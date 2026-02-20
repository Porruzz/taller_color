#!/bin/bash

# Determinar la carpeta raíz del proyecto
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

echo "╔══════════════════════════════════════════════════════════╗"
echo "║  ACTIVAR CÁMARA FÍSICA DEL PORTÁTIL                     ║"
echo "╚══════════════════════════════════════════════════════════╝"
echo ""

echo "🔍 Paso 1: Verificando módulos del kernel..."
echo "─────────────────────────────────────────────────"

# Verificar si el módulo uvcvideo está cargado
if lsmod | grep -q uvcvideo; then
    echo "✓ Módulo uvcvideo YA está cargado"
else
    echo "✗ Módulo uvcvideo NO está cargado"
    echo "  Cargando módulo uvcvideo..."
    sudo modprobe uvcvideo
    
    if [ $? -eq 0 ]; then
        echo "  ✓ Módulo uvcvideo cargado exitosamente"
    else
        echo "  ✗ Error al cargar el módulo"
    fi
fi

echo ""
echo "🔍 Paso 2: Verificando dispositivos de video..."
echo "─────────────────────────────────────────────────"

# Esperar un momento para que el dispositivo se inicialice
sleep 2

if ls /dev/video* 2>/dev/null; then
    echo ""
    echo "✓ Dispositivos encontrados!"
    echo ""
    
    # Mostrar información detallada
    for device in /dev/video*; do
        echo "📹 Dispositivo: $device"
        ls -l "$device"
    done
    
else
    echo "✗ NO se encontraron dispositivos /dev/video*"
    echo ""
    echo "Posibles causas:"
    echo "1. La cámara puede estar deshabilitada en BIOS/UEFI"
    echo "2. El driver no es compatible con tu cámara"
    echo "3. Problema de hardware"
    echo ""
    echo "Intentando ver dispositivos USB..."
    lsusb
fi

echo ""
echo "🔍 Paso 3: Verificando permisos..."
echo "─────────────────────────────────────────────────"

if groups | grep -q video; then
    echo "✓ Tu usuario está en el grupo 'video'"
else
    echo "✗ Tu usuario NO está en el grupo 'video'"
    echo ""
    echo "Agregando tu usuario al grupo video..."
    sudo usermod -a -G video $USER
    echo ""
    echo "⚠️  IMPORTANTE: Debes CERRAR SESIÓN y volver a entrar"
    echo "   para que los cambios surtan efecto."
fi

echo ""
echo "🔍 Paso 4: Probando la cámara..."
echo "─────────────────────────────────────────────────"

if ls /dev/video* 2>/dev/null; then
    echo ""
    echo "Ejecutando diagnóstico de OpenCV..."
    echo ""
    "$PROJECT_ROOT/build/diagnostico_camara"
    
    echo ""
    echo "╔══════════════════════════════════════════════════════════╗"
    echo "║  SIGUIENTE PASO                                          ║"
    echo "╚══════════════════════════════════════════════════════════╝"
    echo ""
    echo "Si viste cámaras disponibles arriba, ejecuta:"
    echo "    $PROJECT_ROOT/scripts/ejecutar.sh"
    echo ""
    echo "Y selecciona la opción 2 (Abrir la cámara)"
    echo ""
    
else
    echo "❌ Aún no se detecta la cámara"
    echo ""
    echo "═══════════════════════════════════════════════════════════"
    echo "  SOLUCIONES ADICIONALES:"
    echo "═══════════════════════════════════════════════════════════"
    echo ""
    echo "1. Verifica en BIOS/UEFI que la cámara esté habilitada"
    echo ""
    echo "2. Verifica con dmesg si hay errores:"
    echo "   sudo dmesg | grep -i video"
    echo "   sudo dmesg | grep -i camera"
    echo ""
    echo "3. Instala cheese para probar la cámara:"
    echo "   sudo apt install cheese"
    echo "   cheese"
    echo ""
    echo "4. Verifica dispositivos PCI:"
    echo "   lspci | grep -i multimedia"
    echo ""
    echo "5. Si nada funciona, puede ser cámara integrada (no USB):"
    echo "   sudo apt install v4l-utils"
    echo "   v4l2-ctl --list-devices"
    echo ""
fi

echo ""
echo "╔══════════════════════════════════════════════════════════╗"
echo "║  FIN DEL DIAGNÓSTICO                                     ║"
echo "╚══════════════════════════════════════════════════════════╝"
