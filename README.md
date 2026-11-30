# Búsqueda simultánea en C

Programa en C que, dada una colección de números enteros, busca valores en ella **al mismo tiempo** con cuatro métodos de búsqueda y muestra la eficiencia de cada uno:

- **Secuencial** (lineal)
- **Binaria**
- **Por saltos** (Jump search)
- **Interpolación**

Cada método trabaja en su propio hilo (`pthread`) sobre la misma colección y busca exactamente los mismos números. Mientras buscan se muestra una barra de progreso por método, y al terminar se presenta:

- dónde encontró cada método el número que escribió el usuario y cuántas comparaciones necesitó;
- una tabla de eficiencia con el tiempo total, el promedio de comparaciones por búsqueda, cuántos números encontró y la verificación de que los resultados son correctos.

Proyecto de la materia de **Estructuras de Datos (ESD)**.

---

## Ejemplo de ejecución

```
¿Como quieres obtener los datos?
  1) Generar numeros aleatorios
  2) Escribirlos manualmente
Opcion: 1
Escribe el numero de elementos de la coleccion: 200000

Coleccion ordenada con Quicksort en 0.010412 s (Binaria, Saltos e Interpolacion lo necesitan).
Rango de la coleccion: 1 .. 100000

Escribe el numero entero que quieres buscar: 500
¿Cuantas busquedas hacer para medir la eficiencia? (recomendado 10000): 10000

Haciendo 10000 busquedas en 200000 elementos de forma simultanea (4 hilos)...

Secuencial    [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%      0.2530 s  listo
Binaria       [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%      0.0009 s  listo
Saltos        [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%      0.0049 s  listo
Interpolacion [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%      0.0004 s  listo

Resultado para el numero 500:
  Secuencial    encontrado en la posicion 1032  (1033 comparaciones)
  Binaria       encontrado en la posicion 1035  (14 comparaciones)
  Saltos        encontrado en la posicion 1032  (142 comparaciones)
  Interpolacion encontrado en la posicion 1032  (3 comparaciones)

Eficiencia en 10000 busquedas:
┌───────────────┬────────────────┬──────────────────┬──────────────┬────────────┐
│ Metodo        │ Tiempo (seg)   │ Comparac. prom.  │ Encontrados  │ ¿Correcto? │
├───────────────┼────────────────┼──────────────────┼──────────────┼────────────┤
│ Secuencial    │       0.252996 │        105581.17 │         9334 │ Si         │
│ Binaria       │       0.000887 │            15.59 │         9334 │ Si         │
│ Saltos        │       0.004869 │           446.50 │         9334 │ Si         │
│ Interpolacion │       0.000363 │             3.43 │         9334 │ Si         │
└───────────────┴────────────────┴──────────────────┴──────────────┴────────────┘
Tiempo total (en paralelo): 0.310603 s
Metodo mas rapido: Interpolacion
Metodo con menos comparaciones: Interpolacion
```

Si la colección tiene 30 datos o menos, el programa también la imprime completa (ya ordenada).

> Cuando hay números repetidos, cada método puede encontrar el número en una posición distinta (por ejemplo 1032 y 1035). Es correcto: todas esas posiciones tienen el mismo valor.

---

## Requisitos

- Compilador `gcc` (o `clang`)
- Soporte para hilos POSIX (`pthread`)
  - **macOS / Linux:** ya viene incluido.
  - **Windows:** usar [MinGW-w64](https://www.mingw-w64.org/) o MSYS2, que incluyen `pthread`.

## Compilar y ejecutar

Programa principal:

```bash
gcc mb.c lib/mbus/mbus.c lib/mord/mord.c lib/sindata/sindata.c -o mb -pthread -O2
./mb
```

En Windows el ejecutable se llama `mb.exe`.

Versión de prueba sencilla (10,000 búsquedas en 100,000 datos aleatorios, sin menú ni barras):

```bash
gcc pruebahilos.c lib/mbus/mbus.c lib/mord/mord.c lib/sindata/sindata.c -o pruebahilos -pthread -O2
./pruebahilos
```

---

## Estructura del proyecto

```
.
├── mb.c                  # Programa principal (menú, hilos, barras y resultados)
├── pruebahilos.c         # Prueba sencilla de los 4 métodos con hilos
├── Manual.md             # Manual de uso de las librerías
└── lib/
    ├── mbus/             # Librería de métodos de búsqueda
    │   ├── mbus.h
    │   └── mbus.c
    ├── mord/             # Librería de métodos de ordenamiento (se usa Quicksort
    │   ├── mord.h        #   para ordenar la colección antes de buscar)
    │   └── mord.c
    └── sindata/          # Generador de arreglos con números aleatorios
        ├── sindata.h
        └── sindata.c
```

---

## Métodos implementados

| Método        | Mejor caso | Promedio      | Peor caso | ¿Necesita orden? | Idea principal |
|---------------|------------|---------------|-----------|------------------|----------------|
| Secuencial    | O(1)       | O(n)          | O(n)      | No               | Revisa los elementos uno por uno desde el inicio hasta encontrarlo o llegar al final. |
| Binaria       | O(1)       | O(log n)      | O(log n)  | Sí               | Revisa el elemento de en medio; si el buscado es mayor descarta la mitad izquierda, si es menor la derecha, y repite. |
| Por saltos    | O(1)       | O(√n)         | O(√n)     | Sí               | Avanza en saltos de tamaño √n hasta encontrar el bloque donde podría estar el número y luego lo recorre secuencialmente. |
| Interpolación | O(1)       | O(log log n)  | O(n)      | Sí               | Como la binaria, pero en lugar de ir a la mitad *estima* la posición según el valor (como buscar una palabra en un diccionario). Es muy rápida si los datos están repartidos de forma uniforme. |

Como Binaria, Saltos e Interpolación necesitan la colección ordenada, el programa la ordena una sola vez con **Quicksort** (de la librería `mord`) antes de empezar, y muestra cuánto tardó.

---

## ¿Cómo se mide la eficiencia?

Buscar un solo número es tan rápido (microsegundos) que el tiempo casi no se puede comparar. Por eso cada método hace **muchas búsquedas** (las que elija el usuario, se recomiendan 10,000):

1. La primera búsqueda es el número que escribió el usuario.
2. De las demás, la mitad son números que **sí** están en la colección y la otra mitad son números que probablemente **no** están (el peor caso para Secuencial y Saltos).

Para cada método se reporta:

| Dato | Significado |
|------|-------------|
| **Tiempo (seg)** | Tiempo total que tardó en hacer todas las búsquedas. |
| **Comparac. prom.** | Promedio de elementos del arreglo que revisó por búsqueda. No depende de la computadora, así que es la medida más justa. |
| **Encontrados** | Cuántas de las búsquedas tuvieron éxito. Todos los métodos deben dar el mismo número. |
| **¿Correcto?** | `Si` cuando cada posición devuelta contiene el número buscado y la cantidad de encontrados coincide con la de Secuencial (que revisa todo y sirve de referencia). |

---

## Uso de la librería `mbus`

Todos los métodos tienen la misma forma, no modifican el arreglo y devuelven la posición donde encontraron el número, o `-1` si no está:

```c
int Metodo(const int arr[], int n, int x, long *comparaciones);   // comparaciones puede ser NULL
```

Si `comparaciones` no es `NULL`, el método le **suma** cuántos elementos revisó.

Ejemplo:

```c
#include <stdio.h>
#include <stdlib.h>
#include "lib/mbus/mbus.h"
#include "lib/mord/mord.h"
#include "lib/sindata/sindata.h"

int main() {
    int n = 1000;
    int* arr = sindata(n);          // 1000 enteros aleatorios entre 1 y 100000
    Quicksort(arr, n, NULL);        // la binaria necesita el arreglo ordenado

    long comparaciones = 0;
    int pos = BusquedaBinaria(arr, n, 500, &comparaciones);

    if (pos >= 0) printf("Encontrado en la posicion %d (%ld comparaciones)\n", pos, comparaciones);
    else          printf("No encontrado (%ld comparaciones)\n", comparaciones);
    free(arr);
    return 0;
}
```

Funciones disponibles:

| Función | Descripción |
|---------|-------------|
| `BusquedaSecuencial`, `BusquedaBinaria`, `BusquedaSaltos`, `BusquedaInterpolacion` | Métodos de búsqueda (librería `mbus`) |
| `Quicksort`, `EstaOrdenado`, … | Ordenamiento y utilidades (librería `mord`) |
| `sindata(n)` | Crea un arreglo de `n` enteros aleatorios entre 1 y 100000 |
| `sindata_rango(n, min, max)` | Crea un arreglo de `n` enteros aleatorios entre `min` y `max` |

Más detalles en [Manual.md](Manual.md).

---

## ¿Cómo funciona la parte simultánea?

1. Se obtienen los datos (aleatorios o escritos por el usuario) y se ordenan con Quicksort.
2. Se arma la lista de números a buscar (el del usuario y los de prueba).
3. Se crea un hilo por método con `pthread_create`; los cuatro empiezan a la vez. Como buscar **no modifica** el arreglo, los cuatro hilos comparten la misma colección sin necesidad de copiarla.
4. Cada hilo va actualizando su estructura `Progreso`, y el hilo principal la lee cada 100 ms para redibujar las barras.
5. Con `pthread_join` se espera a que todos terminen, se mide el tiempo de cada uno y se verifican los resultados.

> **Nota:** con colecciones grandes (por ejemplo 1,000,000 de datos y 10,000 búsquedas) Secuencial puede tardar un par de segundos. Es normal: sirve para comparar un método O(n) contra los O(log n).
