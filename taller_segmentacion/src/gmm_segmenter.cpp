#include "gmm_segmenter.h"

GMMSegmenter::GMMSegmenter(const GMMConfig& cfg) : cfg_(cfg) {
    pMOG2_ = cv::createBackgroundSubtractorMOG2(cfg.history, cfg.var_threshold, cfg.detect_shadows);
    kernel_open_ = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(cfg.morph_open_k, cfg.morph_open_k));
    kernel_close_ = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(cfg.morph_close_k, cfg.morph_close_k));
}

cv::Mat GMMSegmenter::apply(const cv::Mat& frame) {
    cv::Mat fg_mask, clean_mask;
    
    // 1. Aplicar MOG2
    pMOG2_->apply(frame, fg_mask);
    
    // 2. Eliminar sombras (valor 127) si estan habilitadas
    if (cfg_.detect_shadows) {
        cv::threshold(fg_mask, clean_mask, 200, 255, cv::THRESH_BINARY);
    } else {
        clean_mask = fg_mask;
    }
    
    // 3. Post-procesamiento morfologico
    cv::morphologyEx(clean_mask, clean_mask, cv::MORPH_OPEN, kernel_open_);
    cv::morphologyEx(clean_mask, clean_mask, cv::MORPH_CLOSE, kernel_close_);
    
    return clean_mask;
}

std::vector<cv::Rect> GMMSegmenter::getRegions(const cv::Mat& mask) const {
    std::vector<cv::Rect> regions;
    std::vector<std::vector<cv::Point>> contours;
    
    cv::Mat temp_mask = mask.clone();
    cv::findContours(temp_mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    
    for (const auto& contour : contours) {
        if (cv::contourArea(contour) > cfg_.min_area) {
            regions.push_back(cv::boundingRect(contour));
        }
    }
    
    return regions;
}

cv::Mat GMMSegmenter::getBackground() const {
    cv::Mat bg;
    pMOG2_->getBackgroundImage(bg);
    return bg;
}
