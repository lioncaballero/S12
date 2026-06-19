#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "inventario.h"

/* Capacidad inicial del arreglo dinamico de vehiculos. */
#define CAPACIDAD_INICIAL 10

/* ------------------------------------------------------------------
 * inicializarInventario
 * Reserva el primer bloque de memoria para el arreglo de vehiculos.
 * "inventario" es un PUNTERO A PUNTERO: la funcion recibe la direccion
 * de la variable puntero que vive en main(), y al hacer
 * "*inventario = malloc(...)" esta modificando esa variable original,
 * no una copia local. Por eso el cambio persiste fuera de la funcion.
 * ------------------------------------------------------------------ */
void inicializarInventario(Vehiculo **inventario, int *cantidad, int *capacidad) {
    *capacidad = CAPACIDAD_INICIAL;
    *cantidad = 0;
    *inventario = (Vehiculo *) malloc((size_t)(*capacidad) * sizeof(Vehiculo));
    if (*inventario == NULL) {
        printf("Error critico: no se pudo reservar memoria para el inventario.\n");
        exit(1);
    }
}

void liberarInventario(Vehiculo **inventario) {
    free(*inventario);
    *inventario = NULL;
}

/* Compara cadenas sin distinguir mayusculas/minusculas, caracter por
 * caracter, usando tolower(). Devuelve 1 si son iguales, 0 si no. */
int cadenasIgualesSinMayus(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        char ca = (char) tolower((unsigned char) *a);
        char cb = (char) tolower((unsigned char) *b);
        if (ca != cb) {
            return 0;
        }
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

/* Funcion auxiliar interna (static = solo visible en este archivo):
 * verifica si el arreglo esta lleno y, de ser asi, duplica su
 * capacidad con realloc, conservando todos los datos ya almacenados. */
static void asegurarCapacidadInventario(Vehiculo **inventario, int *cantidad, int *capacidad) {
    if (*cantidad >= *capacidad) {
        int nuevaCapacidad = (*capacidad) * 2;
        Vehiculo *temp = (Vehiculo *) realloc(*inventario, (size_t) nuevaCapacidad * sizeof(Vehiculo));
        if (temp == NULL) {
            printf("Error critico: no se pudo ampliar la memoria del inventario.\n");
            exit(1);
        }
        *inventario = temp;
        *capacidad = nuevaCapacidad;
    }
}

void agregarVehiculo(Vehiculo **inventario, int *cantidad, int *capacidad,
                      const char *marca, const char *modelo, const char *tipo,
                      const char *estado, float precio, int disponible) {
    asegurarCapacidadInventario(inventario, cantidad, capacidad);

    /* Puntero directo a la posicion donde se insertara el nuevo
     * vehiculo dentro del arreglo. Escribir a traves de "v->campo"
     * modifica directamente la memoria del arreglo dinamico. */
    Vehiculo *v = &(*inventario)[*cantidad];

    v->id = generarNuevoId(*inventario, *cantidad);

    strncpy(v->marca, marca, MAX_CADENA - 1);   v->marca[MAX_CADENA - 1] = '\0';
    strncpy(v->modelo, modelo, MAX_CADENA - 1); v->modelo[MAX_CADENA - 1] = '\0';
    strncpy(v->tipo, tipo, MAX_CADENA - 1);     v->tipo[MAX_CADENA - 1] = '\0';
    strncpy(v->estado, estado, MAX_CADENA - 1); v->estado[MAX_CADENA - 1] = '\0';
    v->precio = precio;
    v->disponible = disponible;

    (*cantidad)++;
}

void listarInventario(const Vehiculo *inventario, int cantidad) {
    if (cantidad == 0) {
        printf("\nEl inventario esta vacio.\n");
        return;
    }
    printf("\n%-4s %-12s %-14s %-12s %-8s %-12s %-10s\n",
           "ID", "Marca", "Modelo", "Tipo", "Estado", "Precio", "Disponible");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < cantidad; i++) {
        const Vehiculo *v = &inventario[i];
        printf("%-4d %-12s %-14s %-12s %-8s $%-11.2f %-10s\n",
               v->id, v->marca, v->modelo, v->tipo, v->estado, v->precio,
               v->disponible ? "Si" : "No (vendido)");
    }
}

void listarInventarioDisponible(const Vehiculo *inventario, int cantidad) {
    int encontrados = 0;
    printf("\n%-4s %-12s %-14s %-12s %-8s %-12s\n",
           "ID", "Marca", "Modelo", "Tipo", "Estado", "Precio");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < cantidad; i++) {
        if (inventario[i].disponible) {
            const Vehiculo *v = &inventario[i];
            printf("%-4d %-12s %-14s %-12s %-8s $%-11.2f\n",
                   v->id, v->marca, v->modelo, v->tipo, v->estado, v->precio);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("No hay vehiculos disponibles actualmente.\n");
    }
}

int buscarPorId(const Vehiculo *inventario, int cantidad, int id) {
    for (int i = 0; i < cantidad; i++) {
        if (inventario[i].id == id) {
            return i;
        }
    }
    return -1;
}

int buscarMulticriterio(const Vehiculo *inventario, int cantidad,
                         const char *tipo, const char *estado, const char *marca,
                         float presupuestoMax, int *resultados, int maxResultados) {
    int total = 0;
    for (int i = 0; i < cantidad && total < maxResultados; i++) {
        const Vehiculo *v = &inventario[i];

        /* Solo interesa lo que aun puede venderse. */
        if (!v->disponible) {
            continue;
        }
        /* Cadena vacia ("") en el criterio significa "cualquiera": no filtra por ese campo. */
        if (tipo != NULL && tipo[0] != '\0' && !cadenasIgualesSinMayus(v->tipo, tipo)) {
            continue;
        }
        if (estado != NULL && estado[0] != '\0' && !cadenasIgualesSinMayus(v->estado, estado)) {
            continue;
        }
        if (marca != NULL && marca[0] != '\0' && !cadenasIgualesSinMayus(v->marca, marca)) {
            continue;
        }
        if (presupuestoMax > 0.0f && v->precio > presupuestoMax) {
            continue;
        }

        resultados[total] = i; /* Guardamos el INDICE, no el ID */
        total++;
    }
    return total;
}

int generarNuevoId(const Vehiculo *inventario, int cantidad) {
    int maxId = 0;
    for (int i = 0; i < cantidad; i++) {
        if (inventario[i].id > maxId) {
            maxId = inventario[i].id;
        }
    }
    return maxId + 1;
}

void actualizarDisponibilidad(Vehiculo *inventario, int cantidad, int id, int disponible) {
    int idx = buscarPorId(inventario, cantidad, id);
    if (idx != -1) {
        inventario[idx].disponible = disponible;
    }
}
