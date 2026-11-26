#include <stdlib.h>
#include "dijkstra.h"
#include "lista_adyacencia.h"

/* ---------- Min-heap binario de pares (distancia, nodo) ---------- */

typedef struct {
    int dist;
    int nodo;
} ElemHeap;

typedef struct {
    ElemHeap *datos;
    int tam;
    int capacidad;
} MinHeap;

/* Orden (dist, nodo): a igual distancia sale el índice menor, igual que la versión lineal,
 * así ambas versiones dan exactamente los mismos predecesores. */
static int menor(ElemHeap a, ElemHeap b) {
    return a.dist < b.dist || (a.dist == b.dist && a.nodo < b.nodo);
}

static void intercambiar(ElemHeap *a, ElemHeap *b) {
    ElemHeap t = *a; *a = *b; *b = t;
}

/** Inserta y hace "sift-up". O(log n). La capacidad se reserva de antemano. */
static void heapPush(MinHeap *h, int dist, int nodo) {
    int i = h->tam++;
    h->datos[i].dist = dist;
    h->datos[i].nodo = nodo;
    while (i > 0 && menor(h->datos[i], h->datos[(i - 1) / 2])) {
        intercambiar(&h->datos[i], &h->datos[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

/** Extrae el mínimo y hace "sift-down". O(log n). Requiere tam > 0. */
static ElemHeap heapPop(MinHeap *h) {
    ElemHeap min = h->datos[0];
    h->datos[0] = h->datos[--h->tam];
    int i = 0;
    for (;;) {
        int izq = 2 * i + 1, der = 2 * i + 2, m = i;
        if (izq < h->tam && menor(h->datos[izq], h->datos[m])) m = izq;
        if (der < h->tam && menor(h->datos[der], h->datos[m])) m = der;
        if (m == i) break;
        intercambiar(&h->datos[i], &h->datos[m]);
        i = m;
    }
    return min;
}

/**
 * Dijkstra con min-heap y lista de adyacencia: O((N + E) log N).
 * Usa "lazy deletion": en vez de decrease-key se inserta un par nuevo y los
 * pares viejos se descartan al salir si el nodo ya fue visitado. Por eso el
 * heap puede llegar a tener 1 + E elementos (E = aristas dirigidas).
 * @return 0 OK, -1 parámetros inválidos, peso negativo o sin memoria.
 */
int dijkstraHeap(const Red *red, int origen, ResultadoDijkstra *res) {
    if (red == NULL || res == NULL) return -1;
    if (origen < 0 || origen >= red->numRouters) return -1;

    ListaAdyacencia lista;
    if (construirListaAdyacencia(red, &lista) != 0) return -1;

    for (int i = 0; i < lista.numNodos; i++)
        for (const Arista *a = lista.ady[i]; a != NULL; a = a->sig)
            if (a->costo < 0) { liberarListaAdyacencia(&lista); return -1; }

    MinHeap h = { malloc(sizeof(ElemHeap) * (size_t)(lista.numAristas + 1)), 0, lista.numAristas + 1 };
    if (h.datos == NULL) { liberarListaAdyacencia(&lista); return -1; }

    for (int v = 0; v < MAX_ROUTERS; v++) {
        res->distancia[v] = INF;
        res->predecesor[v] = -1;
        res->visitado[v] = 0;
    }
    res->distancia[origen] = 0;
    heapPush(&h, 0, origen);

    while (h.tam > 0) {
        int u = heapPop(&h).nodo;
        if (res->visitado[u]) continue; /* par obsoleto */
        res->visitado[u] = 1;

        for (const Arista *a = lista.ady[u]; a != NULL; a = a->sig) {
            int v = a->destino;
            if (res->visitado[v]) continue;
            if (res->distancia[u] + a->costo < res->distancia[v]) {
                res->distancia[v] = res->distancia[u] + a->costo;
                res->predecesor[v] = u;
                heapPush(&h, res->distancia[v], v); /* cada arista dirigida empuja a lo sumo 1 vez */
            }
        }
    }

    free(h.datos);
    liberarListaAdyacencia(&lista);
    return 0;
}

/* ---------- Versión base: matriz + búsqueda lineal ---------- */

/**
 * Dijkstra con matriz de adyacencia y búsqueda lineal del mínimo: O(N^2).
 * Al terminar: distancia[v] = costo mínimo (INF si inalcanzable),
 * predecesor[v] = nodo anterior en el camino (-1 para el origen o inalcanzables).
 * @return 0 OK, -1 si parámetros inválidos o hay un peso negativo.
 */
int dijkstra(const Red *red, int origen, ResultadoDijkstra *res) {
    if (red == NULL || res == NULL) return -1;
    if (origen < 0 || origen >= red->numRouters) return -1;

    int n = red->numRouters;

    /* Dijkstra no admite pesos negativos */
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (red->matriz[i][j] < 0) return -1;

    for (int v = 0; v < MAX_ROUTERS; v++) {
        res->distancia[v] = INF;
        res->predecesor[v] = -1;
        res->visitado[v] = 0;
    }
    res->distancia[origen] = 0;

    for (int iter = 0; iter < n; iter++) {
        /* Seleccionar el no visitado con menor distancia */
        int u = -1;
        for (int v = 0; v < n; v++)
            if (!res->visitado[v] && res->distancia[v] != INF &&
                (u == -1 || res->distancia[v] < res->distancia[u]))
                u = v;
        if (u == -1) break; /* no quedan nodos alcanzables */

        res->visitado[u] = 1;

        /* Relajar aristas salientes de u */
        for (int v = 0; v < n; v++) {
            int w = red->matriz[u][v];
            if (res->visitado[v] || w == INF || v == u) continue;
            if (res->distancia[u] + w < res->distancia[v]) {
                res->distancia[v] = res->distancia[u] + w;
                res->predecesor[v] = u;
            }
        }
    }
    return 0;
}
