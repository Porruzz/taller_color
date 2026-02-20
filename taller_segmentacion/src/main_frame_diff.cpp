#include <iostream>
#include <opencv2/opencv.hpp>
#include "frame_diff.h"

int main(int argc, char** argv) {
    // Abrir video o camara
    cv::VideoCapture cap;
    if (argc > 1) {
        cap.open(argv[1]);
    } else {
        cap.open(0);
    }

    if (!cap.isOpened()) {
        std::cerr << "Error: No se pudo abrir el video o la camara" << std::endl;
        return -1;
    }

    cv::Mat frame;
    cap >> frame;
    if (frame.empty()) return -1;

    // Inicializar segmentador
    // Umbral=25, AreaMin=500, LearningRate=0.01
    FrameDifferencer fb(25, 500, 0.01);
    fb.setBackground(frame);

    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        // Procesar
        cv::Mat mask = fb.process(frame);
        std::vector<cv::Rect> regions = fb.getRegions(mask);
        
        // Actualizar fondo adaptativo
        fb.updateBackground(frame);

        // Dibujar resultados
        cv::Mat result = frame.clone();
        for (const auto& rect : regions) {
            cv::rectangle(result, rect, cv::Scalar(0, 255, 0), 2);
            cv::putText(result, "Objeto", rect.tl(), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 255, 0), 1);
        }

        cv::imshow("Original con Detecciones", result);
        cv::imshow("Mascara Binaria", mask);

        char key = (char)cv::waitKey(30);
        if (key == 27 || key == 'q' || key == 'Q') break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
