# Ejemplo de OpenCV con C++

Este proyecto demuestra cómo usar OpenCV con C++ para:
- Abrir y mostrar imágenes
- Capturar video desde la cámara web
- Aplicar filtros y procesamiento de imagen

## Requisitos

- CMake (versión 3.10 o superior)
- OpenCV (versión 4.x recomendada)
- Compilador C++ compatible con C++11

## Instalación de OpenCV en Kali Linux

Si no tienes OpenCV instalado, ejecuta:

```bash
sudo apt update
sudo apt install libopencv-dev python3-opencv
```

## Compilación

### Opción 1: Usando CMake (recomendado)

```bash
# Crear directorio de compilación
mkdir build
cd build

# Configurar el proyecto con CMake
cmake ..

# Compilar
make

# Ejecutar
./ejemplo_opencv
```

### Opción 2: Compilación directa con g++

```bash
g++ main.cpp -o ejemplo_opencv `pkg-config --cflags --libs opencv4`
./ejemplo_opencv
```

Si usas una versión anterior de OpenCV, prueba:

```bash
g++ main.cpp -o ejemplo_opencv `pkg-config --cflags --libs opencv`
./ejemplo_opencv
```

## Uso

El programa presenta un menú interactivo con las siguientes opciones:

### 1. Abrir una imagen
- Te permite cargar y visualizar cualquier imagen
- Muestra información sobre dimensiones y canales
- Por defecto usa `imagen_ejemplo.jpg` si no especificas ninguna

### 2. Abrir la cámara
- Abre la cámara web predeterminada
- Muestra el video en tiempo real
- **Controles:**
  - `q`: Salir
  - `s`: Capturar y guardar una foto

### 3. Procesamiento de imagen
- Aplica diferentes filtros a una imagen:
  - Escala de grises
  - Detección de bordes (Canny)
  - Desenfoque Gaussiano

## Estructura del Proyecto

```
Ejemplocv/
├── main.cpp           # Código fuente principal
├── CMakeLists.txt     # Configuración de CMake
├── README.md          # Este archivo
└── imagen_ejemplo.jpg # Imagen de ejemplo (opcional)
```

## Notas

- Las fotos capturadas desde la cámara se guardan con el nombre `captura_X.jpg` en el directorio actual
- Asegúrate de tener permisos para acceder a la cámara
- Si tienes problemas con la cámara, verifica que no esté siendo usada por otra aplicación

## Ejemplos de Uso

### Probar con tus propias imágenes
Coloca cualquier imagen en el directorio y especifica su ruta cuando el programa lo solicite.

### Probar con diferentes cámaras
Si tienes múltiples cámaras, puedes modificar el ID del dispositivo en el código (función `abrirCamara()`).

## Solución de Problemas

### ❌ Error: "No se pudo abrir la cámara"

Este es el problema más común. Ejecuta primero el diagnóstico:

```bash
./diagnosticar.sh
```

#### Diagnóstico rápido:
```bash
# Verificar si existe el dispositivo
ls -l /dev/video*

# Ver qué dispositivos están disponibles
./diagnostico_camara
```

#### Solución 1: Si tienes cámara física pero no funciona

```bash
# Verificar permisos (debes estar en el grupo 'video')
groups

# Si no estás en el grupo, agrégalo:
sudo usermod -a -G video $USER
# Luego cierra sesión y vuelve a entrar

# Cargar el driver de cámara USB
sudo modprobe uvcvideo

# Instalar herramientas de diagnóstico
sudo apt install v4l-utils

# Listar cámaras detectadas
v4l2-ctl --list-devices
```

#### Solución 2: Crear una cámara virtual para pruebas

Si no tienes cámara física o estás en una máquina virtual:

```bash
# Instalar y configurar cámara virtual
./instalar_camara_virtual.sh

# Esto creará /dev/video10
```

Luego alimenta la cámara virtual con contenido:

```bash
# Opción A: Patrón de prueba
ffmpeg -re -f lavfi -i testsrc=size=640x480:rate=30 -f v4l2 /dev/video10

# Opción B: Desde una imagen
ffmpeg -loop 1 -re -i imagen_ejemplo.jpg -f v4l2 -pix_fmt yuv420p /dev/video10

# Opción C: Desde un video
./crear_video_prueba.sh  # Primero crea el video
ffmpeg -re -i video_prueba.mp4 -f v4l2 /dev/video10
```

**Nota:** Deja ffmpeg corriendo en una terminal y ejecuta el programa OpenCV en otra.

#### Solución 3: Si estás en una máquina virtual

**VirtualBox:**
1. Ve a Configuración → USB
2. Habilita el controlador USB 2.0 o 3.0
3. Agrega un filtro USB para tu cámara
4. Reinicia la VM

**VMware:**
1. VM → Settings → USB Controller
2. Habilita USB Controller
3. Conecta el dispositivo de cámara
4. Reinicia la VM

#### Solución 4: Usar solo imágenes (sin cámara)

El programa principal ya soporta trabajar solo con imágenes:
- Usa la **Opción 1** (Abrir imagen) del menú
- Usa la **Opción 3** (Procesamiento) para ver filtros

### Error al compilar
- Asegúrate de que OpenCV esté instalado correctamente
- Verifica la versión: `pkg-config --modversion opencv4`

### La cámara se abre pero no muestra imagen
```bash
# Verificar que la cámara no esté siendo usada por otro proceso
lsof /dev/video0

# Matar el proceso si es necesario
sudo fuser -k /dev/video0
```

## Scripts de Utilidad

- `./diagnosticar.sh` - Diagnostico completo del sistema
- `./diagnostico_camara` - Busca todas las cámaras disponibles
- `./instalar_camara_virtual.sh` - Instala cámara virtual v4l2loopback
- `./crear_video_prueba.sh` - Crea video de prueba
- `./ejecutar.sh` - Compila y ejecuta el programa principal

## Licencia

Este es un proyecto de ejemplo para fines educativos.
# taller_color
