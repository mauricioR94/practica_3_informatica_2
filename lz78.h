#ifndef LZ78_H
#define LZ78_H

struct Entry {  // se usa para la compresion
    int prefix;
    char c;
};

struct PairLZ78 {  // se usa para la descompresion
    int index;
    char c;
};

PairLZ78* compressLZ78(const char* texto, int& tamSalida);
char* decompressLZ78(const PairLZ78* datos, int tamDatos);
void freeCompressedLZ78(PairLZ78* datos);

#endif // LZ78_H
