/* Compilar: gcc pruebahilos.c lib/mord/mord.c lib/sindata/sindata.c -o pruebahilos -pthread -O2*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include "lib/sindata/sindata.h"
#include "lib/mord/mord.h"


typedef struct {
    int id;
    const char* nombre;
    int* arr;
    int n;
    double tiempo_seg; // almacenar el tiempo en segundos
    int orden_valido;

} TareaOrdenamiento;

static double get_time_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

void* worker_burbuja(void* arg) {
    TareaOrdenamiento* t = (TareaOrdenamiento*)arg;
    double t0 = get_time_seconds();
    Burbuja(t->arr, t->n, NULL);
    double t1 = get_time_seconds();
    t->tiempo_seg = t1 - t0;
    t->orden_valido = EstaOrdenado(t->arr, t->n);
    pthread_exit(NULL);
}

void* worker_quicksort(void* arg) {
    TareaOrdenamiento* t = (TareaOrdenamiento*)arg;
    double t0 = get_time_seconds();
    Quicksort(t->arr, t->n, NULL);
    double t1 = get_time_seconds();
    t->tiempo_seg = t1 - t0;
    t->orden_valido = EstaOrdenado(t->arr, t->n);
    pthread_exit(NULL);
}

void* worker_shellsort(void* arg) {
    TareaOrdenamiento* t = (TareaOrdenamiento*)arg;
    double t0 = get_time_seconds();
    ShellSort(t->arr, t->n, NULL);
    double t1 = get_time_seconds();
    t->tiempo_seg = t1 - t0;
    t->orden_valido = EstaOrdenado(t->arr, t->n);
    pthread_exit(NULL);
}

void* worker_radix(void* arg) {
    TareaOrdenamiento* t = (TareaOrdenamiento*)arg;
    double t0 = get_time_seconds();
    Radix(t->arr, t->n, NULL);
    double t1 = get_time_seconds();
    t->tiempo_seg = t1 - t0;
    t->orden_valido = EstaOrdenado(t->arr, t->n);
    pthread_exit(NULL);
}

int main() {
    enum { NUM_HILOS = 4 };
    const int N = 100000;

    int* base = sindata(N);
    if (base == NULL) {
        printf("Sin memoria\n");
        return 1;
    }

    const char* nombres[NUM_HILOS] = { "Burbuja", "Quicksort", "ShellSort", "Radix" };
    void* (*workers[NUM_HILOS])(void*) = {
        worker_burbuja, worker_quicksort, worker_shellsort, worker_radix
    };

    TareaOrdenamiento tareas[NUM_HILOS];
    pthread_t hilos[NUM_HILOS];

    
    for (int i = 0; i < NUM_HILOS; i++) {
        tareas[i].id = i;
        tareas[i].nombre = nombres[i];
        tareas[i].n = N;
        tareas[i].tiempo_seg = 0;
        tareas[i].orden_valido = 0;
        tareas[i].arr = malloc(N * sizeof(int));
        if (tareas[i].arr == NULL) {
            printf("Sin memoria\n");
            return 1;
        }
        memcpy(tareas[i].arr, base, N * sizeof(int));
    }

    printf("Ordenando %d elementos con %d hilos...\n", N, NUM_HILOS);

    for (int i = 0; i < NUM_HILOS; i++) {
        pthread_create(&hilos[i], NULL, workers[i], &tareas[i]);
    }
    for (int i = 0; i < NUM_HILOS; i++) {
        pthread_join(hilos[i], NULL);
    }

    for (int i = 0; i < NUM_HILOS; i++) {
        printf("%-10s %10.6f s   %s\n", tareas[i].nombre, tareas[i].tiempo_seg,
               tareas[i].orden_valido ? "ordenado" : "NO ordenado");
        free(tareas[i].arr);
    }

    free(base);
    return 0;
}
