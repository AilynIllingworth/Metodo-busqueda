/* Compilar: gcc mo.c lib/mord/mord.c lib/sindata/sindata.c -o mo -pthread -O2 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include "lib/mord/mord.h"
#include "lib/sindata/sindata.h" // libreria para generar arreglos con numeros aleatorios
#define RESET   "\033[0m"
#define ROJO    "\033[31m"
#define VERDE   "\033[32m"
#define AMARILLO "\033[33m"
#define AZUL    "\033[34m"
#define MAGENTA "\033[35m"
#define CIAN    "\033[36m"
#define BLANCO  "\033[37m"

#define NUM_METODOS 4
#define MAX_MOSTRAR 30   // si hay pocos datos se imprimen completos

typedef void (*MetodoOrden)(int arr[], int n, Progreso *p);

typedef struct {
    const char* nombre;
    const char* color;
    MetodoOrden metodo;
    int* arr;              // copia propia de los datos
    int n;
    Progreso progreso;
    double tiempo_seg;     // tiempo que tardo el ordenamiento
    int orden_valido;
    volatile int terminado;
} TareaOrdenamiento;

static void limpiar_pantalla(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static double get_time_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

static void dormir_ms(int ms) {
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
    nanosleep(&ts, NULL);
}

void begin(){
    limpiar_pantalla();
    printf(ROJO"╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf(ROJO"║              MÉTODOS DE ORDENAMIENTO EN C                                ║\n");
    printf(ROJO"║                                                                          ║\n");
    printf(ROJO"╠══════════════════════════════════════════════════════════════════════════╣\n");
    printf(ROJO"║                    ..▄███▄███▄                                           ║\n");
    printf(ROJO"║                    ..█████████                                           ║\n");
    printf(ROJO"║                    ..::▀█████▀.                                          ║\n");
    printf(ROJO"║                    ..:..▀█▀                                              ║\n");
    printf(ROJO"║                    ..:..█.                                               ║\n");
    printf(ROJO"║                    ..:.█                                                 ║\n");
    printf(ROJO"║                    ...█                                                  ║\n");
    printf(ROJO"║                    ..█....███████                                        ║\n");
    printf(ROJO"║                    .██...██##███#██:                                     ║\n");
    printf(ROJO"║                    ██...█######█#████                                    ║\n");
    printf(ROJO"║                    ██..██###(o)##█#█#█                                   ║\n");
    printf(ROJO"║                    ███###█#####█#█####█                                  ║\n");
    printf(ROJO"║                    ▀██##█.██####██#####█                                 ║\n");
    printf(ROJO"║                    .▀██▀..█#############█                                ║\n");
    printf(ROJO"║                    ....:...█#####█######█                                ║\n");
    printf(ROJO"║                    ....:...█####█#█#####█                                ║\n");
    printf(ROJO"║                    .:..:...█###█###█####█                                ║\n");
    printf(ROJO"║                    .:..:...█###█...█###█                                 ║\n");
    printf(ROJO"║                    .:..:..██#██...██##██                                 ║\n");
    printf(ROJO"║                    █████████████████████                                 ║\n");
    printf(ROJO"║                                                                          ║\n");
    printf(VERDE"║   ___          _                                 _        _              ║\n");
    printf(VERDE"║  / _ \\ _ _  __| |___ _ _  __ _ _ __  _  ___ _ _ | |_ ___ | |             ║\n");
    printf(VERDE"║ | (_) | '_|/ _` / -_) ' \\/ _` | '  \\| || -_) ' \\|  _/ _ \\|_|             ║\n");
    printf(VERDE"║  \\___/|_|  \\__,_\\___|_||_\\__,_|_|_|_|\\_,_\\___|_||_|\\__\\___/(_)             ║\n");
    printf(ROJO"║                                                                          ║\n");
    printf(ROJO"╚══════════════════════════════════════════════════════════════════════════╝\n");

}

/* Funcion que ejecuta cada hilo */
static void* worker(void* arg) {
    TareaOrdenamiento* t = (TareaOrdenamiento*) arg;
    double t0 = get_time_seconds();
    t->metodo(t->arr, t->n, &t->progreso);
    double t1 = get_time_seconds();
    t->tiempo_seg = t1 - t0;
    t->orden_valido = EstaOrdenado(t->arr, t->n);
    t->terminado = 1;
    return NULL;
}

static void imprimir_arreglo(const char* titulo, const int arr[], int n) {
    printf("%s", titulo);
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

static void dibujar_barras(TareaOrdenamiento t[], double inicio) {
    for (int i = 0; i < NUM_METODOS; i++) {
        printf("%s", t[i].color);
        mostrar_barra_de_progreso(t[i].nombre, t[i].progreso.actual, t[i].progreso.total);
        if (t[i].terminado) printf("  %10.4f s  listo     ", t[i].tiempo_seg);
        else                printf("  %10.4f s  ordenando ", get_time_seconds() - inicio);
        printf(RESET "\n");
    }
    fflush(stdout);
}

static int* leer_datos(int* n_out) {
    int opcion, n;
    printf(BLANCO "\n¿Como quieres obtener los datos?\n");
    printf("  1) Generar numeros aleatorios\n");
    printf("  2) Escribirlos manualmente\n");
    printf("Opcion: ");
    if (scanf("%d", &opcion) != 1) return NULL;

    printf("Escribe el numero de elementos que deseas ordenar: ");
    if (scanf("%d", &n) != 1 || n <= 0) return NULL;

    int* datos;
    if (opcion == 2) {
        datos = malloc(n * sizeof(int));
        if (datos == NULL) return NULL;
        printf("Escribe los %d enteros separados por espacio o enter:\n", n);
        for (int i = 0; i < n; i++) {
            if (scanf("%d", &datos[i]) != 1) { free(datos); return NULL; }
        }
    } else {
        datos = sindata(n);
        if (n >= 100000) {
            printf(AMARILLO "Aviso: Burbuja es O(n^2), con %d datos puede tardar bastante.\n" RESET, n);
        }
    }
    *n_out = n;
    return datos;
}

int main() {
    begin();

    int n;
    int* datos = leer_datos(&n);
    if (datos == NULL) {
        printf(ROJO "Entrada invalida o sin memoria.\n" RESET);
        return 1;
    }

    TareaOrdenamiento tareas[NUM_METODOS] = {
        { .nombre = "Burbuja",   .color = ROJO,    .metodo = Burbuja   },
        { .nombre = "Quicksort", .color = VERDE,   .metodo = Quicksort },
        { .nombre = "ShellSort", .color = AZUL,    .metodo = ShellSort },
        { .nombre = "Radix",     .color = MAGENTA, .metodo = Radix     },
    };

    // Cada metodo recibe su propia copia de LOS MISMOS datos
    for (int i = 0; i < NUM_METODOS; i++) {
        tareas[i].n = n;
        tareas[i].arr = malloc(n * sizeof(int));
        if (tareas[i].arr == NULL) {
            printf(ROJO "Sin memoria.\n" RESET);
            return 1;
        }
        memcpy(tareas[i].arr, datos, n * sizeof(int));
        tareas[i].progreso.actual = 0;
        tareas[i].progreso.total = 1;
    }

    if (n <= MAX_MOSTRAR) imprimir_arreglo(BLANCO "\nDatos originales: ", datos, n);

    printf(BLANCO "\nOrdenando %d elementos de forma simultanea (%d hilos)...\n\n" RESET,
           n, NUM_METODOS);

    // Lanzar todos los hilos al mismo tiempo
    pthread_t hilos[NUM_METODOS];
    double inicio = get_time_seconds();
    for (int i = 0; i < NUM_METODOS; i++) {
        if (pthread_create(&hilos[i], NULL, worker, &tareas[i]) != 0) {
            printf(ROJO "No se pudo crear el hilo de %s\n" RESET, tareas[i].nombre);
            return 1;
        }
    }

    // Mientras trabajan, el hilo principal dibuja el progreso
    int todos_listos = 0;
    while (!todos_listos) {
        dibujar_barras(tareas, inicio);
        dormir_ms(100);
        todos_listos = 1;
        for (int i = 0; i < NUM_METODOS; i++) {
            if (!tareas[i].terminado) todos_listos = 0;
        }
        printf("\033[%dA", NUM_METODOS);   // subir el cursor para redibujar
    }

    for (int i = 0; i < NUM_METODOS; i++) pthread_join(hilos[i], NULL);
    double total = get_time_seconds() - inicio;
    dibujar_barras(tareas, inicio);

    // Resultados
    printf(BLANCO "\n┌────────────┬────────────────┬──────────────┐\n");
    printf("│ Metodo     │ Tiempo (seg)   │ ¿Ordenado?   │\n");
    printf("├────────────┼────────────────┼──────────────┤\n");
    int mas_rapido = 0;
    for (int i = 0; i < NUM_METODOS; i++) {
        printf("│ %s%-10s" BLANCO " │ %14.6f │ %s%-12s" BLANCO " │\n",
               tareas[i].color, tareas[i].nombre, tareas[i].tiempo_seg,
               tareas[i].orden_valido ? VERDE : ROJO,
               tareas[i].orden_valido ? "Si" : "NO");
        if (tareas[i].tiempo_seg < tareas[mas_rapido].tiempo_seg) mas_rapido = i;
    }
    printf("└────────────┴────────────────┴──────────────┘\n");
    printf("Tiempo total (en paralelo): %.6f s\n", total);
    printf("Metodo mas rapido: %s%s" RESET "\n", tareas[mas_rapido].color, tareas[mas_rapido].nombre);

    if (n <= MAX_MOSTRAR) {
        for (int i = 0; i < NUM_METODOS; i++) {
            char titulo[64];
            snprintf(titulo, sizeof titulo, "%s%-10s" BLANCO ": ", tareas[i].color, tareas[i].nombre);
            imprimir_arreglo(titulo, tareas[i].arr, n);
        }
    }
    printf(RESET);

    for (int i = 0; i < NUM_METODOS; i++) free(tareas[i].arr);
    free(datos);
    return 0;
}
