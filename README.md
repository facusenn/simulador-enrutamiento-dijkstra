# Simulador de enrutamiento OSPF — Algoritmo de Dijkstra

![build](https://github.com/facusenn/simulador-enrutamiento-dijkstra/actions/workflows/ci.yml/badge.svg)

**C11 · Grafos · Dijkstra (O(N²) y min-heap O((N+E) log N)) · 64 tests · valgrind sin leaks**

Trabajo práctico de Taller de Programación II (Analista Universitario en Sistemas). Simula una red de N routers
(hasta 20) con enlaces de distinto costo. Usa Dijkstra para calcular el árbol de
caminos mínimos (árbol SPF) desde un router, arma la tabla de enrutamiento
(costo + *next hop*) y simula el envío de paquetes mostrando la ruta completa.

## Requisitos

- `gcc` (C11) y `make`
- `valgrind` (opcional, para `make valgrind`)
- En Windows: compilar desde WSL o MSYS2.

## Compilar y ejecutar

```bash
make            # compila con -std=c11 -Wall -Wextra -Werror -g -O0
make run        # ejecuta el menú interactivo
make test       # corre la batería de pruebas (./simulador_rutas --test)
make valgrind   # corre las pruebas bajo valgrind --leak-check=full
make clean      # borra objetos y ejecutable
```

`make test` devuelve 0 solo si todas las pruebas pasan, así que sirve para CI.

## Menú

```
1. Cargar topologia desde archivo
2. Cargar topologia de ejemplo
3. Agregar enlace manualmente
4. Mostrar topologia actual
5. Calcular tabla de rutas desde un router
6. Simular envio de paquete
7. Ejecutar pruebas automaticas
8. Eliminar enlace (topologia dinamica)            <- extra
9. Tabla de rutas con min-heap + lista de adyacencia <- extra
0. Salir
```

Los routers se indican por índice (0 = R1, 1 = R2, …).

## Formato del archivo de topología

```
# Comentario
ROUTERS 5          # cantidad de routers; tiene que ir antes que el resto
NOMBRE 0 R1        # NOMBRE <indice> <nombre>
ENLACE 0 1 2       # ENLACE <i> <j> <costo>   (bidireccional, costo > 0)
```

Si una línea tiene un error (comando desconocido, índice fuera de rango,
costo ≤ 0, enlace duplicado), el programa informa el número de línea y **no
modifica** la topología que estaba cargada. Hay un ejemplo en `topologia.txt`.

## Estructura

| Archivo | Contenido |
|---|---|
| `grafo.c/h` | Red como matriz de adyacencia: alta/baja de enlaces, nombres, carga desde archivo, topología de ejemplo |
| `dijkstra.c/h` | `dijkstra()` (matriz, búsqueda lineal, O(N²)) y `dijkstraHeap()` (min-heap + lista, O((N+E) log N)) |
| `lista_adyacencia.c/h` | Extra: la red como listas enlazadas (memoria dinámica) |
| `enrutamiento.c/h` | Tabla de rutas con *next hop*, impresión y simulación del envío de paquetes |
| `tests.c/h` | 64 pruebas automáticas |
| `main.c` | Menú interactivo y modo `--test` |

## Extras implementados

- **Min-heap:** `dijkstraHeap()` usa un heap binario con *lazy deletion*.
- **Lista de adyacencia:** se arma con memoria dinámica a partir de la matriz.
  La usa `dijkstraHeap()` y se ve con la opción 9 del menú.
- **Topología dinámica:** con la opción 8 se eliminan enlaces y con la 3 se
  agregan; las rutas se recalculan en la siguiente consulta.
- **Makefile** con los targets `all`, `run`, `test`, `valgrind` y `clean`.

## Ejemplo

Topología del enunciado, tabla desde R1:

```
Destino    Costo    Next Hop
-----------------------------
R2         2        R2
R3         3        R2
R4         4        R2
R5         7        R2

Paquete R1 -> R5: R1 -> R2 -> R3 -> R4 -> R5  (costo total 7, 4 saltos)
```

## Documentación

En [`docs/INFORME.md`](docs/INFORME.md) están las decisiones de diseño, la
complejidad de cada operación, las dificultades encontradas y la tabla de casos
de prueba.

## Desarrollo asistido por IA

El código se desarrolló con asistencia de IA generativa (Claude Code) y se
verificó con compilación estricta (`-Werror`), 64 pruebas automáticas,
`valgrind` y una comparación cruzada de las dos versiones de Dijkstra sobre 200
redes aleatorias. El detalle está en la sección 5 del informe.
