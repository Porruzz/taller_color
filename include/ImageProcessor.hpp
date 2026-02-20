#ifndef IMAGE_PROCESSOR_HPP
#define IMAGE_PROCESSOR_HPP

#include <opencv2/opencv.hpp>
#include <string>

class ImageProcessor {
public:
    static void abrirImagen(const std::string& rutaImagen);
    static void procesarImagen(const std::string& rutaImagen);
};

#endif // IMAGE_PROCESSOR_HPP
