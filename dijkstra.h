#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "grafo.h"

typedef struct {
    int distancia[MAX_ROUTERS];
    int predecesor[MAX_ROUTERS];
    int visitado[MAX_ROUTERS];
} ResultadoDijkstra;

int dijkstra(const Red *red, int origen, ResultadoDijkstra *res);

/* Extra: Dijkstra con min-heap sobre lista de adyacencia, O((N + E) log N).
 * Mismo contrato y mismos resultados que dijkstra(). */
int dijkstraHeap(const Red *red, int origen, ResultadoDijkstra *res);

#endif /* DIJKSTRA_H */
