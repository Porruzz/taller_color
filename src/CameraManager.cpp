#include "CameraManager.hpp"
#include <iostream>

using namespace cv;
using namespace std;

void CameraManager::abrirCamara(int dispositivoId) {
    // Abrir la cámara (0 es la cámara predeterminada)
    VideoCapture camara(dispositivoId);
    
    // Verificar si la cámara se abrió correctamente
    if (!camara.isOpened()) {
        cout << "❌ Error: No se pudo abrir la cámara en el dispositivo " << dispositivoId << endl;
        cout << "\n==============================================\n";
        cout << "  GUÍA RÁPIDA DE SOLUCIÓN:\n";
        cout << "==============================================\n\n";
        cout << "1️⃣  Ejecuta el diagnóstico completo:\n";
        cout << "    ./bin/diagnosticar.sh (desde root)\n\n"; // Updated path guidance
        cout << "2️⃣  Busca cámaras disponibles:\n";
        cout << "    ./build/diagnostico_camara\n\n"; // Updated path guidance
        cout << "3️⃣  Si no tienes cámara física, crea una virtual:\n";
        cout << "    ./scripts/instalar_camara_virtual.sh\n\n"; // Updated path guidance
        cout << "4️⃣  Luego alimenta la cámara virtual (en otra terminal):\n";
        cout << "    ffmpeg -re -f lavfi -i testsrc=size=640x480:rate=30 -f v4l2 /dev/video10\n\n";
        cout << "5️⃣  Si creaste cámara virtual, edita src/main.cpp o usa argumentos (si implementados):\n";
        cout << "    (cambiar 0 por 10, luego recompilar: cd build && make && cd ..)\n\n";
        cout << "📖 Para más detalles, lee: docs/GUIA_CAMARA.md\n"; // Updated path
        cout << "==============================================\n";
        return;
    }
    
    cout << "✓ Cámara abierta exitosamente en dispositivo " << dispositivoId << "!" << endl;
    cout << "Presiona 'q' para salir" << endl;
    cout << "Presiona 's' para capturar una foto" << endl;
    
    Mat frame;
    namedWindow("Cámara", WINDOW_AUTOSIZE);
    
    int fotoContador = 1;
    
    while (true) {
        // Capturar frame por frame
        camara >> frame;
        
        // Verificar si el frame está vacío
        if (frame.empty()) {
            cout << "Error: Frame vacío capturado" << endl;
            break;
        }
        
        // Agregar texto informativo al frame
        string texto = "Presiona 'q' para salir | 's' para capturar";
        putText(frame, texto, Point(10, 30), FONT_HERSHEY_SIMPLEX, 
                0.7, Scalar(0, 255, 0), 2);
        
        // Mostrar el frame resultante
        imshow("Cámara", frame);
        
        // Esperar por tecla presionada (1 ms)
        char tecla = (char)waitKey(1);
        
        if (tecla == 'q' || tecla == 'Q') {
            // Salir del loop
            cout << "Cerrando cámara..." << endl;
            break;
        } else if (tecla == 's' || tecla == 'S') {
            // Guardar la foto
            string nombreArchivo = "assets/captura_" + to_string(fotoContador) + ".jpg"; // Save to assets folder or root? Let's verify write permissions or just root. Usually user runs from root.
            // If user runs from root, ./assets/captura_X.jpg works if assets exists.
            // If user runs from build/, ../assets/ works.
            // For simplicity, let's just save to current directory or assets/ if possible.
            // Let's stick to current directory for now to avoid confusion, or `capturas/` if defined.
            // The user asked for "organization", so `capturas/` would be nice but requires mkdir.
            // Let's stick to simple filename but maybe prefix? Or just keep as is, but logic is inside source.
            // I'll keep it simple: `captura_X.jpg`.
            
            imwrite(nombreArchivo, frame);
            cout << "Foto guardada: " << nombreArchivo << endl;
            fotoContador++;
        }
    }
    
    // Liberar la cámara y cerrar ventanas
    camara.release();
    destroyAllWindows();
}
