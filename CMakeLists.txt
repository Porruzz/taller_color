cmake_minimum_required(VERSION 3.10)
project(EjemploOpenCV)

# Establecer el estándar de C++
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Buscar el paquete de OpenCV
find_package(OpenCV REQUIRED)

# Incluir directorios de cabecera
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(include)  # Add local include directory

# Archivos fuente
set(SOURCES
    src/main.cpp
    src/ImageProcessor.cpp
    src/CameraManager.cpp
    src/Menu.cpp
    src/ColorConverter.cpp
)

# Agregar el ejecutable principal
add_executable(ejemplo_opencv ${SOURCES})

# Enlazar las librerías de OpenCV al ejecutable principal
target_link_libraries(ejemplo_opencv ${OpenCV_LIBS})

# Agregar herramientas adicionales (Standalone)
add_executable(diagnostico_camara src/tools/diagnostico_camara.cpp)
target_link_libraries(diagnostico_camara ${OpenCV_LIBS})

add_executable(test_camara_simple src/tools/test_camara_simple.cpp)
target_link_libraries(test_camara_simple ${OpenCV_LIBS})

# Mostrar información de OpenCV encontrado
message(STATUS "OpenCV version: ${OpenCV_VERSION}")
message(STATUS "OpenCV libraries: ${OpenCV_LIBS}")
message(STATUS "OpenCV include dirs: ${OpenCV_INCLUDE_DIRS}")
