#ifndef ENCRIPTACION_H
#define ENCRIPTACION_H

void encriptarDatos(unsigned char* datos, int tamDatos, int n, unsigned char clave);
void desencriptarDatos(unsigned char* datos, int tamDatos, int n, unsigned char clave);

#endif // ENCRIPTACION_H
