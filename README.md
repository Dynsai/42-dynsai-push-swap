*Este proyecto ha sido creado como parte del currículo de 42 por parenas-.*

.
# push_swap

## Descripción

**push_swap** es un proyecto de la escuela 42 cuyo objetivo es ordenar una pila de números enteros utilizando un conjunto limitado de operaciones, con el menor número de movimientos posible.

El programa recibe una lista de números enteros como argumentos, los almacena en una pila llamada `a`, y los ordena en orden ascendente utilizando una segunda pila auxiliar llamada `b`. La salida del programa es la secuencia de operaciones realizadas para ordenar la pila.

### Operaciones disponibles

| Operación | Descripción |
|---|---|
| `sa` | Intercambia los dos primeros elementos de `a` |
| `sb` | Intercambia los dos primeros elementos de `b` |
| `ss` | `sa` y `sb` simultáneamente |
| `pa` | Mueve el primer elemento de `b` a `a` |
| `pb` | Mueve el primer elemento de `a` a `b` |
| `ra` | Rota `a` hacia arriba (el primero pasa al final) |
| `rb` | Rota `b` hacia arriba |
| `rr` | `ra` y `rb` simultáneamente |
| `rra` | Rota `a` hacia abajo (el último pasa al inicio) |
| `rrb` | Rota `b` hacia abajo |
| `rrr` | `rra` y `rrb` simultáneamente |

### Algoritmo

El proyecto implementa dos estrategias según el tamaño del input:

- **2-5 elementos**: algoritmos hardcoded optimizados para cada caso.
- **6+ elementos**: **Radix Sort** con normalización de valores. Los valores se convierten a índices `0..n-1` y se ordenan bit a bit, con optimizaciones para saltar iteraciones innecesarias cuando la pila ya está ordenada o todos los bits de una pasada son iguales.

### Rendimiento

| Números | Operaciones | Límite 80% | Límite 100% |
|---|---|---|---|
| 100 | ~1084 | 1100 | 700 |
| 500 | ~6784 | 8500 | 5000 |

---

## Instrucciones

### Requisitos

- GCC
- Make
- (Opcional) Valgrind para comprobación de memoria
- (Opcional) `checker_linux` proporcionado por 42 para verificar la corrección

### Compilación

```bash
make        # compila el ejecutable push_swap
make clean  # elimina los archivos objeto
make fclean # elimina los archivos objeto y el ejecutable
make re     # recompila desde cero
```

### Uso

```bash
./push_swap 3 1 2 5 4
```

La salida será la lista de operaciones necesarias para ordenar la pila.

### Verificación con checker

```bash
ARG="3 1 2 5 4"
./push_swap $ARG | ./checker_linux $ARG
# Output: OK o KO
```

### Contar operaciones

```bash
ARG=$(shuf -i 1-1000 -n 100 | tr '\n' ' ')
./push_swap $ARG | wc -l
./push_swap $ARG | ./checker_linux $ARG
```

### Tests incluidos en el Makefile

```bash
make test3      # test con 3 números aleatorios
make test5      # test con 5 números aleatorios
make test100    # test con 100 números aleatorios
make test500    # test con 500 números aleatorios
make check5     # verifica corrección con 5 números
make check100   # verifica corrección con 100 números
make check500   # verifica corrección con 500 números
make checkall   # ejecuta check5, check100 y check500
make ops100     # muestra operaciones y resultado con 100 números
make ops500     # muestra operaciones y resultado con 500 números
make vtotal     # tests de Valgrind (leaks, letras, espacios, mixto)
```

---

## Recursos

### Documentación y referencias

- [Radix Sort - Wikipedia](https://en.wikipedia.org/wiki/Radix_sort) — Explicación del algoritmo de ordenación por base utilizado para los casos grandes.
- [Push Swap - The least amount of moves with two stacks](https://medium.com/nerd-for-tech/push-swap-tutorial-fa746e6aba1e) — Artículo que explica distintos enfoques para resolver push_swap.
- [Visualizer de push_swap](https://github.com/o-reo/push_swap_visualizer) — Herramienta visual para depurar las operaciones generadas.
- [Turkish Sort explicado](https://medium.com/@jamierobertdawson/push-swap-the-least-amount-of-moves-with-two-stacks-d1e76a71789a) — Alternativa al radix sort para conseguir mejor rendimiento.

### Uso de IA

Durante el desarrollo de este proyecto se utilizó **Claude (Anthropic)** como herramienta de apoyo en las siguientes tareas:

- **Depuración**: identificación de bugs en `normalize_stack` (corrupción de valores al modificar la lista durante la comparación) y en `is_valid_number` (dead code en el segundo bucle).
- **Revisión de código**: análisis de gestión de memoria en `parse_string` y validación de que los `free` eran correctos antes y después de errores.
- **Makefile**: creación de reglas de test con Valgrind, checker y conteo de operaciones.
- **Orientación algorítmica**: explicación de las limitaciones del radix sort y comparación con el Turkish sort para alcanzar el 100% de la nota.

La implementación, las decisiones de diseño y la escritura del código fueron realizadas por el autor del proyecto.
