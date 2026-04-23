#include <bitset>
#include <iostream>
using namespace std;

#include "rle.h"
#include "lz78.h"
#include "rotacionbits.h"
#include "xor.h"
#include "encriptacion.h"
#include "integracion.h"

char* leerTextoDinamico(int& longitud) {
    int capacidad = 50;
    char* buffer = new char[capacidad];
    longitud = 0;

    char c;
    cin.get(c); // permite leer también espacios, comas, etc.

    while (c != '\n') {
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

        cin.get(c);
    }

    // agregar el caracter nulo al final
    buffer[longitud] = '\0';
    return buffer;
}

int main() {
    int opcion;

    // variables para guardar la compresion
    PairLZ78* datosComprimidosLZ78 = nullptr;
    int tamDatosLZ78 = 0;

    do {
        cout << "\n========== MENU PRACTICA ==========\n";
        cout << "1. RLE - Compresion\n";
        cout << "2. RLE - Descompresion\n";
        cout << "3. LZ78 - Compresion\n";
        cout << "4. LZ78 - Descompresion\n";
        cout << "5. Rotacion de bits\n";
        cout << "6. Encriptacion XOR\n";
        cout << "7. Encriptacion XOR + rotacion de bits\n";
        cout << "8. Integracion RLE\n";
        cout << "9. Integracion LZ78\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {

        case 1: {
            cout << "\n---------------RLE Compresion--------------------" << endl;

            char texto[] = "ABAABABA";
            cout << "Texto original: " << texto << endl;
            cout << "Texto comprimido: " << rleCompressPtr(texto) << endl;

            break;
        }

        case 2: {
            cout << "\n---------------RLE Descompresion--------------------" << endl;

            char* inputCompress = new char[100];
            cout << "Ingrese una cadena comprimida: ";
            cin >> inputCompress;

            cout << "El resultado es: " << rleDecompressPtr(inputCompress) << endl;

            delete[] inputCompress;
            break;
        }

        case 3: {
            cout << "\n---------------LZ78 Compresion------------" << endl;

            char texto[] = "AAAAB555BBCC";
            cout << "Texto original: " << texto << endl;

            if (datosComprimidosLZ78 != nullptr) {
                freeCompressedLZ78(datosComprimidosLZ78);
                datosComprimidosLZ78 = nullptr;
                tamDatosLZ78 = 0;
            }

            datosComprimidosLZ78 = compressLZ78(texto, tamDatosLZ78);

            if (datosComprimidosLZ78 == nullptr) {
                cout << "Error en la compresion." << endl;
                break;
            }

            cout << "Pares comprimidos:" << endl;
            for (int i = 0; i < tamDatosLZ78; i++) {
                cout << "(" << datosComprimidosLZ78[i].index << ", "
                     << datosComprimidosLZ78[i].c << ")" << endl;
            }

            break;
        }

        case 4: {
            cout << "\n---------------LZ78 Descompresion------------" << endl;

            if (datosComprimidosLZ78 == nullptr || tamDatosLZ78 == 0) {
                cout << "Primero debe ejecutar la compresion LZ78." << endl;
                break;
            }

            char* textoReconstruido = decompressLZ78(datosComprimidosLZ78, tamDatosLZ78);

            if (textoReconstruido == nullptr) {
                cout << "Error en la descompresion." << endl;
                break;
            }

            cout << "Texto reconstruido: " << textoReconstruido << endl;

            delete[] textoReconstruido;
            break;
        }

        case 5: {
            cout << "\n---------------Rotacion Bits---------"<< endl;

            unsigned char str2, result;
            unsigned char c = 'A'; // 65

            str2 = 0b01000001;
            result = rotateLeft(c, 2);

            cout << "Valor rotado como caracter: " << result << endl;
            cout << "Recuperado: " << rotateRight(result, 2) << endl;

            cout << "Original: " << bitset<8>(str2) << endl;
            cout << "Rotado:   " << bitset<8>(result) << endl;

            break;
        }

        case 6: {
            cout << "---------------XOR------------" << endl;

            char text[] = "HOLA";
            char key = 'K';

            cout << "Original: " << text << endl;

            xorCipherPtr(text, key);
            cout << "Encriptado: " << text << endl;

            cout << "Encriptado (numeros): ";
            for (int i = 0; text[i] != '\0'; i++) {
                cout << (int)text[i] << " ";
            }
            cout << endl;

            xorCipherPtr(text, key);
            cout << "Desencriptado: " << text << endl;

            break;
        }

        case 7: {
            cout << "\n---------------Encriptacion y Desencriptacion------------" << endl;

            int n;
            unsigned char clave;

            cin.ignore(1000, '\n');

            cout << "Ingrese el texto a encriptar: ";
            int tamTexto = 0;
            char* texto = leerTextoDinamico(tamTexto);

            cout << "Ingrese el numero n de encriptacion (1 a 7): ";
            cin >> n;

            clave = 'k';

            if (n <= 0 || n >= 8) {
                cout << "Error: n debe cumplir 0 < n < 8." << endl;
                delete[] texto;
                break;
            }

            unsigned char* datos = new unsigned char[tamTexto];
            unsigned char* copiaOriginal = new unsigned char[tamTexto];

            for (int i = 0; i < tamTexto; i++) {
                datos[i] = (unsigned char)texto[i];
                copiaOriginal[i] = datos[i];
            }

            cout << "\nDatos originales: ";
            for (int i = 0; i < tamTexto; i++) {
                cout << (char)datos[i];
            }
            cout << endl;

            encriptarDatos(datos, tamTexto, n, clave);

            cout << "Datos encriptados (ASCII): ";
            for (int i = 0; i < tamTexto; i++) {
                cout << (char)datos[i];
            }
            cout << endl;

            desencriptarDatos(datos, tamTexto, n, clave);

            cout << "Datos recuperados: ";
            for (int i = 0; i < tamTexto; i++) {
                cout << (char)datos[i];
            }
            cout << endl;

            bool iguales = true;
            for (int i = 0; i < tamTexto; i++) {
                if (datos[i] != copiaOriginal[i]) {
                    iguales = false;
                    break;
                }
            }

            if (iguales) {
                cout << "Verificacion exitosa: los datos recuperados coinciden con los originales." << endl;
            } else {
                cout << "Error: los datos recuperados NO coinciden con los originales." << endl;
            }

            delete[] texto;
            delete[] datos;
            delete[] copiaOriginal;

            break;
        }
        case 8: {
            try {
                ejecutarIntegracionRLE();
            }
            catch (const exception& e) {
                cout << "Error: " << e.what() << endl;
            }
            break;
        }

        case 9: {
            try {
                ejecutarIntegracionLZ78();
            }
            catch (const exception& e) {
                cout << "Error: " << e.what() << endl;
            }
            break;
        }

        case 0:
            cout << "\nSaliendo del programa..." << endl;
            break;

        default:
            cout << "Opcion invalida." << endl;
            break;
        }

    } while (opcion != 0);

    if (datosComprimidosLZ78 != nullptr) {
        freeCompressedLZ78(datosComprimidosLZ78);
    }

    return 0;
}
