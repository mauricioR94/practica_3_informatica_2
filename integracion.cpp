#include "integracion.h"
#include "archivos.h"
#include "lz78.h"
#include "rle.h"
#include "encriptacion.h"

#include <iostream>
#include <stdexcept>
using namespace std;

//------------------------- FUNCIONES AUXILIARES LZ78 -------------------------

unsigned char* serializarLZ78(PairLZ78* pares, int cantidadPares, int& tamBuffer) {
    tamBuffer = cantidadPares * 5;
    unsigned char* buffer = new unsigned char[tamBuffer];

    int pos = 0;

    for (int i = 0; i < cantidadPares; i++) {
        int index = pares[i].index;

        buffer[pos++] = (index >> 24) & 0xFF;
        buffer[pos++] = (index >> 16) & 0xFF;
        buffer[pos++] = (index >> 8) & 0xFF;
        buffer[pos++] = index & 0xFF;
        buffer[pos++] = (unsigned char)pares[i].c;
    }

    return buffer;
}

PairLZ78* deserializarLZ78(unsigned char* buffer, int tamBuffer, int& cantidadPares) {
    if (tamBuffer % 5 != 0) {
        throw runtime_error("Buffer LZ78 invalido.");
    }

    cantidadPares = tamBuffer / 5;
    PairLZ78* pares = new PairLZ78[cantidadPares];

    int pos = 0;

    for (int i = 0; i < cantidadPares; i++) {
        int index = 0;

        index |= ((int)buffer[pos++] << 24);//Desplaza 24 bits a la derecha para dejar el byte más significativo al final.
        index |= ((int)buffer[pos++] << 16);
        index |= ((int)buffer[pos++] << 8);
        index |= (int)buffer[pos++];

        pares[i].index = index;
        pares[i].c = (char)buffer[pos++];
    }

    return pares;
}

//------------------------- INTEGRACION RLE -------------------------

void ejecutarIntegracionRLE() {
    char nombreEntrada[100];
    char nombreSalida[100];
    int n;
    unsigned char clave = 'k';

    cout << "\n----------- Integracion RLE -----------" << endl;

    cout << "Ingrese la ruta o nombre del archivo de entrada: ";
    cin.ignore(1000, '\n');
    cin.getline(nombreEntrada, 100);

    cout << "Ingrese la ruta o nombre del archivo de salida: ";
    cin.getline(nombreSalida, 100);

    cout << "Ingrese el numero n de encriptacion (1 a 7): ";
    cin >> n;

    if (n <= 0 || n >= 8) {
        throw invalid_argument("n debe cumplir 0 < n < 8.");
    }

    char* textoOriginal = leerArchivoTexto(nombreEntrada);

    string textoComprimido = rleCompressPtr(textoOriginal);

    int tamComprimido = textoComprimido.length();

    unsigned char* datos = new unsigned char[tamComprimido];

    for (int i = 0; i < tamComprimido; i++) {
        datos[i] = (unsigned char)textoComprimido[i];
    }

    encriptarDatos(datos, tamComprimido, n, clave);
    desencriptarDatos(datos, tamComprimido, n, clave);

    char* textoComprimidoRecuperado = new char[tamComprimido + 1];

    for (int i = 0; i < tamComprimido; i++) {
        textoComprimidoRecuperado[i] = (char)datos[i];
    }

    textoComprimidoRecuperado[tamComprimido] = '\0';

    string textoFinal = rleDecompressPtr(textoComprimidoRecuperado);

    escribirArchivoTexto(nombreSalida, textoFinal.c_str());

    if (compararCadenas(textoOriginal, textoFinal.c_str())) {
        cout << "\nVerificacion exitosa RLE" << endl;
    } else {
        cout << "\nError en RLE" << endl;
    }

    delete[] textoOriginal;
    delete[] datos;
    delete[] textoComprimidoRecuperado;
}

//------------------------- INTEGRACION LZ78 -------------------------

void ejecutarIntegracionLZ78() {
    char nombreEntrada[100];
    char nombreSalida[100];
    int n;
    unsigned char clave = 'k';

    cout << "\n----------- Integracion LZ78 -----------" << endl;

    cin.ignore(1000, '\n');

    cout << "Ingrese la ruta del archivo de entrada: ";
    cin.getline(nombreEntrada, 100);

    cout << "Ingrese la ruta del archivo de salida: ";
    cin.getline(nombreSalida, 100);

    cout << "Ingrese n (1-7): ";
    cin >> n;

    if (n <= 0 || n >= 8) {
        throw invalid_argument("n invalido");
    }

    char* textoOriginal = leerArchivoTexto(nombreEntrada);

    int cantidadPares = 0;
    PairLZ78* pares = compressLZ78(textoOriginal, cantidadPares);

    int tamBuffer = 0;
    unsigned char* buffer = serializarLZ78(pares, cantidadPares, tamBuffer);

    encriptarDatos(buffer, tamBuffer, n, clave);
    cout << "Datos encriptados (ASCII): ";
    for (int i = 0; i < tamBuffer; i++) {
        cout << (char)buffer[i];
    }
    cout << endl;
    desencriptarDatos(buffer, tamBuffer, n, clave);

    int cantidadRecuperada = 0;
    PairLZ78* paresRecuperados = deserializarLZ78(buffer, tamBuffer, cantidadRecuperada);

    char* textoFinal = decompressLZ78(paresRecuperados, cantidadRecuperada);

    escribirArchivoTexto(nombreSalida, textoFinal);
    cout<<"texto original"<<textoOriginal<<endl;
    cout<<"texto desencriptado"<<textoFinal<<endl;

    if (compararCadenas(textoOriginal, textoFinal)) {
        cout << "\nVerificacion exitosa LZ78" << endl;
    } else {
        cout << "\nError en LZ78" << endl;
    }

    delete[] textoOriginal;
    freeCompressedLZ78(pares);
    delete[] buffer;
    delete[] paresRecuperados;
    delete[] textoFinal;
}
