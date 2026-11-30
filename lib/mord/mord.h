#ifndef MORD_H
#define MORD_H

/*
 * Progreso de un ordenamiento.
 * Cada metodo va actualizando 'actual' (de 0 a 'total') para que otro hilo
 * pueda dibujar una barra de progreso mientras el metodo trabaja.
 * Se puede pasar NULL si no se quiere medir el progreso.
 */
typedef struct {
    volatile long actual;
    volatile long total;
} Progreso;

/* Metodos de ordenamiento (orden ascendente, modifican el arreglo) */
void Burbuja  (int arr[], int n, Progreso *p);
void Quicksort(int arr[], int n, Progreso *p);
void ShellSort(int arr[], int n, Progreso *p);
void Radix    (int arr[], int n, Progreso *p);
void Insercion(int arr[], int n, Progreso *p);
void Seleccion(int arr[], int n, Progreso *p);

/* Utilidades */
void Intercambiar(int *a, int *b);
int  BuscarMenor(int arr[], int inicio, int n);
int  EstaOrdenado(const int arr[], int n);
void mostrar_barra_de_progreso(const char *nombre, long actual, long total);

#endif
