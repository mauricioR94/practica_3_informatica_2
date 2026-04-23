#ifndef ARCHIVOS_H
#define ARCHIVOS_H

char* leerArchivoTexto(const char* nombreArchivo);
void escribirArchivoTexto(const char* nombreArchivo, const char* contenido);
int longitudCadena(const char* texto);
bool compararCadenas(const char* a, const char* b);

#endif
