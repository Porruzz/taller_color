#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

int main() {
    cout << "========================================" << endl;
    cout << "  DIAGNÓSTICO DE CÁMARA - OpenCV" << endl;
    cout << "========================================\n" << endl;
    
    cout << "OpenCV Version: " << CV_VERSION << endl;
    cout << "========================================\n" << endl;
    
    // Intentar abrir dispositivos de cámara (del 0 al 10)
    cout << "Buscando dispositivos de cámara disponibles..." << endl;
    cout << "========================================" << endl;
    
    vector<int> camarasDisponibles;
    
    for (int i = 0; i < 10; i++) {
        VideoCapture cap(i);
        
        if (cap.isOpened()) {
            cout << "✓ Cámara encontrada en índice " << i << endl;
            
            // Obtener información de la cámara
            double width = cap.get(CAP_PROP_FRAME_WIDTH);
            double height = cap.get(CAP_PROP_FRAME_HEIGHT);
            double fps = cap.get(CAP_PROP_FPS);
            
            cout << "  - Resolución: " << width << "x" << height << endl;
            cout << "  - FPS: " << fps << endl;
            
            // Intentar capturar un frame de prueba
            Mat frame;
            cap >> frame;
            
            if (!frame.empty()) {
                cout << "  - Estado: Funcionando correctamente" << endl;
                camarasDisponibles.push_back(i);
            } else {
                cout << "  - Estado: Abierta pero no puede capturar frames" << endl;
            }
            
            cap.release();
            cout << endl;
        }
    }
    
    cout << "========================================" << endl;
    
    if (camarasDisponibles.empty()) {
        cout << "\n❌ NO SE ENCONTRARON CÁMARAS DISPONIBLES\n" << endl;
        cout << "Posibles soluciones:\n" << endl;
        cout << "1. Verifica que tienes una cámara conectada:" << endl;
        cout << "   ls -l /dev/video*" << endl;
        cout << endl;
        cout << "2. Verifica permisos (deberías estar en el grupo 'video'):" << endl;
        cout << "   groups" << endl;
        cout << "   sudo usermod -a -G video $USER" << endl;
        cout << endl;
        cout << "3. Instala herramientas v4l (Video4Linux):" << endl;
        cout << "   sudo apt install v4l-utils" << endl;
        cout << "   v4l2-ctl --list-devices" << endl;
        cout << endl;
        cout << "4. Carga el módulo de video loopback (para pruebas):" << endl;
        cout << "   sudo modprobe v4l2loopback" << endl;
        cout << endl;
        cout << "5. Si estás en una VM, necesitas:" << endl;
        cout << "   - VirtualBox: Habilitar cámara en configuración" << endl;
        cout << "   - VMware: Conectar dispositivo USB de cámara" << endl;
        cout << endl;
        cout << "6. Para pruebas sin cámara física:" << endl;
        cout << "   - Usa el modo de imagen del programa principal" << endl;
        cout << "   - Crea un video simulado (ver README)" << endl;
        
    } else {
        cout << "\n✓ Se encontraron " << camarasDisponibles.size() << " cámara(s) disponible(s)" << endl;
        cout << "Índices disponibles: ";
        for (int i : camarasDisponibles) {
            cout << i << " ";
        }
        cout << "\n" << endl;
        cout << "Puedes usar cualquiera de estos índices en el programa." << endl;
    }
    
    cout << "\n========================================" << endl;
    
    return 0;
}
