#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sindata.h"

int* sindata_rango(int size, int min, int max) {
    static int semilla_lista = 0;
    if (size <= 0 || max < min) return NULL;

    int* array = malloc(size * sizeof(int));
    if (array == NULL) return NULL;

    // La semilla solo se inicializa una vez para no repetir datos
    if (!semilla_lista) {
        srand((unsigned) time(NULL));
        semilla_lista = 1;
    }

    long rango = (long) max - min + 1;
    for (int i = 0; i < size; i++) {
        // Se combinan dos llamadas a rand() porque en Windows RAND_MAX = 32767
        long r = ((long) rand() << 15) ^ rand();
        array[i] = (int) (min + r % rango);
    }
    return array;
}

int* sindata(int size) {
    return sindata_rango(size, 1, 100000);
}
