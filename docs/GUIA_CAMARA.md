# GUÍA RÁPIDA: Problemas con la Cámara en OpenCV

## 🔍 Problema: "No se pudo abrir la cámara"

### ✅ Paso 1: Diagnóstico
```bash
./diagnosticar.sh
```

### 📋 Tres Caminos Principales:

┌─────────────────────────────────────────────────────────┐
│  ¿TIENES CÁMARA FÍSICA?                                 │
└─────────────────────────────────────────────────────────┘
                       │
       ┌───────────────┴───────────────┐
       │                               │
    SÍ ✓                            NO ✗
       │                               │
       ▼                               ▼
┌──────────────────┐         ┌─────────────────────┐
│ SOLUCIÓN A:      │         │ SOLUCIÓN B:         │
│ Activar cámara   │         │ Cámara Virtual      │
│ física           │         │ o usar imágenes     │
└──────────────────┘         └─────────────────────┘


## 🔧 SOLUCIÓN A: Activar Cámara Física

### A1. Verificar conexión:
```bash
# ¿Existe el dispositivo?
ls -l /dev/video*

# Si NO existe, cargar driver:
sudo modprobe uvcvideo

# Verificar de nuevo
ls -l /dev/video*
```

### A2. Verificar permisos:
```bash
# ¿Estás en el grupo 'video'?
groups | grep video

# Si NO, agrégalo:
sudo usermod -a -G video $USER
# Luego CIERRA SESIÓN y vuelve a entrar
```

### A3. Instalar herramientas:
```bash
sudo apt install v4l-utils
v4l2-ctl --list-devices
```

### A4. Probar cámara:
```bash
./diagnostico_camara
# Te dirá qué índice usar (0, 1, 2, etc.)
```


## 🎥 SOLUCIÓN B: Cámara Virtual (Para pruebas)

### B1. Instalar cámara virtual:
```bash
./instalar_camara_virtual.sh
```

### B2. Alimentar con contenido (elige uno):

**Opción 1 - Patrón de prueba (más fácil):**
```bash
# En una terminal, ejecuta:
ffmpeg -re -f lavfi -i testsrc=size=640x480:rate=30 -f v4l2 /dev/video10

# Deja esta terminal corriendo
```

**Opción 2 - Desde la imagen de ejemplo:**
```bash
ffmpeg -loop 1 -re -i imagen_ejemplo.jpg -f v4l2 -pix_fmt yuv420p /dev/video10
```

**Opción 3 - Video de prueba:**
```bash
./crear_video_prueba.sh
ffmpeg -re -i video_prueba.mp4 -f v4l2 /dev/video10
```

### B3. Ejecutar programa (en OTRA terminal):
```bash
# Mientras ffmpeg sigue corriendo...
./ejecutar.sh
# Selecciona opción 2 (Abrir cámara)
```

### B4. Modificar el código para usar /dev/video10:

En `main.cpp`, cambia la función `abrirCamara`:
```cpp
void abrirCamara(int dispositivoId = 10) {  // Cambiar de 0 a 10
    // ... resto del código
}
```

Recompila:
```bash
cd build && make && cd ..
```


## 🖼️ SOLUCIÓN C: Solo Imágenes (Sin cámara)

No necesitas cámara para aprender OpenCV:

### C1. Ejecutar programa:
```bash
./ejecutar.sh
```

### C2. Usar funciones sin cámara:
- **Opción 1**: Abrir y ver imágenes
- **Opción 3**: Procesamiento de imágenes (filtros)

### C3. Agregar tus propias imágenes:
```bash
# Copia cualquier imagen al directorio
cp /ruta/a/tu/imagen.jpg .

# Luego en el programa, especifica la ruta
```


## 🆘 Troubleshooting Extra

### La cámara está ocupada por otro programa:
```bash
# Ver qué proceso la está usando
lsof /dev/video0

# Cerrar ese proceso
sudo fuser -k /dev/video0
```

### Estás en VirtualBox:
1. Apaga la VM
2. Configuración → USB
3. Habilita USB 2.0/3.0
4. Agrega filtro para tu cámara
5. Inicia la VM

### Estás en VMware:
1. VM → Settings → USB Controller
2. Enable USB Controller
3. Connect Camera
4. Reboot VM


## 🎯 Resumen Rápido

| Situación | Comando |
|-----------|---------|
| **Diagnosticar** | `./diagnosticar.sh` |
| **Ver cámaras disponibles** | `./diagnostico_camara` |
| **Crear cámara virtual** | `./instalar_camara_virtual.sh` |
| **Alimentar cámara virtual** | `ffmpeg -re -f lavfi -i testsrc=size=640x480:rate=30 -f v4l2 /dev/video10` |
| **Ejecutar programa** | `./ejecutar.sh` |
| **Solo imágenes** | Opción 1 o 3 del menú |


## 📝 Notas Importantes

1. **Cámara virtual**: Necesitas DOS terminales
   - Terminal 1: ffmpeg (alimentando la cámara)
   - Terminal 2: ./ejecutar.sh (tu programa)

2. **Permisos**: Si cambias grupos, DEBES cerrar sesión

3. **Sin cámara física**: Las opciones 1 y 3 del programa funcionan perfectamente

4. **Máquinas virtuales**: Suelen tener problemas con cámaras. La cámara virtual es tu mejor opción.
