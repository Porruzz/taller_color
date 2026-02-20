#include <iostream>
#include <opencv2/opencv.hpp>
#include "gmm_segmenter.h"

int main(int argc, char** argv) {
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

    GMMConfig cfg;
    cfg.history = 500;
    cfg.var_threshold = 16.0;
    cfg.min_area = 1500;
    
    GMMSegmenter segmenter(cfg);

    cv::Mat frame;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cv::Mat mask = segmenter.apply(frame);
        std::vector<cv::Rect> regions = segmenter.getRegions(mask);
        cv::Mat background = segmenter.getBackground();

        // Dibujar resultados
        cv::Mat result = frame.clone();
        for (const auto& rect : regions) {
            cv::rectangle(result, rect, cv::Scalar(0, 0, 255), 2);
            cv::putText(result, "GMM", rect.tl(), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 0, 255), 1);
        }

        cv::imshow("Original con GMM", result);
        cv::imshow("Mascara GMM (Limpia)", mask);
        if (!background.empty()) {
            cv::imshow("Fondo Estimado GMM", background);
        }

        char key = (char)cv::waitKey(30);
        if (key == 27 || key == 'q' || key == 'Q') break;
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
