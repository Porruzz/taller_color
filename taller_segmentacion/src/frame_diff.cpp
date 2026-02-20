#include "frame_diff.h"

FrameDifferencer::FrameDifferencer(int threshold_val, int min_contour_area, double learning_rate)
    : threshold_val_(threshold_val), min_area_(min_contour_area), learning_rate_(learning_rate) {
    kernel_ = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
}

void FrameDifferencer::setBackground(const cv::Mat& frame) {
    if (frame.channels() == 3) {
        cv::cvtColor(frame, background_, cv::COLOR_BGR2GRAY);
    } else {
        background_ = frame.clone();
    }
}

cv::Mat FrameDifferencer::process(const cv::Mat& frame) {
    cv::Mat gray, diff, mask;
    
    // 1. Convertir a gris
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    
    if (background_.empty()) {
        background_ = gray.clone();
        return cv::Mat::zeros(gray.size(), CV_8UC1);
    }
    
    // 2. Diferencia absoluta
    cv::absdiff(background_, gray, diff);
    
    // 3. Umbralizacion
    cv::threshold(diff, mask, threshold_val_, 255, cv::THRESH_BINARY);
    
    // 4. Operaciones morfologicas para limpiar ruido
    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel_);
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel_);
    
    return mask;
}

std::vector<cv::Rect> FrameDifferencer::getRegions(const cv::Mat& mask) {
    std::vector<cv::Rect> regions;
    std::vector<std::vector<cv::Point>> contours;
    
    cv::Mat temp_mask = mask.clone();
    cv::findContours(temp_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    
    for (const auto& contour : contours) {
        if (cv::contourArea(contour) > min_area_) {
            regions.push_back(cv::boundingRect(contour));
        }
    }
    
    return regions;
}

void FrameDifferencer::updateBackground(const cv::Mat& frame) {
    if (learning_rate_ <= 0) return;
    
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    
    // B = (1-alpha)*B + alpha*I
    cv::addWeighted(background_, 1.0 - learning_rate_, gray, learning_rate_, 0.0, background_);
}
