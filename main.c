#include <stdio.h>
#include <stdlib.h>
#include "filesystem.h"

char entrada[30];
int i;
unsigned char *imagen_grises;
char gris = 0;
char salir = 0;

int main()
{
    printf("BMP_EDITOR\n");

    printf("Ingrese el nombre del archivo\n");

    scanf("%s", entrada);

    while(salir == 0)
    {
        i = 0;

        printf("Escoja una opcion: \n");

        printf("1: Convertir la imagen %s a escala de gris\n", entrada);

        printf("2: Pasar la imagen %s por una convolucion\n", entrada);

        printf("Otro: salir\n");

        scanf("%d",&i);

        switch (i)
        {
        case 1:

            imagen_grises = bmp_gris(entrada);

            gris = 1;

        break;
        case 2:

            if(gris == 0)
            {
                imagen_grises = bmp_gris(entrada);

                gris = 1;
            }

            // entra convolucion

            blur_kernel(imagen_grises);

        break;
        default: salir = 1;

        }
    }

    free(imagen_grises);
    printf("Adios...\n");

}
