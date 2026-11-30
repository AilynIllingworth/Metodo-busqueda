/* Compilar: gcc mb.c lib/mbus/mbus.c lib/mord/mord.c lib/sindata/sindata.c -o mb -pthread -O2 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include "lib/mbus/mbus.h"       // libreria de metodos de busqueda
#include "lib/mord/mord.h"       // se usa Quicksort para ordenar los datos antes de buscar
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

typedef int (*MetodoBusqueda)(const int arr[], int n, int x, long *comparaciones);

typedef struct {
    const char* nombre;
    const char* color;
    MetodoBusqueda metodo;
    const int* arr;        // arreglo ordenado (compartido, solo lectura)
    int n;
    const int* objetivos;  // numeros a buscar (el primero es el del usuario)
    int num_busquedas;
    Progreso progreso;
    double tiempo_seg;     // tiempo que tardaron todas las busquedas
    long comparaciones;    // comparaciones totales
    int encontrados;       // cuantas busquedas tuvieron exito
    int pos_usuario;       // posicion del numero del usuario (-1 si no esta)
    long comp_usuario;     // comparaciones para el numero del usuario
    int resultados_validos;
    volatile int terminado;
} TareaBusqueda;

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
    printf(ROJO"║              MÉTODOS DE BÚSQUEDA EN C                                    ║\n");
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
    printf(VERDE"║             ___                                _        _                ║\n");
    printf(VERDE"║            | _ ) _  _  ___ __ _  _  _  ___  __| | __ _ | |               ║\n");
    printf(VERDE"║            | _ \\| || |(_-</ _` || || |/ -_)/ _` |/ _` ||_|               ║\n");
    printf(VERDE"║            |___/ \\_,_|/__/\\__, | \\_,_|\\___|\\__,_|\\__,_|(_)               ║\n");
    printf(VERDE"║                              |_|                                         ║\n");
    printf(ROJO"║                                                                          ║\n");
    printf(ROJO"╚══════════════════════════════════════════════════════════════════════════╝\n");

}

/* Funcion que ejecuta cada hilo: hace TODAS las busquedas con su metodo */
static void* worker(void* arg) {
    TareaBusqueda* t = (TareaBusqueda*) arg;
    t->progreso.total = t->num_busquedas;
    t->progreso.actual = 0;
    t->resultados_validos = 1;

    double t0 = get_time_seconds();
    for (int i = 0; i < t->num_busquedas; i++) {
        long c = 0;
        int pos = t->metodo(t->arr, t->n, t->objetivos[i], &c);
        t->comparaciones += c;
        if (pos >= 0) t->encontrados++;
        if (i == 0) { t->pos_usuario = pos; t->comp_usuario = c; }
        // si dice que lo encontro, en esa posicion debe estar el numero
        if (pos >= 0 && t->arr[pos] != t->objetivos[i]) t->resultados_validos = 0;
        if ((i & 63) == 0) t->progreso.actual = i + 1;
    }
    t->tiempo_seg = get_time_seconds() - t0;
    t->progreso.actual = t->num_busquedas;
    t->terminado = 1;
    return NULL;
}

static void imprimir_arreglo(const char* titulo, const int arr[], int n) {
    printf("%s", titulo);
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

static void barra(const char* nombre, long actual, long total) {
    const int ancho = 40;
    float porcentaje = total > 0 ? (float) actual / total : 1.0f;
    if (porcentaje > 1.0f) porcentaje = 1.0f;
    int llenos = (int) (porcentaje * ancho);
    printf("%-14s[", nombre);
    for (int i = 0; i < ancho; i++) printf(i < llenos ? "▓" : " ");
    printf("] %5.1f%%", porcentaje * 100.0f);
}

static void dibujar_barras(TareaBusqueda t[], double inicio) {
    for (int i = 0; i < NUM_METODOS; i++) {
        printf("%s", t[i].color);
        barra(t[i].nombre, t[i].progreso.actual, t[i].progreso.total);
        if (t[i].terminado) printf("  %10.4f s  listo     ", t[i].tiempo_seg);
        else                printf("  %10.4f s  buscando  ", get_time_seconds() - inicio);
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

    printf("Escribe el numero de elementos de la coleccion: ");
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
    }
    *n_out = n;
    return datos;
}

/*
 * Arma la lista de numeros a buscar. El primero es el que eligio el usuario;
 * del resto, la mitad son numeros que SI estan en la coleccion y la otra
 * mitad son numeros que probablemente NO estan (el peor caso de muchos metodos).
 */
static int* crear_objetivos(const int arr[], int n, int x, int q) {
    int* obj = malloc(q * sizeof(int));
    int* idx = sindata_rango(q, 0, n - 1);
    if (obj == NULL || idx == NULL) { free(obj); free(idx); return NULL; }
    obj[0] = x;
    for (int i = 1; i < q; i++) {
        if (i % 2 == 0) obj[i] = arr[idx[i]];       // existe
        else            obj[i] = arr[idx[i]] + 1;   // puede no existir
    }
    free(idx);
    return obj;
}

int main() {
    begin();

    int n;
    int* datos = leer_datos(&n);
    if (datos == NULL) {
        printf(ROJO "Entrada invalida o sin memoria.\n" RESET);
        return 1;
    }

    // Binaria, Saltos e Interpolacion necesitan los datos ordenados
    double t_orden = get_time_seconds();
    Quicksort(datos, n, NULL);
    t_orden = get_time_seconds() - t_orden;
    printf(CIAN "\nColeccion ordenada con Quicksort en %.6f s "
           "(Binaria, Saltos e Interpolacion lo necesitan).\n" RESET, t_orden);

    if (n <= MAX_MOSTRAR) imprimir_arreglo(BLANCO "Coleccion: ", datos, n);
    else printf(BLANCO "Rango de la coleccion: %d .. %d\n", datos[0], datos[n - 1]);

    int x, q;
    printf(BLANCO "\nEscribe el numero entero que quieres buscar: ");
    if (scanf("%d", &x) != 1) {
        printf(ROJO "Entrada invalida.\n" RESET);
        free(datos);
        return 1;
    }
    printf("¿Cuantas busquedas hacer para medir la eficiencia? (recomendado 10000): ");
    if (scanf("%d", &q) != 1 || q < 1) q = 1;

    if ((double) n * q > 2e9) {
        printf(AMARILLO "Aviso: Secuencial es O(n), con %d datos y %d busquedas puede tardar bastante.\n" RESET, n, q);
    }

    int* objetivos = crear_objetivos(datos, n, x, q);
    if (objetivos == NULL) {
        printf(ROJO "Sin memoria.\n" RESET);
        free(datos);
        return 1;
    }

    TareaBusqueda tareas[NUM_METODOS] = {
        { .nombre = "Secuencial",    .color = ROJO,    .metodo = BusquedaSecuencial    },
        { .nombre = "Binaria",       .color = VERDE,   .metodo = BusquedaBinaria       },
        { .nombre = "Saltos",        .color = AZUL,    .metodo = BusquedaSaltos        },
        { .nombre = "Interpolacion", .color = MAGENTA, .metodo = BusquedaInterpolacion },
    };

    // Todos los metodos buscan LOS MISMOS numeros en LA MISMA coleccion.
    // Buscar no modifica el arreglo, asi que los hilos lo pueden compartir.
    for (int i = 0; i < NUM_METODOS; i++) {
        tareas[i].arr = datos;
        tareas[i].n = n;
        tareas[i].objetivos = objetivos;
        tareas[i].num_busquedas = q;
        tareas[i].progreso.actual = 0;
        tareas[i].progreso.total = 1;
    }

    printf(BLANCO "\nHaciendo %d busquedas en %d elementos de forma simultanea (%d hilos)...\n\n" RESET,
           q, n, NUM_METODOS);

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

    // Secuencial revisa todo, asi que sirve de referencia: todos deben
    // encontrar la misma cantidad de numeros
    for (int i = 1; i < NUM_METODOS; i++) {
        if (tareas[i].encontrados != tareas[0].encontrados) tareas[i].resultados_validos = 0;
    }

    // Resultado del numero que pidio el usuario
    printf(BLANCO "\nResultado para el numero %d:\n", x);
    for (int i = 0; i < NUM_METODOS; i++) {
        printf("  %s%-14s" BLANCO, tareas[i].color, tareas[i].nombre);
        if (tareas[i].pos_usuario >= 0)
            printf("encontrado en la posicion %d", tareas[i].pos_usuario);
        else
            printf("no encontrado");
        printf("  (%ld comparaciones)\n", tareas[i].comp_usuario);
    }

    // Tabla de eficiencia
    printf("\nEficiencia en %d busquedas:\n", q);
    printf("┌───────────────┬────────────────┬──────────────────┬──────────────┬────────────┐\n");
    printf("│ Metodo        │ Tiempo (seg)   │ Comparac. prom.  │ Encontrados  │ ¿Correcto? │\n");
    printf("├───────────────┼────────────────┼──────────────────┼──────────────┼────────────┤\n");
    int mas_rapido = 0, menos_comp = 0;
    for (int i = 0; i < NUM_METODOS; i++) {
        printf("│ %s%-13s" BLANCO " │ %14.6f │ %16.2f │ %12d │ %s%-10s" BLANCO " │\n",
               tareas[i].color, tareas[i].nombre, tareas[i].tiempo_seg,
               (double) tareas[i].comparaciones / q, tareas[i].encontrados,
               tareas[i].resultados_validos ? VERDE : ROJO,
               tareas[i].resultados_validos ? "Si" : "NO");
        if (tareas[i].tiempo_seg < tareas[mas_rapido].tiempo_seg) mas_rapido = i;
        if (tareas[i].comparaciones < tareas[menos_comp].comparaciones) menos_comp = i;
    }
    printf("└───────────────┴────────────────┴──────────────────┴──────────────┴────────────┘\n");
    printf("Tiempo total (en paralelo): %.6f s\n", total);
    printf("Metodo mas rapido: %s%s" RESET "\n", tareas[mas_rapido].color, tareas[mas_rapido].nombre);
    printf(BLANCO "Metodo con menos comparaciones: %s%s" RESET "\n",
           tareas[menos_comp].color, tareas[menos_comp].nombre);
    printf(RESET);

    free(objetivos);
    free(datos);
    return 0;
}
