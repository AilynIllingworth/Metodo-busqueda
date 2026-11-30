#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "mord.h"

/* ---------------------------------------------------------------- */
/*  Utilidades                                                       */
/* ---------------------------------------------------------------- */

static void progreso_iniciar(Progreso *p, long total) {
    if (p) { p->total = total > 0 ? total : 1; p->actual = 0; }
}

static void progreso_set(Progreso *p, long actual) {
    if (p) p->actual = actual;
}

static void progreso_sumar(Progreso *p, long cantidad) {
    if (p) p->actual += cantidad;
}

static void progreso_terminar(Progreso *p) {
    if (p) p->actual = p->total;
}

void Intercambiar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int BuscarMenor(int arr[], int inicio, int n) {
    int pos = inicio;
    for (int i = inicio + 1; i < n; i++) {
        if (arr[i] < arr[pos]) pos = i;
    }
    return pos;
}

int EstaOrdenado(const int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) return 0;
    }
    return 1;
}

void mostrar_barra_de_progreso(const char *nombre, long actual, long total) {
    const int ancho_barra = 40;
    float porcentaje = total > 0 ? (float) actual / total : 1.0f;
    if (porcentaje > 1.0f) porcentaje = 1.0f;
    int llenos = (int) (porcentaje * ancho_barra);

    printf("%-10s[", nombre);
    for (int i = 0; i < ancho_barra; i++) {
        printf(i < llenos ? "▓" : " ");
    }
    printf("] %5.1f%%", porcentaje * 100.0f);
}

/* ---------------------------------------------------------------- */
/*  Burbuja  O(n^2)                                                  */
/* ---------------------------------------------------------------- */

void Burbuja(int arr[], int n, Progreso *p) {
    /* El trabajo de la pasada i es (n-1-i) comparaciones; se mide el
       progreso por comparaciones para que la barra avance parejo. */
    long total = (long) n * (n - 1) / 2;
    long hechas = 0;
    progreso_iniciar(p, total);

    for (int i = 0; i < n - 1; i++) {
        int hubo_cambio = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                Intercambiar(&arr[j], &arr[j + 1]);
                hubo_cambio = 1;
            }
        }
        hechas += n - 1 - i;
        progreso_set(p, hechas);
        if (!hubo_cambio) break;   /* ya esta ordenado */
    }
    progreso_terminar(p);
}

/* ---------------------------------------------------------------- */
/*  Quicksort  O(n log n) promedio                                   */
/* ---------------------------------------------------------------- */

static int MedianaDeTres(int a, int b, int c) {
    if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
    return c;
}

/*
 * Particion en tres partes (menores | iguales | mayores al pivote).
 * Asi los valores repetidos no hacen que Quicksort se vuelva O(n^2).
 * Al terminar: arr[izq..*lt-1] < pivote, arr[*lt..*gt] == pivote,
 *              arr[*gt+1..der] > pivote
 */
static void Particion(int arr[], int izq, int der, int *lt, int *gt) {
    int pivote = MedianaDeTres(arr[izq], arr[izq + (der - izq) / 2], arr[der]);
    int menor = izq, i = izq, mayor = der;

    while (i <= mayor) {
        if (arr[i] < pivote)      Intercambiar(&arr[menor++], &arr[i++]);
        else if (arr[i] > pivote) Intercambiar(&arr[i], &arr[mayor--]);
        else                      i++;
    }
    *lt = menor;
    *gt = mayor;
}

static void QuicksortRec(int arr[], int izq, int der, Progreso *p) {
    while (izq < der) {
        int lt, gt;
        Particion(arr, izq, der, &lt, &gt);
        progreso_sumar(p, gt - lt + 1);   /* estos ya estan en su lugar */

        /* Se hace recursion sobre la parte mas chica y se itera sobre la
           grande, para que la pila nunca crezca mas de log2(n) niveles. */
        if (lt - izq < der - gt) {
            QuicksortRec(arr, izq, lt - 1, p);
            izq = gt + 1;
        } else {
            QuicksortRec(arr, gt + 1, der, p);
            der = lt - 1;
        }
    }
    if (izq == der) progreso_sumar(p, 1); /* un solo elemento: ya ordenado */
}

void Quicksort(int arr[], int n, Progreso *p) {
    progreso_iniciar(p, n);
    if (n > 1) QuicksortRec(arr, 0, n - 1, p);
    progreso_terminar(p);
}

/* ---------------------------------------------------------------- */
/*  ShellSort  (secuencia de saltos n/2, n/4, ..., 1)                */
/* ---------------------------------------------------------------- */

void ShellSort(int arr[], int n, Progreso *p) {
    /* Progreso: cada salto (gap) recorre n - gap posiciones */
    long total = 0;
    for (int gap = n / 2; gap > 0; gap /= 2) total += n - gap;
    progreso_iniciar(p, total);

    long hechas = 0;
    for (int gap = n / 2; gap > 0; gap /= 2) {
        /* Insercion con saltos de tamano 'gap' */
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;

            hechas++;
            if ((hechas & 1023) == 0) progreso_set(p, hechas);
        }
    }
    progreso_terminar(p);
}

/* ---------------------------------------------------------------- */
/*  Radix (LSD, base 10) - soporta negativos                         */
/* ---------------------------------------------------------------- */

/* Counting sort estable segun el digito 'exp' (1, 10, 100, ...) */
static void ContarPorDigito(unsigned int arr[], unsigned int salida[], int n,
                            unsigned long exp) {
    int conteo[10] = {0};

    for (int i = 0; i < n; i++) conteo[(arr[i] / exp) % 10]++;
    for (int d = 1; d < 10; d++) conteo[d] += conteo[d - 1];
    for (int i = n - 1; i >= 0; i--) {         /* al reves = estable */
        salida[--conteo[(arr[i] / exp) % 10]] = arr[i];
    }
    for (int i = 0; i < n; i++) arr[i] = salida[i];
}

void Radix(int arr[], int n, Progreso *p) {
    if (n <= 1) { progreso_iniciar(p, 1); progreso_terminar(p); return; }

    /* Para soportar negativos se desplazan todos los valores restando el
       minimo, asi todos quedan >= 0 (se usa unsigned para no desbordar). */
    int minimo = arr[0];
    for (int i = 1; i < n; i++) if (arr[i] < minimo) minimo = arr[i];

    unsigned int *aux    = malloc(n * sizeof(unsigned int));
    unsigned int *salida = malloc(n * sizeof(unsigned int));
    if (aux == NULL || salida == NULL) {
        free(aux); free(salida);
        Quicksort(arr, n, p);       /* sin memoria: respaldo */
        return;
    }

    unsigned int maximo = 0;
    for (int i = 0; i < n; i++) {
        aux[i] = (unsigned int) ((long long) arr[i] - minimo);
        if (aux[i] > maximo) maximo = aux[i];
    }

    /* Cantidad de digitos del maximo = cantidad de pasadas */
    int digitos = 1;
    for (unsigned int m = maximo; m >= 10; m /= 10) digitos++;
    progreso_iniciar(p, digitos);

    unsigned long exp = 1;
    for (int d = 0; d < digitos; d++, exp *= 10) {
        ContarPorDigito(aux, salida, n, exp);
        progreso_set(p, d + 1);
    }

    for (int i = 0; i < n; i++) arr[i] = (int) ((long long) aux[i] + minimo);

    free(aux);
    free(salida);
    progreso_terminar(p);
}

/* ---------------------------------------------------------------- */
/*  Insercion y Seleccion  O(n^2)  (extra, no los pide la tarea)     */
/* ---------------------------------------------------------------- */

void Insercion(int arr[], int n, Progreso *p) {
    progreso_iniciar(p, n);
    for (int i = 1; i < n; i++) {
        int clave = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > clave) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = clave;
        progreso_set(p, i + 1);
    }
    progreso_terminar(p);
}

void Seleccion(int arr[], int n, Progreso *p) {
    progreso_iniciar(p, n);
    for (int i = 0; i < n - 1; i++) {
        int pos_menor = BuscarMenor(arr, i, n);
        Intercambiar(&arr[i], &arr[pos_menor]);
        progreso_set(p, i + 1);
    }
    progreso_terminar(p);
}
