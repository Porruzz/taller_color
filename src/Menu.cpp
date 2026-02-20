#include "Menu.hpp"
#include <iostream>

using namespace std;

void Menu::mostrarMenu() {
    cout << "\n================================" << endl;
    cout << "  EJEMPLO DE OPENCV CON C++" << endl;
    cout << "================================" << endl;
    cout << "1. Abrir una imagen" << endl;
    cout << "2. Abrir la cámara" << endl;
    cout << "3. Procesamiento de imagen (ejemplo)" << endl;
    cout << "4. Conversión Manual de Color (YUV/HSV/Gris)" << endl;
    cout << "0. Salir" << endl;
    cout << "================================" << endl;
    cout << "Selecciona una opción: ";
}
