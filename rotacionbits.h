#ifndef ROTACIONBITS_H
#define ROTACIONBITS_H

unsigned char rotateLeft(unsigned char value, int shift);
unsigned char rotateRight(unsigned char value, int shift);

void rotateBufferLeft(unsigned char* datos, int tamDatos, int n);
void rotateBufferRight(unsigned char* datos, int tamDatos, int n);
#endif // ROTACIONBITS_H
