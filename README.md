# Ordenamiento simultáneo en C

Programa en C que, dada una colección de números enteros, los ordena **al mismo tiempo** con cuatro métodos de ordenamiento:

- **Burbuja**
- **Quicksort**
- **ShellSort**
- **Radix**

Cada método trabaja en su propio hilo (`pthread`) sobre una copia idéntica de los datos. Mientras ordenan se muestra una barra de progreso por método, y al terminar se presenta una tabla con el tiempo de cada uno y la verificación de que el resultado quedó ordenado.

Proyecto de la materia de **Estructuras de Datos (ESD)**.

---

## Ejemplo de ejecución

```
¿Como quieres obtener los datos?
  1) Generar numeros aleatorios
  2) Escribirlos manualmente
Opcion: 1
Escribe el numero de elementos que deseas ordenar: 50000

Ordenando 50000 elementos de forma simultanea (4 hilos)...

Burbuja   [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%      0.6203 s  listo
Quicksort [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%      0.0054 s  listo
ShellSort [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%      0.0076 s  listo
Radix     [▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓] 100.0%      0.0013 s  listo

┌────────────┬────────────────┬──────────────┐
│ Metodo     │ Tiempo (seg)   │ ¿Ordenado?   │
├────────────┼────────────────┼──────────────┤
│ Burbuja    │       0.620260 │ Si           │
│ Quicksort  │       0.005399 │ Si           │
│ ShellSort  │       0.007642 │ Si           │
│ Radix      │       0.001329 │ Si           │
└────────────┴────────────────┴──────────────┘
Tiempo total (en paralelo): 0.626640 s
Metodo mas rapido: Radix
```

Si se ordenan 30 datos o menos, el programa también imprime el arreglo original y el resultado de cada método.

---

## Requisitos

- Compilador `gcc` (o `clang`)
- Soporte para hilos POSIX (`pthread`)
  - **macOS / Linux:** ya viene incluido.
  - **Windows:** usar [MinGW-w64](https://www.mingw-w64.org/) o MSYS2, que incluyen `pthread`.

## Compilar y ejecutar

Programa principal:

```bash
gcc mo.c lib/mord/mord.c lib/sindata/sindata.c -o mo -pthread -O2
./mo
```

En Windows el ejecutable se llama `mo.exe`.

Versión de prueba sencilla (100,000 datos aleatorios, sin menú ni barras):

```bash
gcc pruebahilos.c lib/mord/mord.c lib/sindata/sindata.c -o pruebahilos -pthread -O2
./pruebahilos
```

---

## Estructura del proyecto

```
.
├── mo.c                  # Programa principal (menú, hilos, barras y resultados)
├── pruebahilos.c         # Prueba sencilla de los 4 métodos con hilos
├── shellsort.c           # Prueba suelta de ShellSort
├── radix.c               # Prueba suelta de Radix
├── Manual.md             # Manual de uso de la librería mord
└── lib/
    ├── mord/             # Librería de métodos de ordenamiento
    │   ├── mord.h
    │   └── mord.c
    └── sindata/          # Generador de arreglos con números aleatorios
        ├── sindata.h
        └── sindata.c
```

---

## Métodos implementados

| Método    | Complejidad promedio | Peor caso     | Idea principal |
|-----------|----------------------|---------------|----------------|
| Burbuja   | O(n²)                | O(n²)         | Compara pares vecinos y los intercambia; en cada pasada el mayor "sube" al final. Se detiene antes si una pasada no hace cambios. |
| Quicksort | O(n log n)           | O(n²) (raro)  | Elige un pivote (mediana de tres) y divide en menores, iguales y mayores; ordena cada parte recursivamente. La partición en tres partes evita que los valores repetidos lo vuelvan lento. |
| ShellSort | ~O(n^1.5)            | O(n²)         | Inserción con saltos (`n/2`, `n/4`, …, `1`) para mover los elementos lejos rápidamente. |
| Radix     | O(d · n)             | O(d · n)      | Ordena dígito por dígito (unidades, decenas, …) con counting sort estable. Soporta números negativos. |

`d` = cantidad de dígitos del número más grande.

La librería también incluye **Inserción** y **Selección** como extra.

---

## Uso de la librería `mord`

Todos los métodos ordenan de menor a mayor, modifican el arreglo que reciben y tienen la misma forma:

```c
void Metodo(int arr[], int n, Progreso *p);   // p puede ser NULL
```

Ejemplo:

```c
#include <stdio.h>
#include <stdlib.h>
#include "lib/mord/mord.h"
#include "lib/sindata/sindata.h"

int main() {
    int n = 1000;
    int* arr = sindata(n);          // 1000 enteros aleatorios entre 1 y 100000

    Quicksort(arr, n, NULL);

    if (EstaOrdenado(arr, n)) printf("Arreglo ordenado\n");
    free(arr);
    return 0;
}
```

Funciones disponibles:

| Función | Descripción |
|---------|-------------|
| `Burbuja`, `Quicksort`, `ShellSort`, `Radix`, `Insercion`, `Seleccion` | Métodos de ordenamiento |
| `EstaOrdenado(arr, n)` | Devuelve `1` si el arreglo está ordenado, `0` si no |
| `mostrar_barra_de_progreso(nombre, actual, total)` | Dibuja una barra de progreso |
| `sindata(n)` | Crea un arreglo de `n` enteros aleatorios entre 1 y 100000 |
| `sindata_rango(n, min, max)` | Crea un arreglo de `n` enteros aleatorios entre `min` y `max` |

Más detalles en [Manual.md](Manual.md).

---

## ¿Cómo funciona la parte simultánea?

1. Se obtienen los datos (aleatorios o escritos por el usuario).
2. Se hacen 4 copias idénticas, una por método, para que todos ordenen exactamente los mismos números.
3. Se crea un hilo por método con `pthread_create`; los cuatro empiezan a la vez.
4. Cada método va actualizando su estructura `Progreso`, y el hilo principal la lee cada 100 ms para redibujar las barras.
5. Con `pthread_join` se espera a que todos terminen, se mide el tiempo de cada uno y se verifica el resultado con `EstaOrdenado`.

> **Nota:** con 100,000 datos o más, Burbuja puede tardar varios segundos. Es normal: sirve para comparar un método O(n²) contra los O(n log n).
