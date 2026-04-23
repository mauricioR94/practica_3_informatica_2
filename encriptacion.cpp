#include "encriptacion.h"
#include "rotacionbits.h"
#include "xor.h"

void encriptarDatos(unsigned char* datos, int tamDatos, int n, unsigned char clave) {
    rotateBufferLeft(datos, tamDatos, n);
    xorBuffer(datos, tamDatos, clave);
}

void desencriptarDatos(unsigned char* datos, int tamDatos, int n, unsigned char clave) {
    xorBuffer(datos, tamDatos, clave);
    rotateBufferRight(datos, tamDatos, n);
}
