#include <stdio.h>
#include <string.h>
#include "grafo.h"

/** Devuelve 1 si idx es un índice de router válido en la red. */
static int indiceValido(const Red *red, int idx) {
    return red != NULL && idx >= 0 && idx < red->numRouters;
}

/**
 * Inicializa la red con n routers sin enlaces (INF fuera de la diagonal, 0 en ella)
 * y nombres por defecto R1..Rn. n = 0 es válido (red vacía).
 * @return 0 si OK, -1 si parámetros inválidos.
 */
int inicializarRed(Red *red, int n) {
    if (red == NULL || n < 0 || n > MAX_ROUTERS) return -1;
    memset(red, 0, sizeof(*red));
    red->numRouters = n;
    for (int i = 0; i < MAX_ROUTERS; i++) {
        for (int j = 0; j < MAX_ROUTERS; j++)
            red->matriz[i][j] = (i == j) ? 0 : INF;
        snprintf(red->nombres[i], MAX_NOMBRE, "R%d", i + 1);
    }
    return 0;
}

/** Asigna un nombre legible al router idx. @return 0 OK, -1 error. */
int setNombreRouter(Red *red, int idx, const char *nombre) {
    if (!indiceValido(red, idx) || nombre == NULL || nombre[0] == '\0') return -1;
    snprintf(red->nombres[idx], MAX_NOMBRE, "%s", nombre);
    return 0;
}

/**
 * Agrega un enlace bidireccional i<->j con el costo dado.
 * Rechaza índices inválidos, i == j, costo <= 0 o >= INF y enlaces duplicados.
 * @return 0 OK, -1 error.
 */
int agregarEnlace(Red *red, int i, int j, int costo) {
    if (!indiceValido(red, i) || !indiceValido(red, j) || i == j) return -1;
    if (costo <= 0 || costo >= INF) return -1;
    if (red->matriz[i][j] != INF) return -1;
    red->matriz[i][j] = costo;
    red->matriz[j][i] = costo;
    return 0;
}

/** Elimina el enlace i<->j. @return 0 OK, -1 si no existe o índices inválidos. */
int eliminarEnlace(Red *red, int i, int j) {
    if (!indiceValido(red, i) || !indiceValido(red, j) || i == j) return -1;
    if (red->matriz[i][j] == INF) return -1;
    red->matriz[i][j] = INF;
    red->matriz[j][i] = INF;
    return 0;
}

/**
 * Carga la topología desde un archivo con el formato:
 *   # comentario
 *   ROUTERS n          (debe aparecer antes que NOMBRE/ENLACE)
 *   NOMBRE idx nombre
 *   ENLACE i j costo
 * Se carga sobre una copia: si hay un error, la red original no se modifica.
 * @return 0 OK, -1 error (se informa la línea).
 */
int cargarTopologiaDesdeArchivo(Red *red, const char *ruta) {
    if (red == NULL || ruta == NULL) return -1;
    FILE *f = fopen(ruta, "r");
    if (f == NULL) {
        perror("Error al abrir el archivo");
        return -1;
    }

    Red tmp;
    int hayRouters = 0, nroLinea = 0, error = 0;
    char linea[MAX_LINEA];

    while (!error && fgets(linea, sizeof(linea), f) != NULL) {
        nroLinea++;
        char cmd[16], nombre[MAX_NOMBRE];
        int a, b, c;

        if (sscanf(linea, "%15s", cmd) != 1 || cmd[0] == '#') continue; /* vacía o comentario */

        if (strcmp(cmd, "ROUTERS") == 0) {
            error = hayRouters || sscanf(linea, "%*s %d", &a) != 1 || inicializarRed(&tmp, a) != 0;
            hayRouters = 1;
        } else if (!hayRouters) {
            error = 1;
        } else if (strcmp(cmd, "NOMBRE") == 0) {
            error = sscanf(linea, "%*s %d %31s", &a, nombre) != 2 || setNombreRouter(&tmp, a, nombre) != 0;
        } else if (strcmp(cmd, "ENLACE") == 0) {
            error = sscanf(linea, "%*s %d %d %d", &a, &b, &c) != 3 || agregarEnlace(&tmp, a, b, c) != 0;
        } else {
            error = 1;
        }
    }
    fclose(f);

    if (error) {
        fprintf(stderr, "Error de formato en la linea %d de '%s'.\n", nroLinea, ruta);
        return -1;
    }
    if (!hayRouters) {
        fprintf(stderr, "El archivo no define ROUTERS.\n");
        return -1;
    }
    *red = tmp;
    return 0;
}

/** Carga la topología de ejemplo del enunciado (5 routers). @return 0 OK. */
int cargarTopologiaEjemplo(Red *red) {
    if (inicializarRed(red, 5) != 0) return -1;
    agregarEnlace(red, 0, 1, 2);
    agregarEnlace(red, 0, 2, 5);
    agregarEnlace(red, 1, 2, 1);
    agregarEnlace(red, 1, 3, 4);
    agregarEnlace(red, 2, 3, 1);
    agregarEnlace(red, 3, 4, 3);
    return 0;
}

/** Imprime la matriz de adyacencia ('-' = sin enlace). */
void mostrarTopologia(const Red *red) {
    if (red == NULL || red->numRouters == 0) {
        printf("La red esta vacia. Cargue una topologia.\n");
        return;
    }
    printf("\n%-8s", "");
    for (int j = 0; j < red->numRouters; j++) printf("%8s", red->nombres[j]);
    printf("\n");
    for (int i = 0; i < red->numRouters; i++) {
        printf("%-8s", red->nombres[i]);
        for (int j = 0; j < red->numRouters; j++) {
            if (red->matriz[i][j] == INF) printf("%8s", "-");
            else printf("%8d", red->matriz[i][j]);
        }
        printf("\n");
    }
}

/** La red usa memoria estática: solo se deja vacía. */
void liberarRed(Red *red) {
    if (red != NULL) red->numRouters = 0;
}
