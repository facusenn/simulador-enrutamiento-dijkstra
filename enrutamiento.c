#include <stdio.h>
#include "enrutamiento.h"

/**
 * Construye la tabla de rutas desde 'origen' usando el resultado de dijkstra().
 * Next hop: se retrocede por los predecesores desde el destino hasta el nodo
 * cuyo predecesor es el origen. Inalcanzable: costo INF, siguienteSalto -1.
 * Para el propio origen: costo 0, siguienteSalto = origen.
 * @return 0 OK, -1 parámetros inválidos.
 */
int construirTablaRutas(const Red *red, int origen,
                        const ResultadoDijkstra *res,
                        EntradaRuta *tabla) {
    if (red == NULL || res == NULL || tabla == NULL) return -1;
    if (origen < 0 || origen >= red->numRouters) return -1;

    for (int d = 0; d < red->numRouters; d++) {
        tabla[d].destino = d;
        tabla[d].costo = res->distancia[d];
        tabla[d].siguienteSalto = -1;

        if (d == origen) { tabla[d].siguienteSalto = origen; continue; }
        if (res->distancia[d] == INF) continue;

        int actual = d;
        /* el límite de pasos evita un bucle infinito si 'res' fuera inconsistente */
        for (int pasos = 0; pasos < red->numRouters && actual != -1; pasos++) {
            if (res->predecesor[actual] == origen) { tabla[d].siguienteSalto = actual; break; }
            actual = res->predecesor[actual];
        }
    }
    return 0;
}

/** Imprime la tabla de rutas formateada. */
void mostrarTablaRutas(const Red *red, const EntradaRuta *tabla) {
    if (red == NULL || tabla == NULL) return;
    printf("%-10s %-8s %-10s\n", "Destino", "Costo", "Next Hop");
    printf("-----------------------------\n");
    for (int d = 0; d < red->numRouters; d++) {
        if (tabla[d].costo == 0) continue; /* el propio origen */
        if (tabla[d].siguienteSalto == -1)
            printf("%-10s %-8s %-10s\n", red->nombres[d], "-", "Sin ruta");
        else
            printf("%-10s %-8d %-10s\n", red->nombres[d], tabla[d].costo,
                   red->nombres[tabla[d].siguienteSalto]);
    }
}

/**
 * Muestra la ruta completa origen -> destino (reconstruida desde los
 * predecesores e invertida) y su costo.
 * @return 0 si hay ruta, -1 si no hay ruta o parámetros inválidos.
 */
int simularEnvioPaquete(const Red *red, int origen, int destino,
                        const ResultadoDijkstra *res) {
    if (red == NULL || res == NULL) return -1;
    if (origen < 0 || origen >= red->numRouters ||
        destino < 0 || destino >= red->numRouters) return -1;
    if (res->distancia[origen] != 0) return -1; /* res no corresponde a este origen */

    if (res->distancia[destino] == INF) {
        printf("Sin ruta de %s a %s.\n", red->nombres[origen], red->nombres[destino]);
        return -1;
    }

    int camino[MAX_ROUTERS], largo = 0;
    for (int v = destino; v != -1 && largo < red->numRouters; v = res->predecesor[v])
        camino[largo++] = v;
    if (camino[largo - 1] != origen) return -1; /* predecesores inconsistentes */

    printf("Paquete %s -> %s: ", red->nombres[origen], red->nombres[destino]);
    for (int k = largo - 1; k >= 0; k--)
        printf("%s%s", red->nombres[camino[k]], k > 0 ? " -> " : "");
    printf("  (costo total %d, %d saltos)\n", res->distancia[destino], largo - 1);
    return 0;
}
