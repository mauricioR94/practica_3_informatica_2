#include <iostream>

using namespace std;

unsigned char rotateLeft(unsigned char value, int shift) {
    return (value << shift) | (value >> (8 - shift));
}

unsigned char rotateRight(unsigned char value, int shift) {
    return (value >> shift) | (value << (8 - shift));
}

void rotateBufferLeft(unsigned char* datos, int tamDatos, int n) {
    if (n <= 0 || n >= 8) {
        return;
    }

    for (int i = 0; i < tamDatos; i++) {
        datos[i] = rotateLeft(datos[i], n);
    }
}

void rotateBufferRight(unsigned char* datos, int tamDatos, int n) {
    if (n <= 0 || n >= 8) {
        return;
    }

    for (int i = 0; i < tamDatos; i++) {
        datos[i] = rotateRight(datos[i], n);
    }
}
