# mord.h Libreria de Metodos de Ordenamiento

#### Creado por alumnos de la materia de ESD

Esta libreria contiene funciones para los siguientes métodos de ordenamiento:

* Burbuja
* Quicksort
* ShellSort
* Radix
* Inserción (extra)
* Selección (extra)

Todos ordenan de menor a mayor, modifican el arreglo que reciben y tienen la misma forma:

````c
void Metodo(int arr[], int n, Progreso *p);   // p puede ser NULL
````

`Progreso` guarda cuánto lleva el método (`actual` de `total`) para poder dibujar
una barra de progreso desde otro hilo.

### 1. Como usar la librería

````c
#include "lib/mord/mord.h"
#include "lib/sindata/sindata.h" // librería para generar arreglos con numeros aleatorios

int main(){
    int* arr = sindata(1000);          // 1000 enteros aleatorios entre 1 y 100000
    Quicksort(arr, 1000, NULL);
    if (EstaOrdenado(arr, 1000)) printf("Listo\n");
    free(arr);
    return 0;
}
````

### 2. Programa principal: ordenamiento simultáneo (`mo.c`)

Dada una colección de enteros (aleatoria o escrita por el usuario), la ordena
**al mismo tiempo** con Burbuja, Quicksort, ShellSort y Radix. Cada método corre
en su propio hilo (`pthread`) con una copia idéntica de los datos; el hilo
principal muestra una barra de progreso por método y al final una tabla con el
tiempo de cada uno y si el resultado quedó ordenado.

Compilar y ejecutar:

````bash
gcc mo.c lib/mord/mord.c lib/sindata/sindata.c -o mo -pthread -O2
./mo
````

En Windows se compila igual con MinGW (gcc) y se ejecuta `mo.exe`.
