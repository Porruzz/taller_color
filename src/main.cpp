#include <iostream>
#include <string>
#include "ImageProcessor.hpp"
#include "CameraManager.hpp"
#include "Menu.hpp"
#include "ColorConverter.hpp"

using namespace std;

int main(int argc, char** argv) {
    int opcion;
    string rutaImagen;
    
    while (true) {
        Menu::mostrarMenu();
        if (!(cin >> opcion)) { 
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1; 
        }
        
        switch (opcion) {
            case 1:
                cout << "\nIngresa la ruta de la imagen (o presiona Enter para usar 'assets/imagen_ejemplo.jpg'): ";
                cin.ignore();
                getline(cin, rutaImagen);
                
                if (rutaImagen.empty()) {
                    rutaImagen = "assets/imagen_ejemplo.jpg"; // Updated default path
                }
                
                ImageProcessor::abrirImagen(rutaImagen);
                break;
                
            case 2:
                CameraManager::abrirCamara();
                break;
                
            case 3:
                cout << "\nIngresa la ruta de la imagen a procesar (o presiona Enter para usar 'assets/imagen_ejemplo.jpg'): ";
                cin.ignore();
                getline(cin, rutaImagen);
                
                if (rutaImagen.empty()) {
                    rutaImagen = "assets/imagen_ejemplo.jpg";
                }
                
                ImageProcessor::procesarImagen(rutaImagen);
                break;
                
            case 4:
                cout << "\nIngresa la ruta de la imagen PNG/JPG (o Enter para usar 'assets/images.jpeg'): ";
                cin.ignore();
                getline(cin, rutaImagen);
                
                if (rutaImagen.empty()) {
                    rutaImagen = "assets/images.jpeg";
                }
                
                ColorConverter::mostrarMenuConversion(rutaImagen);
                break;
                
            case 0:
                cout << "\n¡Hasta luego!" << endl;
                return 0;
                
            default:
                cout << "\nOpción inválida. Por favor intenta de nuevo." << endl;
        }
    }
    
    return 0;
}
