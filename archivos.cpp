#include "archivos.h"
#include <fstream>
#include <stdexcept>

using namespace std;
#include "archivos.h"
#include <fstream>
#include <stdexcept>
#include <iostream>

using namespace std;

char* leerArchivoTexto(const char* nombreArchivo) {
    //cout << "Intentando abrir archivo: [" << nombreArchivo << "]" << endl;

    ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        throw runtime_error("No se pudo abrir el archivo de entrada.");
    }

    int capacidad = 100;
    int longitud = 0;
    char* buffer = new char[capacidad];

    char c;

    /*.get(c) para leer espacios y saltos de linea tambien
       devuelve true si hay datos y false si no */

    while (archivo.get(c)) {
        if (longitud == capacidad - 1) {
            int nuevaCapacidad = capacidad * 2;
            char* nuevoBuffer = new char[nuevaCapacidad];

            for (int i = 0; i < longitud; i++) {
                nuevoBuffer[i] = buffer[i];
            }

            delete[] buffer;
            buffer = nuevoBuffer;
            capacidad = nuevaCapacidad;
        }

        buffer[longitud] = c;
        longitud++;
    }

    buffer[longitud] = '\0';
    archivo.close();

    return buffer;
}

void escribirArchivoTexto(const char* nombreArchivo, const char* contenido) {
    ofstream archivo(nombreArchivo);
// nombre de archivo sera la direccion donde se guardara el archivo devuelto
    if (!archivo.is_open()) {
        throw runtime_error("No se pudo abrir el archivo de salida.");
    }

    archivo << contenido;
    archivo.close();
}

int longitudCadena(const char* texto) {
    int i = 0;
    while (texto[i] != '\0') {
        i++;
    }
    return i;
}

bool compararCadenas(const char* a, const char* b) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}
