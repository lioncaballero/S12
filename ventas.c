#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ventas.h"

#define CAPACIDAD_INICIAL 10

/* ================= CLIENTES ================= */

void inicializarClientes(Cliente **clientes, int *cantidad, int *capacidad) {
    *capacidad = CAPACIDAD_INICIAL;
    *cantidad = 0;
    *clientes = (Cliente *) malloc((size_t)(*capacidad) * sizeof(Cliente));
    if (*clientes == NULL) {
        printf("Error critico: no se pudo reservar memoria para clientes.\n");
        exit(1);
    }
}

void liberarClientes(Cliente **clientes) {
    free(*clientes);
    *clientes = NULL;
}

static void asegurarCapacidadClientes(Cliente **clientes, int *cantidad, int *capacidad) {
    if (*cantidad >= *capacidad) {
        int nuevaCapacidad = (*capacidad) * 2;
        Cliente *temp = (Cliente *) realloc(*clientes, (size_t) nuevaCapacidad * sizeof(Cliente));
        if (temp == NULL) {
            printf("Error critico: no se pudo ampliar la memoria de clientes.\n");
            exit(1);
        }
        *clientes = temp;
        *capacidad = nuevaCapacidad;
    }
}

int generarNuevoIdCliente(const Cliente *clientes, int cantidad) {
    int maxId = 0;
    for (int i = 0; i < cantidad; i++) {
        if (clientes[i].id > maxId) {
            maxId = clientes[i].id;
        }
    }
    return maxId + 1;
}

int buscarClientePorNombre(const Cliente *clientes, int cantidad, const char *nombre) {
    for (int i = 0; i < cantidad; i++) {
        if (strcmp(clientes[i].nombre, nombre) == 0) {
            return i;
        }
    }
    return -1;
}

int agregarCliente(Cliente **clientes, int *cantidad, int *capacidad, const char *nombre, int edad) {
    asegurarCapacidadClientes(clientes, cantidad, capacidad);

    Cliente *c = &(*clientes)[*cantidad];
    c->id = generarNuevoIdCliente(*clientes, *cantidad);
    strncpy(c->nombre, nombre, MAX_NOMBRE - 1);
    c->nombre[MAX_NOMBRE - 1] = '\0';
    c->edad = edad;

    (*cantidad)++;
    return c->id;
}

/* ================= VENTAS ================= */

void inicializarVentas(Venta **ventas, int *cantidad, int *capacidad) {
    *capacidad = CAPACIDAD_INICIAL;
    *cantidad = 0;
    *ventas = (Venta *) malloc((size_t)(*capacidad) * sizeof(Venta));
    if (*ventas == NULL) {
        printf("Error critico: no se pudo reservar memoria para ventas.\n");
        exit(1);
    }
}

void liberarVentas(Venta **ventas) {
    free(*ventas);
    *ventas = NULL;
}

static void asegurarCapacidadVentas(Venta **ventas, int *cantidad, int *capacidad) {
    if (*cantidad >= *capacidad) {
        int nuevaCapacidad = (*capacidad) * 2;
        Venta *temp = (Venta *) realloc(*ventas, (size_t) nuevaCapacidad * sizeof(Venta));
        if (temp == NULL) {
            printf("Error critico: no se pudo ampliar la memoria de ventas.\n");
            exit(1);
        }
        *ventas = temp;
        *capacidad = nuevaCapacidad;
    }
}

int generarNuevoIdVenta(const Venta *ventas, int cantidad) {
    int maxId = 0;
    for (int i = 0; i < cantidad; i++) {
        if (ventas[i].idVenta > maxId) {
            maxId = ventas[i].idVenta;
        }
    }
    return maxId + 1;
}

int registrarVenta(Vehiculo *inventario, int cantidadVehiculos, int idVehiculo,
                    Venta **ventas, int *cantidadVentas, int *capacidadVentas,
                    int idCliente, const char *nombreCliente,
                    const char *vendedor, float precioVenta) {

    /* Paso 1 y 2: localizar el vehiculo y confirmar que sigue disponible. */
    int indice = buscarPorId(inventario, cantidadVehiculos, idVehiculo);
    if (indice == -1) {
        return 0; /* el ID no existe en el inventario */
    }
    if (inventario[indice].disponible == 0) {
        return 0; /* ya fue vendido por otra transaccion */
    }

    /* Paso 3: "inventario" es un puntero al primer elemento del arreglo
     * que vive en main(). inventario[indice] accede DIRECTAMENTE a esa
     * memoria (no a una copia), por lo que este cambio de disponibilidad
     * se conserva fuera de esta funcion sin tener que "devolver" nada. */
    inventario[indice].disponible = 0;

    /* Paso 4: crear el nuevo registro de venta en el arreglo dinamico. */
    asegurarCapacidadVentas(ventas, cantidadVentas, capacidadVentas);

    Venta *nueva = &(*ventas)[*cantidadVentas];
    nueva->idVenta = generarNuevoIdVenta(*ventas, *cantidadVentas);
    nueva->idVehiculo = idVehiculo;
    nueva->idCliente = idCliente;
    strncpy(nueva->nombreCliente, nombreCliente, MAX_NOMBRE - 1);
    nueva->nombreCliente[MAX_NOMBRE - 1] = '\0';
    strncpy(nueva->vendedor, vendedor, MAX_NOMBRE - 1);
    nueva->vendedor[MAX_NOMBRE - 1] = '\0';
    nueva->precioVenta = precioVenta;

    /* Fecha automatica del sistema (dd/mm/aaaa). */
    time_t ahora = time(NULL);
    struct tm *t = localtime(&ahora);
    snprintf(nueva->fecha, MAX_FECHA, "%02d/%02d/%04d",
             t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);

    (*cantidadVentas)++;
    return 1;
}

void listarVentas(const Venta *ventas, int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay ventas registradas todavia.\n");
        return;
    }
    printf("\n%-4s %-6s %-15s %-12s %-12s %-10s\n",
           "ID", "VehID", "Cliente", "Vendedor", "Precio", "Fecha");
    printf("---------------------------------------------------------------------\n");
    for (int i = 0; i < cantidad; i++) {
        const Venta *v = &ventas[i];
        printf("%-4d %-6d %-15s %-12s $%-11.2f %-10s\n",
               v->idVenta, v->idVehiculo, v->nombreCliente, v->vendedor,
               v->precioVenta, v->fecha);
    }
}
