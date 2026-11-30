# mbus.h Libreria de Metodos de Busqueda

#### Creado por alumnos de la materia de ESD

Esta libreria contiene funciones para los siguientes métodos de búsqueda:

* Secuencial (lineal)
* Binaria
* Por saltos (Jump search)
* Interpolación

Todos tienen la misma forma, no modifican el arreglo y devuelven la posición
donde encontraron el número, o `-1` si no está:

````c
int Metodo(const int arr[], int n, int x, long *comparaciones);   // comparaciones puede ser NULL
````

Si `comparaciones` no es `NULL`, el método le **suma** cuántos elementos del
arreglo revisó; así se puede medir la eficiencia de cada método sin depender
de la velocidad de la computadora.

> **Importante:** Binaria, Saltos e Interpolación necesitan el arreglo
> **ordenado de menor a mayor**. Para eso se usa `Quicksort` de la librería
> `mord` (`lib/mord/mord.h`). La búsqueda Secuencial funciona con cualquier arreglo.

### 1. Como usar la librería

````c
#include "lib/mbus/mbus.h"
#include "lib/mord/mord.h"       // para ordenar antes de buscar
#include "lib/sindata/sindata.h" // librería para generar arreglos con numeros aleatorios

int main(){
    int* arr = sindata(1000);          // 1000 enteros aleatorios entre 1 y 100000
    Quicksort(arr, 1000, NULL);

    long comp = 0;
    int pos = BusquedaInterpolacion(arr, 1000, 500, &comp);
    if (pos >= 0) printf("Encontrado en %d con %ld comparaciones\n", pos, comp);
    else          printf("No esta\n");
    free(arr);
    return 0;
}
````

Se compila agregando `lib/mbus/mbus.c` (y `lib/mord/mord.c`, `lib/sindata/sindata.c` si se usan):

````bash
gcc programa.c lib/mbus/mbus.c lib/mord/mord.c lib/sindata/sindata.c -o programa
````

### 2. Programa principal: búsqueda simultánea (`mb.c`)

Dada una colección de enteros (aleatoria o escrita por el usuario), la ordena
con Quicksort y después busca **al mismo tiempo** con Secuencial, Binaria,
Saltos e Interpolación. Cada método corre en su propio hilo (`pthread`) y busca
los mismos números en la misma colección; el hilo principal muestra una barra de
progreso por método y al final:

* dónde encontró cada método el número del usuario y con cuántas comparaciones;
* una tabla con el tiempo, el promedio de comparaciones, los números
  encontrados y si los resultados son correctos.

Compilar y ejecutar:

````bash
gcc mb.c lib/mbus/mbus.c lib/mord/mord.c lib/sindata/sindata.c -o mb -pthread -O2
./mb
````

En Windows se compila igual con MinGW (gcc) y se ejecuta `mb.exe`.

### 3. Librería de ordenamiento `mord`

Se conserva del proyecto anterior (Burbuja, Quicksort, ShellSort, Radix,
Inserción y Selección). Todos sus métodos tienen la forma
`void Metodo(int arr[], int n, Progreso *p);` y en este proyecto se usa
`Quicksort` para dejar la colección ordenada antes de buscar.
