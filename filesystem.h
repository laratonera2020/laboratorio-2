#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#endif // FILESYSTEM_H


unsigned char *cargar_archivo(const char* nombre_archivo);

long alto_bmp(unsigned char* data);

long ancho_bmp(unsigned char* data);

long inicio_bmp(unsigned char* data);

long dimension_bmp(unsigned char* data);

unsigned char *bmp_gris(const char* nombre_archivo);

void editar_bmp(const char* nombre_archivo, unsigned char* data);

void blur_kernel(unsigned char* data);

