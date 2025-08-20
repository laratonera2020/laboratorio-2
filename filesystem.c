#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

unsigned char *cargar_archivo(const char *nombre_archivo)
{
    unsigned char *imagen;

    FILE *archivo = fopen(nombre_archivo, "rb");

    if(archivo == NULL)
    {
        printf("Error para leer el archivo\n");
    }

    fseek(archivo, 0, SEEK_END);

    long dimension = ftell(archivo);

    fseek(archivo, 0, SEEK_SET);

    imagen = malloc(dimension);

    if(imagen == NULL) printf("ERROR, no se ha podido cargar la imagen\n");

    fread(imagen, 1, dimension, archivo);

    fclose(archivo);

    return imagen;
}

long inicio_bmp(unsigned char* data)
{
    long inicio;

    inicio = *(data + 13) * 0X1000000 + *(data + 12) * 0X10000 + *(data + 11) * 0X100 + *(data + 10);

    return inicio;
}

long ancho_bmp(unsigned char* data)
{
    long ancho;

    ancho = *(data + 21) * 0X1000000 + *(data + 20) * 0X10000 + *(data + 19) * 0X100 + *(data + 18);

    return ancho;
}

long alto_bmp(unsigned char* data)
{
    long alto;

    alto = *(data + 25) * 0X1000000 + *(data + 24) * 0X10000 + *(data + 23) * 0X100 + *(data + 22);

    return alto;
}

long dimension_bmp(unsigned char* data)
{
    long dimension;

    dimension = *(data + 5) * 0X1000000 + *(data + 4) * 0X10000 + *(data + 3) * 0X100 + *(data + 2);

    return dimension;
}

void editar_bmp(const char* nombre_archivo, unsigned char* data)
{
    FILE *archivo = fopen(nombre_archivo, "wb");

    if(archivo == NULL)
    {
        printf("Error para crear el archivo editado\n");
    }

    int dimension = dimension_bmp(data);

    fwrite(data, 1, dimension, archivo);

    fclose(archivo);

}


unsigned char *bmp_gris(const char* nombre_archivo)
{
    unsigned char *imagen;            // Apuntador al bloque de memoria donde se va a cargar el bmp

    imagen = cargar_archivo(nombre_archivo);   // Cargar el archivo en memoria

    long ancho = ancho_bmp(imagen);

    long alto = alto_bmp(imagen);

    long inicio = inicio_bmp(imagen);

    long indice;

    float gray_v;

    unsigned char blue, green, red, gray;

    indice = inicio;

    for(int y = 0; y < alto; y++)
    {
        for(int x = 0; x < ancho; x++)
        {
            blue = imagen[indice];

            indice ++;

            green = imagen[indice];

            indice ++;

            red = imagen[indice];

            indice ++;

            gray_v = 0.299 * red + 0.587 * blue + 0.114 * green;

            gray = (unsigned char)gray_v;

            imagen[indice - 3] = gray;

            imagen[indice - 2] = gray;

            imagen[indice - 1] = gray;

        }
        //indice += relleno;
    }

    editar_bmp("gris.bmp", imagen);

    return imagen;
}

void blur_kernel(unsigned char* data)
{
    int width = ancho_bmp(data);

    int height = alto_bmp(data);

    int kernel[3][3] = {
        {1, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    };

    int divisor = 9;

    int inicio = inicio_bmp(data);

    unsigned char* output = data;

    output = output + inicio;

    data = data + inicio;

    int stride = ((width * 3 + 3) / 4) * 4;

    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            int sumB = 0, sumG = 0, sumR = 0;
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    int px = x + kx;
                    int py = y + ky;
                    unsigned char *pixel = data + py * stride + px * 3;
                    int weight = kernel[(ky + 1) * 3 + (kx + 1)];
                    sumB += pixel[0] * weight;
                    sumG += pixel[1] * weight;
                    sumR += pixel[2] * weight;
                }
            }
            unsigned char *outPixel = output + y * stride + x * 3;
            outPixel[0] = fmin(fmax(sumB / divisor, 0), 255);
            outPixel[1] = fmin(fmax(sumG / divisor, 0), 255);
            outPixel[2] = fmin(fmax(sumR / divisor, 0), 255);
        }
    }

    data = data - inicio;

    output = output - inicio;

    editar_bmp("kernel.bmp", output);

    free(output);

}
