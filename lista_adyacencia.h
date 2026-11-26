#ifndef LISTA_ADYACENCIA_H
#define LISTA_ADYACENCIA_H

#include "grafo.h"

/* Extra: representación de la red como lista de adyacencia (memoria dinámica).
 * Cada router tiene una lista enlazada con sus vecinos directos. */
typedef struct Arista {
    int destino;
    int costo;
    struct Arista *sig;
} Arista;

typedef struct {
    int     numNodos;
    int     numAristas;            /* aristas dirigidas (2 por enlace) */
    Arista *ady[MAX_ROUTERS];
} ListaAdyacencia;

int  construirListaAdyacencia(const Red *red, ListaAdyacencia *lista);
void mostrarListaAdyacencia(const Red *red, const ListaAdyacencia *lista);
void liberarListaAdyacencia(ListaAdyacencia *lista);

#endif /* LISTA_ADYACENCIA_H */
