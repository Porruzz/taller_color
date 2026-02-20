#ifndef COLOR_CONVERTER_HPP
#define COLOR_CONVERTER_HPP

#include <opencv2/opencv.hpp>
#include <string>

class ColorConverter {
public:
    // Menu wrapper
    static void mostrarMenuConversion(const std::string& rutaImagen);

    // Manual conversion functions
    static cv::Mat bgrToGrayManual(const cv::Mat& input);
    static cv::Mat bgrToYuvManual(const cv::Mat& input);
    static cv::Mat bgrToHsvManual(const cv::Mat& input);
    
private:
    // Helper to clamp values between 0 and 255
    static unsigned char clamp(double value);
};

#endif // COLOR_CONVERTER_HPP
