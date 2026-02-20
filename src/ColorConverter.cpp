#include "ColorConverter.hpp"
#include <iostream>
#include <algorithm>
#include <cmath>

using namespace cv;
using namespace std;

unsigned char ColorConverter::clamp(double value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return (unsigned char)value;
}

Mat ColorConverter::bgrToGrayManual(const Mat& input) {
    // Crear imagen de salida de un solo canal (escala de grises)
    Mat output = Mat::zeros(input.rows, input.cols, CV_8UC1);

    for (int y = 0; y < input.rows; y++) {
        for (int x = 0; x < input.cols; x++) {
            // Obtener pixel BGR
            Vec3b pixel = input.at<Vec3b>(y, x);
            unsigned char B = pixel[0];
            unsigned char G = pixel[1];
            unsigned char R = pixel[2];

            // Fórmula de luminancia estándar: Y = 0.299*R + 0.587*G + 0.114*B
            double grayVal = 0.299 * R + 0.587 * G + 0.114 * B;
            
            output.at<unsigned char>(y, x) = clamp(grayVal);
        }
    }
    return output;
}

Mat ColorConverter::bgrToYuvManual(const Mat& input) {
    // Crear imagen de salida de 3 canales
    Mat output = Mat::zeros(input.rows, input.cols, CV_8UC3);

    for (int y = 0; y < input.rows; y++) {
        for (int x = 0; x < input.cols; x++) {
            Vec3b pixel = input.at<Vec3b>(y, x);
            double B = pixel[0];
            double G = pixel[1];
            double R = pixel[2];

            // Conversión básica RGB a YUV
            // Y = 0.299R + 0.587G + 0.114B
            // U = 0.492(B - Y)
            // V = 0.877(R - Y)
            // Nota: Para visualización en 8 bits, U y V suelen desplazarse +128
            
            double Y = 0.299 * R + 0.587 * G + 0.114 * B;
            double U = 0.492 * (B - Y) + 128.0;
            double V = 0.877 * (R - Y) + 128.0;

            // OpenCV usa orden Y, U, V ? Depende, normalmente YCrCb o YUV
            // Aquí guardaremos en orden canal 0=Y, 1=U, 2=V para simular estructura
            output.at<Vec3b>(y, x)[0] = clamp(Y);
            output.at<Vec3b>(y, x)[1] = clamp(U);
            output.at<Vec3b>(y, x)[2] = clamp(V);
        }
    }
    return output;
}

Mat ColorConverter::bgrToHsvManual(const Mat& input) {
    Mat output = Mat::zeros(input.rows, input.cols, CV_8UC3);

    for (int y = 0; y < input.rows; y++) {
        for (int x = 0; x < input.cols; x++) {
            Vec3b pixel = input.at<Vec3b>(y, x);
            double B = pixel[0] / 255.0;
            double G = pixel[1] / 255.0;
            double R = pixel[2] / 255.0;

            double maxVal = max({R, G, B});
            double minVal = min({R, G, B});
            double delta = maxVal - minVal;

            double H = 0;
            double S = 0;
            double V = maxVal;

            // Calcular Saturation
            if (maxVal != 0) {
                S = delta / maxVal;
            } else {
                S = 0;
            }

            // Calcular Hue
            if (delta == 0) {
                H = 0;
            } else if (maxVal == R) {
                H = 60.0 * (fmod(((G - B) / delta), 6.0));
            } else if (maxVal == G) {
                H = 60.0 * (((B - R) / delta) + 2.0);
            } else if (maxVal == B) {
                H = 60.0 * (((R - G) / delta) + 4.0);
            }

            if (H < 0) H += 360.0;

            // Mapear a rango de 8 bits de OpenCV:
            // H: 0-179 (H/2)
            // S: 0-255 (S*255)
            // V: 0-255 (V*255)
            
            output.at<Vec3b>(y, x)[0] = clamp(H / 2.0);
            output.at<Vec3b>(y, x)[1] = clamp(S * 255.0);
            output.at<Vec3b>(y, x)[2] = clamp(V * 255.0);
        }
    }
    return output;
}

void ColorConverter::mostrarMenuConversion(const string& rutaImagen) {
    Mat input = imread(rutaImagen);
    if (input.empty()) {
        cout << "Error: No se pudo cargar la imagen " << rutaImagen << endl;
        return;
    }

    cout << "Transformando imagen manualmente pixel por pixel..." << endl;
    
    // 1. Escala de Grises
    cout << "- Generando Escala de Grises..." << endl;
    Mat gray = bgrToGrayManual(input);
    
    // 2. YUV
    cout << "- Generando YUV..." << endl;
    Mat yuv = bgrToYuvManual(input);
    
    // 3. HSV
    cout << "- Generando HSV..." << endl;
    Mat hsv = bgrToHsvManual(input);

    // Mostrar resultados
    namedWindow("Original", WINDOW_NORMAL);
    namedWindow("Manual Grayscale", WINDOW_NORMAL);
    namedWindow("Manual YUV (Simulado)", WINDOW_NORMAL);
    namedWindow("Manual HSV", WINDOW_NORMAL);

    imshow("Original", input);
    imshow("Manual Grayscale", gray);
    imshow("Manual YUV (Simulado)", yuv);
    imshow("Manual HSV", hsv);

    cout << "\n¡Conversión completada sin funciones nativas!" << endl;
    cout << "Presiona cualquier tecla para continuar..." << endl;
    waitKey(0);
    destroyAllWindows();
}
