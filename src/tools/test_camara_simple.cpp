#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main(int argc, char** argv) {
    int deviceId = 0;
    
    if (argc > 1) {
        deviceId = atoi(argv[1]);
    }
    
    cout << "Intentando abrir cámara en dispositivo " << deviceId << "..." << endl;
    
    VideoCapture cap(deviceId);
    
    if (!cap.isOpened()) {
        cout << "ERROR: No se pudo abrir la cámara" << endl;
        cout << "Ejecuta './diagnostico_camara' para más información" << endl;
        return -1;
    }
    
    cout << "✓ Cámara abierta exitosamente!" << endl;
    cout << "Presiona 'q' para salir" << endl;
    
    Mat frame;
    namedWindow("Test Cámara", WINDOW_AUTOSIZE);
    
    while (true) {
        cap >> frame;
        
        if (frame.empty()) {
            cout << "ERROR: Frame vacío" << endl;
            break;
        }
        
        imshow("Test Cámara", frame);
        
        if (waitKey(1) == 'q') {
            break;
        }
    }
    
    cap.release();
    destroyAllWindows();
    
    return 0;
}
