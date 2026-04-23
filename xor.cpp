#include "xor.h"

void xorCipherPtr(char* text, char key) {
    for (int i = 0; text[i] != '\0'; i++) {
        text[i] = text[i] ^ key;
    }
}

void xorBuffer(unsigned char* datos, int tamDatos, unsigned char clave){
    for(int i =0; i< tamDatos;i++){
        datos[i]= datos[i]^clave;
    }
}

