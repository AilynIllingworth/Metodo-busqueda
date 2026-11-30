/* Compilar: gcc pruebahilos.c lib/mbus/mbus.c lib/mord/mord.c lib/sindata/sindata.c -o pruebahilos -pthread -O2 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include "lib/sindata/sindata.h"
#include "lib/mord/mord.h"
#include "lib/mbus/mbus.h"

typedef int (*MetodoBusqueda)(const int arr[], int n, int x, long *comparaciones);

typedef struct {
    const char* nombre;
    MetodoBusqueda metodo;
    const int* arr;
    int n;
    const int* objetivos;
    int q;
    double tiempo_seg;
    long comparaciones;
    int encontrados;
} TareaBusqueda;

static double get_time_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

void* worker(void* arg) {
    TareaBusqueda* t = (TareaBusqueda*)arg;
    double t0 = get_time_seconds();
    for (int i = 0; i < t->q; i++) {
        if (t->metodo(t->arr, t->n, t->objetivos[i], &t->comparaciones) >= 0)
            t->encontrados++;
    }
    t->tiempo_seg = get_time_seconds() - t0;
    pthread_exit(NULL);
}

int main() {
    enum { NUM_HILOS = 4 };
    const int N = 100000;   // tamano de la coleccion
    const int Q = 10000;    // cantidad de busquedas

    int* base = sindata(N);
    int* objetivos = sindata(Q);   // numeros a buscar (algunos estaran y otros no)
    if (base == NULL || objetivos == NULL) {
        printf("Sin memoria\n");
        return 1;
    }
    Quicksort(base, N, NULL);   // Binaria, Saltos e Interpolacion necesitan orden

    TareaBusqueda tareas[NUM_HILOS] = {
        { .nombre = "Secuencial", .metodo = BusquedaSecuencial },
        { .nombre = "Binaria", .metodo = BusquedaBinaria },
        { .nombre = "Saltos", .metodo = BusquedaSaltos },
        { .nombre = "Interpolacion", .metodo = BusquedaInterpolacion },
    };
    pthread_t hilos[NUM_HILOS];

    for (int i = 0; i < NUM_HILOS; i++) {
        tareas[i].arr = base;
        tareas[i].n = N;
        tareas[i].objetivos = objetivos;
        tareas[i].q = Q;
    }

    printf("Haciendo %d busquedas en %d elementos con %d hilos...\n", Q, N, NUM_HILOS);

    for (int i = 0; i < NUM_HILOS; i++) {
        pthread_create(&hilos[i], NULL, worker, &tareas[i]);
    }
    for (int i = 0; i < NUM_HILOS; i++) {
        pthread_join(hilos[i], NULL);
    }

    for (int i = 0; i < NUM_HILOS; i++) {
        printf("%-14s %10.6f s   %10.2f comparaciones prom.   %d encontrados\n",
               tareas[i].nombre, tareas[i].tiempo_seg,
               (double) tareas[i].comparaciones / Q, tareas[i].encontrados);
    }

    free(objetivos);
    free(base);
    return 0;
}
