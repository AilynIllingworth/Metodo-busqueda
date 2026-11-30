//en el .h van los prototipos y en el .c van los metodos
#ifndef SINDATA_H
#define SINDATA_H

// Genera un arreglo de 'size' enteros aleatorios en el rango [1, 100000]
int* sindata(int size);

// Genera un arreglo de 'size' enteros aleatorios en el rango [min, max]
int* sindata_rango(int size, int min, int max);

#endif
