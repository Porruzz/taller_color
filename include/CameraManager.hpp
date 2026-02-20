#ifndef CAMERA_MANAGER_HPP
#define CAMERA_MANAGER_HPP

#include <opencv2/opencv.hpp>
#include <string>

class CameraManager {
public:
    static void abrirCamara(int dispositivoId = 0);
};

#endif // CAMERA_MANAGER_HPP
