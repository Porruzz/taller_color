#!/bin/bash

echo "==========================================="
echo "  Instalando Cámara Virtual (v4l2loopback)"
echo "==========================================="
echo ""

# Verificar si ya está instalado
if lsmod | grep -q v4l2loopback; then
    echo "✓ v4l2loopback ya está cargado"
else
    echo "Instalando v4l2loopback..."
    
    # Instalar el paquete
    sudo apt update
    sudo apt install -y v4l2loopback-dkms v4l2loopback-utils
    
    # Cargar el módulo
    echo ""
    echo "Cargando módulo v4l2loopback..."
    sudo modprobe v4l2loopback devices=1 video_nr=10 card_label="VirtualCam" exclusive_caps=1
    
    if [ $? -eq 0 ]; then
        echo ""
        echo "✓ Cámara virtual creada exitosamente!"
        echo ""
        echo "Dispositivo creado: /dev/video10"
        ls -l /dev/video10
        
        echo ""
        echo "==========================================="
        echo "  Para alimentar la cámara virtual:"
        echo "==========================================="
        echo ""
        echo "Opción 1 - Desde un archivo de video:"
        echo "  ffmpeg -re -i video.mp4 -f v4l2 /dev/video10"
        echo ""
        echo "Opción 2 - Patrón de prueba:"
        echo "  ffmpeg -re -f lavfi -i testsrc=size=640x480:rate=30 -f v4l2 /dev/video10"
        echo ""
        echo "Opción 3 - Usar una imagen en bucle:"
        echo "  ffmpeg -loop 1 -re -i imagen.jpg -f v4l2 -pix_fmt yuv420p /dev/video10"
        echo ""
        echo "Después de ejecutar uno de estos comandos, podrás usar"
        echo "la cámara virtual en el programa de OpenCV."
        echo ""
    else
        echo ""
        echo "✗ Error al cargar el módulo v4l2loopback"
        echo "Verifica que tu kernel soporta módulos dinámicos"
    fi
fi

echo ""
echo "==========================================="
echo "  Para hacer permanente (opcional):"
echo "==========================================="
echo "sudo sh -c 'echo v4l2loopback > /etc/modules-load.d/v4l2loopback.conf'"
echo "sudo sh -c 'echo \"options v4l2loopback devices=1 video_nr=10 card_label=VirtualCam exclusive_caps=1\" > /etc/modprobe.d/v4l2loopback.conf'"
echo ""
