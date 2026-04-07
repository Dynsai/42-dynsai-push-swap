*Este proyecto ha sido creado como parte del currículo de 42 por parenas-.*

# Push Swap

Un programa que ordena una pila de números enteros usando operaciones limitadas y el mínimo número de movimientos.

## Descripción

**Push Swap** es un problema de optimización que requiere ordenar números enteros en una pila (`a`) usando una pila auxiliar (`b`). El programa genera la secuencia de operaciones necesarias para ordenar la pila de forma eficiente.

### Objetivo
Ordenar cualquier lista de números enteros en orden ascendente usando solo dos pilas y once operaciones definidas, minimizando el número total de movimientos.

### Características
- **Validación robusta**: Detecta duplicados, números fuera de rango y entrada inválida
- **Algoritmos adaptativos**: Usa diferentes estrategias según el tamaño del input
- **Eficiente en memoria**: Implementación con lista doblemente enlazada
- **Cumple estándares 42**: Sin memory leaks, norma completa
- **Rendimiento optimizado**: Alcanza los conteos de operaciones objetivo para listas de 100 y 500 elementos

## Operaciones Permitidas

| Operación | Descripción |
|---|---|
| `sa` | Intercambia los dos primeros elementos de la pila `a` |
| `sb` | Intercambia los dos primeros elementos de la pila `b` |
| `ss` | Ejecuta `sa` y `sb` simultáneamente |
| `pa` | Mueve el primer elemento de `b` al inicio de `a` |
| `pb` | Mueve el primer elemento de `a` al inicio de `b` |
| `ra` | Rota la pila `a` hacia arriba (el primero va al final) |
| `rb` | Rota la pila `b` hacia arriba |
| `rr` | Ejecuta `ra` y `rb` simultáneamente |
| `rra` | Rota la pila `a` hacia abajo (el último va al inicio) |
| `rrb` | Rota la pila `b` hacia abajo |
| `rrr` | Ejecuta `rra` y `rrb` simultáneamente |

## Algoritmo

El programa implementa una estrategia adaptativa basada en el tamaño del input:

- **2 elementos**: Comparación simple e intercambio condicional
- **3 elementos**: Análisis de los 6 órdenes posibles con movimientos mínimos
- **4-5 elementos**: Aislar el mínimo, ordenar recursivamente, reinsertar el mínimo
- **6+ elementos**: **Radix Sort** con normalización de valores

### Implementación de Radix Sort (6+ elementos)

1. Normaliza todos los valores a índices [0, n)
2. Ordena por bits del menos significativo al más significativo
3. Optimizaciones:
   - Salta iteración si la pila ya está ordenada
   - Detecta cuando todos los bits en una pasada son idénticos

### Análisis de Complejidad

- **Tiempo**: O(k×n) con radix sort, donde k es el número de bits
- **Espacio**: O(n) para las dos pilas

### Rendimiento Esperado

| Tamaño | Operaciones | Objetivo (80%) |
|---|---|---|
| 100 números | ~1000-1100 | <1100 |
| 500 números | ~6500-7000 | <8500 |

## Instrucciones

### Requisitos

- Compilador GCC
- Make
- `checker_linux` (proporcionado para proyectos 42) para verificar corrección
- Valgrind (opcional, para análisis de memoria)

### Compilación

```bash
make              # Compila el ejecutable push_swap
make clean        # Elimina archivos objeto
make fclean       # Elimina todos los archivos generados
make re           # Limpia y recompila desde cero
```

### Ejecución

**Uso básico:**
```bash
./push_swap 3 1 2 5 4
```

Salida:
```
pb
ra
pa
sa
```

**Con números aleatorios:**
```bash
ARG=$(seq -99999 99999 | shuf -n 100 | xargs)
./push_swap $ARG
```

**Verificar corrección:**
```bash
ARG="3 1 2 5 4"
./push_swap $ARG | ./checker_linux $ARG
# Salida: OK ✓ o KO ✗
```

**Contar número de operaciones:**
```bash
ARG="3 1 2 5 4"
./push_swap $ARG | wc -l
```

### Testing

Objetivos de test disponibles en Makefile (para verificar y analizar):

| Comando | Descripción |
|---|---|
| `make t100` | Test con 100 números aleatorios |
| `make t500` | Test con 500 números aleatorios |
| `make tx NUM=N` | Test con N números aleatorios |
| `make txn ARGSTR="3 2 1"` | Test con argumentos específicos |
| `make c100` | Verificación con 100 números usando checker_linux |
| `make c500` | Verificación con 500 números usando checker_linux |
| `make cx NUM=N` | Verificación con N números |
| `make v100` | Análisis de memoria (Valgrind) con 100 números |
| `make v500` | Análisis de memoria (Valgrind) con 500 números |
| `make vx NUM=N` | Análisis de memoria con N números |
| `make vletters` | Test de entrada inválida (letras) con Valgrind |
| `make vspaces` | Test de entrada inválida (espacios) con Valgrind |
| `make vnmixed` | Test con entrada mixta con Valgrind |

**Ejemplos de uso:**
```bash
make t100              # Test con 100 números
make c100              # Verificación de corrección con 100 números
make v100              # Análisis de memoria con 100 números
make tx NUM=50         # Test con 50 números
make txn ARGSTR="3 1 2"  # Test con argumentos específicos
```

### Manejo de Errores

El programa imprime `Error` para entrada inválida y termina con código de salida 1:

- **Entrada no numérica**: `./push_swap 3 abc 2` → Error
- **Valores duplicados**: `./push_swap 1 2 1 3` → Error
- **Fuera de rango**: Números fuera del rango de `int` (INT_MIN a INT_MAX) → Error
- **Espacios vacíos**: `./push_swap "   "` → Error


## Estructura del Proyecto

```
.
├── src/
│   ├── push_swap_main.c          # Punto de entrada del programa
│   ├── parse_input.c             # Parsing y validación de entrada
│   ├── sort_types.c              # Algoritmos para 2-5 elementos
│   ├── sort_operations.c         # Operaciones de pila (swap/rotate/push)
│   ├── radix_sort.c              # Radix sort para 6+ elementos
│   ├── normalize.c               # Normalización de valores
│   ├── push_swap_utils1.c        # Funciones auxiliares
│   ├── push_swap_utils2.c        # Utilidades adicionales
│   ├── push_swap_list_utils1.c   # Operaciones de lista (añadir/crear)
│   ├── push_swap_list_utils2.c   # Operaciones de lista (liberar/verificar)
│   └── ft_split.c                # Utilidad para dividir strings
├── include/
│   └── push_swap.h               # Header del proyecto con definiciones de tipos
├── Makefile                      # Sistema de compilación
└── checker_linux                 # Herramienta de verificación proporcionada
```

## Notas de Implementación

- **Lista doblemente enlazada**: Cada nodo tiene punteros `prev` y `next` para operaciones bidireccionales eficientes
- **Sin librerías externas**: Todo implementado desde cero siguiendo estándares 42
- **Memory safe**: Valgrind clean sin memory leaks
- **Compilación estricta**: Se fuerzan las banderas `-Wall -Wextra -Werror`

## Recursos

### Documentación y Referencias

- [Radix Sort - Wikipedia](https://en.wikipedia.org/wiki/Radix_sort) — Explicación completa del algoritmo radix sort usado para inputs grandes
- [Guía de Algoritmo Push Swap](https://medium.com/nerd-for-tech/push-swap-tutorial-fa746e6aba1e) — Tutorial cubriendo diferentes enfoques para resolver push_swap
- [Visualizador de Algoritmos de Ordenamiento](https://www.toptal.com/developers/sorting-visualizer) — Herramienta interactiva para entender algoritmos de ordenamiento visualmente
- [Especificación oficial de Push Swap](https://github.com/42School/push_swap) — Especificación de proyecto oficial de 42 School

## Troubleshooting

### El programa no compila
```bash
make fclean        # Limpia completamente
make               # Recompila desde cero
```

### Error de "checker_linux no encontrado"
```bash
ls -la checker_linux    # Verifica que existe
chmod +x checker_linux  # Dale permisos de ejecución
```

### Valgrind no está instalado
En sistemas Debian/Ubuntu:
```bash
sudo apt-get install valgrind
```

En macOS (Homebrew):
```bash
brew install valgrind
```

### El programa cuenta demasiadas operaciones
- Verifica que `make c100` o `make c500` siga devolviendo "OK"
- Comprueba el output con `make t100 | tail -1` para ver exactamente cuántas operaciones usa
- Para 100 elementos: objetivo < 1100 operaciones
- Para 500 elementos: objetivo < 8500 operaciones

### Memory leaks detectado
Ejecuta un test con Valgrind:
```bash
make v100          # Analiza memoria con 100 números
```

Verifica que liberes correctamente la lista con `ft_lstclear()` o similar.

## Declaración de Uso de IA

Este proyecto utilizó **Claude (Anthropic)** como herramienta de apoyo en desarrollo para:

- **Optimización de código**: Asistencia en depuración y refactorización de algoritmos
- **Corrección de bugs**: Análisis de corrupción de memoria y depuración de operaciones de lista enlazada
- **Documentación**: Estructura del README y guía de troubleshooting

**Implementación core** (diseño de algoritmo, arquitectura de código y todos los archivos fuente C) fue completado por el autor. IA se utilizó como herramienta de consulta para desafíos técnicos específicos.


