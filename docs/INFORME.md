# Informe — Algoritmo de Dijkstra para enrutamiento en una red simulada

**Materia:** Taller de Programación II · **Autor:** Facundo Senn

## 1. Decisiones de diseño

- **Representación base: matriz de adyacencia** (`Red`, memoria estática,
  `MAX_ROUTERS = 20`). Para una red tan chica es la opción más simple: consultar
  un enlace cuesta O(1), y como no hay `malloc` no puede haber leaks en el
  núcleo del programa. `INF` (999999) indica que no hay enlace directo.
- **Validación en el lugar donde entran los datos.** `agregarEnlace()` rechaza
  índices fuera de rango, `i == j`, costo ≤ 0, costo ≥ INF y enlaces duplicados.
  Limitar el costo por debajo de INF evita que la suma `distancia[u] + w`
  confunda un camino real con "sin enlace". Como cada costo es menor que INF y
  hay como mucho 19 saltos, la suma entra holgada en un `int`.
- **Carga de archivo atómica.** El archivo se lee sobre una `Red` temporal y
  recién se copia a la red real si **todas** las líneas son válidas. Si falla,
  la topología anterior queda intacta y el error indica el número de línea.
- **Next hop.** Desde el destino se retrocede por `predecesor[]` hasta el
  nodo cuyo predecesor es el origen. El recorrido tiene un tope de N pasos, así
  que un resultado inconsistente no puede dejar el programa en un bucle infinito.
- **Simulación del paquete.** Se reconstruye el camino a partir de los
  predecesores y se imprime al revés. Devuelve -1 ("Sin ruta") si el destino es
  inalcanzable o si el resultado de Dijkstra no corresponde a ese origen.
- **Desempate determinístico.** Cuando dos nodos tienen la misma distancia se
  elige el de menor índice, tanto en la versión lineal como en la del heap.
  Por eso las dos versiones devuelven exactamente los mismos predecesores, y
  eso se puede comprobar en los tests.

### Extras

- **Lista de adyacencia** (`lista_adyacencia.c`): un arreglo de listas
  enlazadas creadas con `malloc`. Se construye desde la matriz y
  `liberarListaAdyacencia()` libera todo; valgrind no reporta leaks.
- **Min-heap** (`dijkstraHeap`): heap binario de pares (distancia, nodo) con
  *lazy deletion*. En lugar de usar *decrease-key*, se inserta un par nuevo y
  los pares viejos se descartan al sacarlos si el nodo ya estaba visitado. Cada
  arista dirigida se relaja una sola vez, así que el heap nunca supera E + 1
  elementos y se reserva de una sola vez.
- **Topología dinámica:** opciones 3 (agregar) y 8 (eliminar enlace) del menú.

## 2. Complejidad temporal

N = routers, E = enlaces.

| Operación | Complejidad |
|---|---|
| `inicializarRed` | O(MAX²) = O(1) acotado (recorre la matriz fija) |
| `agregarEnlace`, `eliminarEnlace`, `setNombreRouter` | O(1) |
| `cargarTopologiaDesdeArchivo` | O(L) con L = líneas del archivo |
| `mostrarTopologia` | O(N²) |
| `dijkstra` (matriz + búsqueda lineal) | **O(N²)** |
| `dijkstraHeap` (heap + lista) | **O((N + E) log N)**; + O(N²) de `construirListaAdyacencia` |
| `construirTablaRutas` | O(N²) en el peor caso (N destinos × camino de hasta N) |
| `simularEnvioPaquete` | O(N) |
| `liberarRed` / `liberarListaAdyacencia` | O(1) / O(N + E) |

Con N ≤ 20 las dos versiones de Dijkstra son instantáneas. El heap solo
conviene en redes grandes y poco densas (E ≪ N²).

## 3. Dificultades encontradas y cómo se resolvieron

1. **Test de simetría de la cátedra mal planteado.** El caso
   "R1->R3 == R3->R1" comparaba `a.distancia[2]` (R1→R3 = 7) con
   `b.distancia[2]`, pero `b` era Dijkstra desde **R4** (R4→R3 = 2), así que
   fallaba aunque el algoritmo estuviera bien. Se corrigió corriendo Dijkstra
   desde R3 y comparando con `c.distancia[0]`.
2. **Flags de compilación.** El Makefile de ejemplo usaba `-std=c99` sin
   `-Werror`, distinto de lo que exige el enunciado. Se cambió a
   `-std=c11 -Wall -Wextra -Werror -g -O0`.
3. **`make valgrind` se colgaba.** El target ejecutaba el menú interactivo,
   que se quedaba esperando entrada. Ahora corre `--test`.
4. **Bucle infinito en el menú con EOF.** En el `main.c` original, si `scanf`
   devolvía EOF (Ctrl+D o entrada redirigida) el `continue` repetía el ciclo
   para siempre y `opcion` quedaba sin inicializar. Se corta el ciclo ante EOF
   y `opcion` se inicializa en -1.
5. **Verificar que el heap es correcto.** Con unos pocos casos a mano no
   alcanzaba. Se agregó un test que genera 200 redes pseudoaleatorias (semilla
   fija, así es reproducible) y compara distancias y predecesores de ambas
   versiones desde todos los orígenes.

## 4. Casos de prueba y resultados

`make test`: **64 pruebas, 0 fallos**. `make valgrind`: **0 errores, 0 bytes
perdidos**. Compila sin warnings con `-Werror`.

| Caso | Qué verifica | Resultado |
|---|---|---|
| 1. Red lineal | Distancias acumuladas y predecesores | PASS |
| 2. Múltiples caminos | Elige R1→R2→R3 (3) antes que R1→R3 (5); next hop R2 | PASS |
| 3. Red desconectada | Distancia INF, pred -1, simular → "Sin ruta" / -1 | PASS |
| 4. Origen = destino | Costo 0, ruta trivial | PASS |
| 5. Red con ciclo | Ruta simple sin bucles | PASS |
| 6. Nodo inexistente | Rechazo de parámetros inválidos sin colgarse | PASS |
| 7. Enunciado | Tabla desde R1: 2/3/4/7, next hop R2 | PASS |
| 8. Simetría | A→B = B→A (con el test corregido) | PASS |
| 9. Eliminación de enlace | R1→R3 pasa de 2 a 10; eliminar dos veces → -1 | PASS |
| Propia 1: un solo router | Dijkstra trivial; enlace fuera de rango → -1 | PASS |
| Propia 2: archivo | Archivo inexistente → -1; `topologia.txt` → R1→R5 = 7 | PASS |
| Extra: lista ady. | 12 aristas dirigidas, vecinos ordenados, liberación | PASS |
| Extra: min-heap | Validaciones; heap = matriz en 200 redes aleatorias | PASS |

## 5. Declaración de uso de IA

Se usó IA generativa (**Claude, de Anthropic, mediante Claude Code**) para
escribir la implementación (`grafo.c`, `dijkstra.c`, `enrutamiento.c`,
`lista_adyacencia.c/h`), los cambios en `main.c`, `tests.c` y el `Makefile`,
las pruebas propias, el README y un primer borrador de este informe.

**Cómo se verificó el código:** compilación con las flags exigidas; `make test`
(incluye los 9 casos obligatorios); `make valgrind` sin leaks ni accesos
inválidos; ejecución manual del menú (tabla del enunciado; al eliminar R2–R3, R1→R5 pasa a
R1→R2→R4→R5 con costo 9); y
comparación cruzada de las dos versiones de Dijkstra en 200 redes aleatorias.
