#include "ImageProcessor.hpp"
#include <iostream>

using namespace cv;
using namespace std;

void ImageProcessor::abrirImagen(const string& rutaImagen) {
    // Leer la imagen
    Mat imagen = imread(rutaImagen);
    
    // Verificar si la imagen se cargó correctamente
    if (imagen.empty()) {
        cout << "Error: No se pudo cargar la imagen desde " << rutaImagen << endl;
        return;
    }
    
    // Mostrar información de la imagen
    cout << "Imagen cargada exitosamente!" << endl;
    cout << "Dimensiones: " << imagen.cols << "x" << imagen.rows << endl;
    cout << "Canales: " << imagen.channels() << endl;
    
    // Crear ventana y mostrar la imagen
    namedWindow("Imagen", WINDOW_AUTOSIZE);
    imshow("Imagen", imagen);
    
    cout << "\nPresiona cualquier tecla en la ventana de la imagen para cerrar..." << endl;
    waitKey(0);
    destroyAllWindows();
}

void ImageProcessor::procesarImagen(const string& rutaImagen) {
    Mat imagen = imread(rutaImagen);
    
    if (imagen.empty()) {
        cout << "Error: No se pudo cargar la imagen desde " << rutaImagen << endl;
        return;
    }
    
    // Crear diferentes versiones procesadas de la imagen
    Mat imagenGris, imagenBordes, imagenDesenfoque;
    
    // Convertir a escala de grises
    cvtColor(imagen, imagenGris, COLOR_BGR2GRAY);
    
    // Aplicar detección de bordes (Canny)
    Canny(imagenGris, imagenBordes, 50, 150);
    
    // Aplicar desenfoque gaussiano
    GaussianBlur(imagen, imagenDesenfoque, Size(15, 15), 0);
    
    // Mostrar todas las imágenes
    namedWindow("Original", WINDOW_AUTOSIZE);
    namedWindow("Escala de Grises", WINDOW_AUTOSIZE);
    namedWindow("Detección de Bordes", WINDOW_AUTOSIZE);
    namedWindow("Desenfoque Gaussiano", WINDOW_AUTOSIZE);
    
    imshow("Original", imagen);
    imshow("Escala de Grises", imagenGris);
    imshow("Detección de Bordes", imagenBordes);
    imshow("Desenfoque Gaussiano", imagenDesenfoque);
    
    cout << "\nPresiona cualquier tecla para cerrar todas las ventanas..." << endl;
    waitKey(0);
    destroyAllWindows();
}
