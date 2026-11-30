#include "mbus.h"

static void sumar(long *comparaciones, long c) {
    if (comparaciones) *comparaciones += c;
}

/* ---------------------------------------------------------------- */
/*  Secuencial (lineal)  O(n)                                        */
/*  Revisa uno por uno desde el inicio. No necesita orden.           */
/* ---------------------------------------------------------------- */

int BusquedaSecuencial(const int arr[], int n, int x, long *comparaciones) {
    long c = 0;
    int pos = -1;
    for (int i = 0; i < n; i++) {
        c++;
        if (arr[i] == x) { pos = i; break; }
    }
    sumar(comparaciones, c);
    return pos;
}

/* ---------------------------------------------------------------- */
/*  Binaria  O(log n)                                                */
/*  Revisa la mitad y descarta la parte donde no puede estar.        */
/* ---------------------------------------------------------------- */

int BusquedaBinaria(const int arr[], int n, int x, long *comparaciones) {
    long c = 0;
    int izq = 0, der = n - 1, pos = -1;
    while (izq <= der) {
        int medio = izq + (der - izq) / 2;   /* evita desbordamiento */
        c++;
        if (arr[medio] == x) { pos = medio; break; }
        if (arr[medio] < x) izq = medio + 1;
        else                der = medio - 1;
    }
    sumar(comparaciones, c);
    return pos;
}

/* ---------------------------------------------------------------- */
/*  Por saltos (Jump search)  O(raiz(n))                             */
/*  Salta de raiz(n) en raiz(n) hasta pasarse del valor y despues    */
/*  busca secuencialmente dentro de ese bloque.                      */
/* ---------------------------------------------------------------- */

static int RaizEntera(int n) {
    int r = 0;
    while ((long) (r + 1) * (r + 1) <= n) r++;
    return r;
}

int BusquedaSaltos(const int arr[], int n, int x, long *comparaciones) {
    if (n <= 0) return -1;
    long c = 0;
    int paso = RaizEntera(n);
    if (paso < 1) paso = 1;

    /* Buscar el bloque [inicio, fin) donde podria estar x */
    int inicio = 0;
    int fin = paso < n ? paso : n;
    for (;;) {
        c++;
        if (arr[fin - 1] >= x) break;          /* x esta en este bloque */
        inicio = fin;
        if (inicio >= n) { sumar(comparaciones, c); return -1; }
        fin = inicio + paso;
        if (fin > n) fin = n;
    }

    /* Busqueda secuencial dentro del bloque */
    int pos = -1;
    for (int i = inicio; i < fin; i++) {
        c++;
        if (arr[i] == x) { pos = i; break; }
        if (arr[i] > x) break;                 /* ya nos pasamos */
    }
    sumar(comparaciones, c);
    return pos;
}

/* ---------------------------------------------------------------- */
/*  Interpolacion  O(log log n) promedio, O(n) peor caso             */
/*  Como la binaria, pero en lugar de revisar la mitad "calcula"     */
/*  donde deberia estar x segun su valor (como buscar en un          */
/*  diccionario). Funciona mejor si los datos estan bien repartidos. */
/* ---------------------------------------------------------------- */

int BusquedaInterpolacion(const int arr[], int n, int x, long *comparaciones) {
    long c = 0;
    int izq = 0, der = n - 1, pos = -1;

    while (izq <= der) {
        if (x < arr[izq] || x > arr[der]) {    /* fuera del rango: no esta */
            c++;
            break;
        }
        if (arr[der] == arr[izq]) {            /* todos iguales: evita dividir entre 0 */
            c++;
            if (arr[izq] == x) pos = izq;
            break;
        }
        /* Se usa long long para que la multiplicacion no se desborde */
        long long estimada = izq + ((long long) x - arr[izq]) * (der - izq)
                                   / ((long long) arr[der] - arr[izq]);
        int p = (int) estimada;
        c++;
        if (arr[p] == x) { pos = p; break; }
        if (arr[p] < x) izq = p + 1;
        else            der = p - 1;
    }
    sumar(comparaciones, c);
    return pos;
}
