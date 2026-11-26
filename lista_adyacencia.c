#include <stdio.h>
#include <stdlib.h>
#include "lista_adyacencia.h"

/**
 * Construye la lista de adyacencia a partir de la matriz de la red. O(N^2).
 * @return 0 OK, -1 parámetros inválidos o sin memoria (en ese caso no queda nada reservado).
 */
int construirListaAdyacencia(const Red *red, ListaAdyacencia *lista) {
    if (red == NULL || lista == NULL) return -1;
    lista->numNodos = red->numRouters;
    lista->numAristas = 0;
    for (int i = 0; i < MAX_ROUTERS; i++) lista->ady[i] = NULL;

    for (int i = 0; i < red->numRouters; i++) {
        /* se recorre j de mayor a menor para que la lista quede ordenada al insertar al frente */
        for (int j = red->numRouters - 1; j >= 0; j--) {
            if (i == j || red->matriz[i][j] == INF) continue;
            Arista *a = malloc(sizeof(*a));
            if (a == NULL) { liberarListaAdyacencia(lista); return -1; }
            a->destino = j;
            a->costo = red->matriz[i][j];
            a->sig = lista->ady[i];
            lista->ady[i] = a;
            lista->numAristas++;
        }
    }
    return 0;
}

/** Imprime cada router con sus vecinos y costos. */
void mostrarListaAdyacencia(const Red *red, const ListaAdyacencia *lista) {
    if (red == NULL || lista == NULL) return;
    for (int i = 0; i < lista->numNodos; i++) {
        printf("%-6s:", red->nombres[i]);
        for (const Arista *a = lista->ady[i]; a != NULL; a = a->sig)
            printf(" -> %s(%d)", red->nombres[a->destino], a->costo);
        printf("\n");
    }
}

/** Libera todos los nodos de la lista. Se puede llamar más de una vez. */
void liberarListaAdyacencia(ListaAdyacencia *lista) {
    if (lista == NULL) return;
    for (int i = 0; i < MAX_ROUTERS; i++) {
        Arista *a = lista->ady[i];
        while (a != NULL) {
            Arista *sig = a->sig;
            free(a);
            a = sig;
        }
        lista->ady[i] = NULL;
    }
    lista->numNodos = 0;
    lista->numAristas = 0;
}
