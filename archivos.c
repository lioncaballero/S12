#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "archivos.h"

/* Tamano maximo de una linea leida de cualquiera de los archivos. */
#define TAM_LINEA 256

/* ================================================================
 * Formato de archivo elegido: texto plano, un registro por linea,
 * campos separados por '|'. Se usa '|' (y no espacio o coma) porque
 * marca/modelo pueden contener espacios (ej. "LUV D-Max") y asi el
 * parseo con sscanf("%29[^|]") sigue siendo confiable.
 * ================================================================ */

/* ---------------------- INVENTARIO ---------------------- */

void cargarInventarioDesdeArchivo(Vehiculo **inventario, int *cantidad, int *capacidad, const char *nombreArchivo) {
    FILE *f = fopen(nombreArchivo, "r");
    if (f == NULL) {
        return; /* No existe aun: el inventario queda vacio (cantidad ya es 0). */
    }

    char linea[TAM_LINEA];
    while (fgets(linea, TAM_LINEA, f) != NULL) {
        int id, disponible;
        char marca[MAX_CADENA], modelo[MAX_CADENA], tipo[MAX_CADENA], estado[MAX_CADENA];
        float precio;

        int leidos = sscanf(linea, "%d|%29[^|]|%29[^|]|%29[^|]|%29[^|]|%f|%d",
                             &id, marca, modelo, tipo, estado, &precio, &disponible);

        if (leidos == 7) { /* Linea bien formada: la incorporamos */
            if (*cantidad >= *capacidad) {
                int nuevaCapacidad = (*capacidad) * 2;
                Vehiculo *temp = (Vehiculo *) realloc(*inventario, (size_t) nuevaCapacidad * sizeof(Vehiculo));
                if (temp == NULL) {
                    printf("Error critico de memoria al cargar inventario.\n");
                    fclose(f);
                    exit(1);
                }
                *inventario = temp;
                *capacidad = nuevaCapacidad;
            }

            /* Insertamos el registro respetando el ID guardado en el
             * archivo (no generamos uno nuevo, para no romper los
             * vinculos con ventas ya registradas previamente). */
            Vehiculo *v = &(*inventario)[*cantidad];
            v->id = id;
            strncpy(v->marca, marca, MAX_CADENA - 1);   v->marca[MAX_CADENA - 1] = '\0';
            strncpy(v->modelo, modelo, MAX_CADENA - 1); v->modelo[MAX_CADENA - 1] = '\0';
            strncpy(v->tipo, tipo, MAX_CADENA - 1);     v->tipo[MAX_CADENA - 1] = '\0';
            strncpy(v->estado, estado, MAX_CADENA - 1); v->estado[MAX_CADENA - 1] = '\0';
            v->precio = precio;
            v->disponible = disponible;

            (*cantidad)++;
        }
    }
    fclose(f);
}

void guardarInventarioEnArchivo(const Vehiculo *inventario, int cantidad, const char *nombreArchivo) {
    /* "w" sobrescribe el archivo por completo: cada llamada persiste
     * el estado ACTUAL e INTEGRO del arreglo en memoria. Es la forma
     * mas simple de garantizar que disco y memoria queden sincronizados. */
    FILE *f = fopen(nombreArchivo, "w");
    if (f == NULL) {
        printf("Error: no se pudo abrir '%s' para escritura.\n", nombreArchivo);
        return;
    }
    for (int i = 0; i < cantidad; i++) {
        const Vehiculo *v = &inventario[i];
        fprintf(f, "%d|%s|%s|%s|%s|%.2f|%d\n",
                v->id, v->marca, v->modelo, v->tipo, v->estado, v->precio, v->disponible);
    }
    fclose(f);
}

void crearInventarioPruebaSiNoExiste(const char *nombreArchivo) {
    FILE *f = fopen(nombreArchivo, "r");
    if (f != NULL) {
        fclose(f);
        return; /* Ya existe un inventario guardado: no lo pisamos. */
    }

    f = fopen(nombreArchivo, "w");
    if (f == NULL) {
        printf("Error: no se pudo crear el archivo de inventario inicial.\n");
        return;
    }

    /* Datos de prueba para la exposicion. Incluyen deliberadamente el
     * escenario de Ruben: camionetas USADAS marca Chevrolet con precio
     * menor o igual a $14.000 (filas 1, 2 y 9), ademas de "ruido" para
     * que la busqueda multicriterio tenga sentido real:
     *  - Chevrolet camionetas usadas por ENCIMA del presupuesto (id 3)
     *  - Otras marcas que cumplirian tipo/estado/presupuesto pero no marca (id 4, 7)
     *  - Chevrolet pero NUEVO o sedan (no deberian aparecer en el filtro) (id 5, 6)
     *  - Una Chevrolet camioneta usada barata pero YA VENDIDA (id 8, no disponible) */
    fprintf(f, "1|Chevrolet|LUV D-Max|camioneta|usado|13500.00|1\n");
    fprintf(f, "2|Chevrolet|Colorado|camioneta|usado|13990.00|1\n");
    fprintf(f, "3|Chevrolet|S10|camioneta|usado|15800.00|1\n");
    fprintf(f, "4|Toyota|Hilux|camioneta|usado|13900.00|1\n");
    fprintf(f, "5|Chevrolet|Sail|sedan|nuevo|16000.00|1\n");
    fprintf(f, "6|Chevrolet|D-Max|camioneta|nuevo|22000.00|1\n");
    fprintf(f, "7|Ford|Ranger|camioneta|usado|12800.00|1\n");
    fprintf(f, "8|Chevrolet|Luv|camioneta|usado|11200.00|0\n");
    fprintf(f, "9|Chevrolet|BT-50|camioneta|usado|13750.00|1\n");

    fclose(f);
}

/* ---------------------- CLIENTES ---------------------- */

void cargarClientesDesdeArchivo(Cliente **clientes, int *cantidad, int *capacidad, const char *nombreArchivo) {
    FILE *f = fopen(nombreArchivo, "r");
    if (f == NULL) {
        return;
    }

    char linea[TAM_LINEA];
    while (fgets(linea, TAM_LINEA, f) != NULL) {
        int id, edad;
        char nombre[MAX_NOMBRE];

        int leidos = sscanf(linea, "%d|%29[^|]|%d", &id, nombre, &edad);
        if (leidos == 3) {
            if (*cantidad >= *capacidad) {
                int nuevaCapacidad = (*capacidad) * 2;
                Cliente *temp = (Cliente *) realloc(*clientes, (size_t) nuevaCapacidad * sizeof(Cliente));
                if (temp == NULL) {
                    printf("Error critico de memoria al cargar clientes.\n");
                    fclose(f);
                    exit(1);
                }
                *clientes = temp;
                *capacidad = nuevaCapacidad;
            }
            Cliente *c = &(*clientes)[*cantidad];
            c->id = id;
            strncpy(c->nombre, nombre, MAX_NOMBRE - 1);
            c->nombre[MAX_NOMBRE - 1] = '\0';
            c->edad = edad;
            (*cantidad)++;
        }
    }
    fclose(f);
}

void guardarClientesEnArchivo(const Cliente *clientes, int cantidad, const char *nombreArchivo) {
    FILE *f = fopen(nombreArchivo, "w");
    if (f == NULL) {
        printf("Error: no se pudo abrir '%s' para escritura.\n", nombreArchivo);
        return;
    }
    for (int i = 0; i < cantidad; i++) {
        fprintf(f, "%d|%s|%d\n", clientes[i].id, clientes[i].nombre, clientes[i].edad);
    }
    fclose(f);
}

/* ---------------------- VENTAS ---------------------- */

void cargarVentasDesdeArchivo(Venta **ventas, int *cantidad, int *capacidad, const char *nombreArchivo) {
    FILE *f = fopen(nombreArchivo, "r");
    if (f == NULL) {
        return;
    }

    char linea[TAM_LINEA];
    while (fgets(linea, TAM_LINEA, f) != NULL) {
        int idVenta, idVehiculo, idCliente;
        char nombreCliente[MAX_NOMBRE], vendedor[MAX_NOMBRE], fecha[MAX_FECHA];
        float precioVenta;

        int leidos = sscanf(linea, "%d|%d|%d|%29[^|]|%29[^|]|%f|%31[^\n]",
                             &idVenta, &idVehiculo, &idCliente,
                             nombreCliente, vendedor, &precioVenta, fecha);

        if (leidos == 7) {
            if (*cantidad >= *capacidad) {
                int nuevaCapacidad = (*capacidad) * 2;
                Venta *temp = (Venta *) realloc(*ventas, (size_t) nuevaCapacidad * sizeof(Venta));
                if (temp == NULL) {
                    printf("Error critico de memoria al cargar ventas.\n");
                    fclose(f);
                    exit(1);
                }
                *ventas = temp;
                *capacidad = nuevaCapacidad;
            }
            Venta *v = &(*ventas)[*cantidad];
            v->idVenta = idVenta;
            v->idVehiculo = idVehiculo;
            v->idCliente = idCliente;
            strncpy(v->nombreCliente, nombreCliente, MAX_NOMBRE - 1); v->nombreCliente[MAX_NOMBRE - 1] = '\0';
            strncpy(v->vendedor, vendedor, MAX_NOMBRE - 1);           v->vendedor[MAX_NOMBRE - 1] = '\0';
            v->precioVenta = precioVenta;
            strncpy(v->fecha, fecha, MAX_FECHA - 1); v->fecha[MAX_FECHA - 1] = '\0';
            (*cantidad)++;
        }
    }
    fclose(f);
}

void guardarVentasEnArchivo(const Venta *ventas, int cantidad, const char *nombreArchivo) {
    FILE *f = fopen(nombreArchivo, "w");
    if (f == NULL) {
        printf("Error: no se pudo abrir '%s' para escritura.\n", nombreArchivo);
        return;
    }
    for (int i = 0; i < cantidad; i++) {
        const Venta *v = &ventas[i];
        fprintf(f, "%d|%d|%d|%s|%s|%.2f|%s\n",
                v->idVenta, v->idVehiculo, v->idCliente,
                v->nombreCliente, v->vendedor, v->precioVenta, v->fecha);
    }
    fclose(f);
}
