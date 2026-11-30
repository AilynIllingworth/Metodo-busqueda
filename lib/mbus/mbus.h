#ifndef MBUS_H
#define MBUS_H

/*
 * Libreria de Metodos de Busqueda (mbus)
 *
 * Todos los metodos tienen la misma forma:
 *
 *     int Metodo(const int arr[], int n, int x, long *comparaciones);
 *
 * - Devuelven la posicion (indice) donde encontraron 'x', o -1 si no esta.
 * - No modifican el arreglo.
 * - Si 'comparaciones' no es NULL, le SUMAN la cantidad de elementos del
 *   arreglo que revisaron (sirve para medir la eficiencia).
 * - Binaria, Saltos e Interpolacion necesitan el arreglo ORDENADO
 *   de menor a mayor. Secuencial funciona con cualquier arreglo.
 */

int BusquedaSecuencial   (const int arr[], int n, int x, long *comparaciones);
int BusquedaBinaria      (const int arr[], int n, int x, long *comparaciones);
int BusquedaSaltos       (const int arr[], int n, int x, long *comparaciones);
int BusquedaInterpolacion(const int arr[], int n, int x, long *comparaciones);

#endif
