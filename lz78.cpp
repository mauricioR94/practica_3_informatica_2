#include "lz78.h"

namespace {

int longitudCadena(const char* texto) {
    if (texto == 0) {
        return -1;
    }

    int longitud = 0;
    while (texto[longitud] != '\0') {
        longitud++;
    }
    return longitud;
}

int buscarEntrada(const Entry* diccionario, int tamDiccionario, int prefijo, char caracter) {
    for (int i = 1; i < tamDiccionario; i++) {
        if (diccionario[i].prefix == prefijo && diccionario[i].c == caracter) {
            return i;
        }
    }
    return -1;
}
// poner diccionario viejo en un diccionario nuevo, reeciencreado con mas espacio
void crecerDiccionario(Entry*& diccionario, int& capacidadDiccionario) {
    int nuevaCapacidad = capacidadDiccionario * 2;
    Entry* nuevoDiccionario = new Entry[nuevaCapacidad];

    for (int i = 0; i < capacidadDiccionario; i++) {
        nuevoDiccionario[i] = diccionario[i];
    }

    delete[] diccionario;
    diccionario = nuevoDiccionario;
    capacidadDiccionario = nuevaCapacidad;
}

//copiar el diccionario viejo en el dicc nuevo recie creado con mas espaci0
void crecerSalida(PairLZ78*& salida, int& capacidadSalida) {
    int nuevaCapacidad = capacidadSalida * 2;
    PairLZ78* nuevaSalida = new PairLZ78[nuevaCapacidad];

    for (int i = 0; i < capacidadSalida; i++) {
        nuevaSalida[i] = salida[i];
    }

    delete[] salida;
    salida = nuevaSalida;
    capacidadSalida = nuevaCapacidad;
}
int longitudFrase(const Entry* diccionario, int indice) {
    int longitud = 0;

    while (indice != 0) {
        longitud++;
        indice = diccionario[indice].prefix;
    }

    return longitud;
}

void copiarFrase(const Entry* diccionario, int indice, char* destino, int longitud) {
    int posicion = longitud - 1;

    while (indice != 0) {
        destino[posicion] = diccionario[indice].c;
        indice = diccionario[indice].prefix;
        posicion--;
    }
}

void crecerTexto(char*& texto, int& capacidadTexto) {
    int nuevaCapacidad = capacidadTexto * 2;
    char* nuevoTexto = new char[nuevaCapacidad];

    for (int i = 0; i < capacidadTexto; i++) {
        nuevoTexto[i] = texto[i];
    }

    delete[] texto;
    texto = nuevoTexto;
    capacidadTexto = nuevaCapacidad;
}

}

PairLZ78* compressLZ78(const char* texto, int& tamSalida) {
    int longitud = longitudCadena(texto);

    if (longitud < 0) {
        tamSalida = 0;
        return 0;
    }

    int capacidadDiccionario = (longitud > 0) ? longitud + 1 : 2;
    Entry* diccionario = new Entry[capacidadDiccionario];
    int tamDiccionario = 1;

    int capacidadSalida = (longitud > 0) ? longitud : 1;
    PairLZ78* salida = new PairLZ78[capacidadSalida];
    tamSalida = 0;

    int prefijoActual = 0;

    for (int i = 0; texto[i] != '\0'; i++) {
        char caracterActual = texto[i];
//buscar el par en el diccionario
        int indiceEncontrado = buscarEntrada(diccionario, tamDiccionario, prefijoActual, caracterActual);

        if (indiceEncontrado != -1) {
            prefijoActual = indiceEncontrado;
        } else {
            if (tamDiccionario >= capacidadDiccionario) {
                crecerDiccionario(diccionario, capacidadDiccionario);
            }

            if (tamSalida >= capacidadSalida) {
                crecerSalida(salida, capacidadSalida);
            }

            salida[tamSalida].index = prefijoActual;
            salida[tamSalida].c = caracterActual;
            tamSalida++;

            diccionario[tamDiccionario].prefix = prefijoActual;
            diccionario[tamDiccionario].c = caracterActual;
            tamDiccionario++;

            prefijoActual = 0;
        }
    }
    // CORRECCION: si queda un prefijo pendiente, emitirlo
    if (prefijoActual != 0) {
        if (tamSalida >= capacidadSalida) {
            crecerSalida(salida, capacidadSalida);
        }

        salida[tamSalida].index = prefijoActual;
        salida[tamSalida].c = '\0';
        tamSalida++;
    }

    delete[] diccionario;
    return salida;

    delete[] diccionario;
    return salida;
}

char* decompressLZ78(const PairLZ78* datos, int tamDatos) {


    if (datos == 0 || tamDatos <= 0) {
        char* textoVacio = new char[1];
        textoVacio[0] = '\0';
        return textoVacio;
    }

    int capacidadDiccionario = tamDatos + 1;
    Entry* diccionario = new Entry[capacidadDiccionario];
    int tamDiccionario = 1;

    int capacidadTexto = 16;
    char* resultado = new char[capacidadTexto];
    int tamResultado = 0;

    for (int i = 0; i < tamDatos; i++) {
        int indice = datos[i].index;
        char caracter = datos[i].c;

        if (indice < 0 || indice >= tamDiccionario) {
            delete[] diccionario;
            delete[] resultado;
            return 0;
        }

        int longitud = longitudFrase(diccionario, indice);

        while (tamResultado + longitud + 2 > capacidadTexto) {
            crecerTexto(resultado, capacidadTexto);
        }

        if (longitud > 0) {
            char* frase = new char[longitud];
            copiarFrase(diccionario, indice, frase, longitud);

            for (int j = 0; j < longitud; j++) {
                resultado[tamResultado] = frase[j];
                tamResultado++;
            }

            delete[] frase;
        }

        resultado[tamResultado] = caracter;
        tamResultado++;

        diccionario[tamDiccionario].prefix = indice;
        diccionario[tamDiccionario].c = caracter;
        tamDiccionario++;
    }

    resultado[tamResultado] = '\0';

    delete[] diccionario;
    return resultado;
}

void freeCompressedLZ78(PairLZ78* datos) {
    delete[] datos;
}
