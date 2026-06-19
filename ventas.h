#ifndef VENTAS_H
#define VENTAS_H

#include "inventario.h" /* Necesario porque registrarVenta() recibe un Vehiculo* */

/* ============================================================
 * VENTAS.H
 * Modulo de gestion de clientes y transacciones (ventas) de la
 * concesionaria "Ruedas de Oro".
 * ============================================================ */

#define MAX_NOMBRE 30
#define MAX_FECHA 32
#define ARCHIVO_CLIENTES "clientes.dat"
#define ARCHIVO_VENTAS "ventas.dat"

/* Estructura que representa a un cliente de la concesionaria. */
typedef struct {
    int id;
    char nombre[MAX_NOMBRE];
    int edad;
} Cliente;

/* Estructura que representa una venta concretada: vincula al
 * vehiculo, al cliente y al vendedor que realizo la transaccion. */
typedef struct {
    int idVenta;
    int idVehiculo;
    int idCliente;
    char nombreCliente[MAX_NOMBRE];
    char vendedor[MAX_NOMBRE];
    float precioVenta;
    char fecha[MAX_FECHA];
} Venta;

/* --- Clientes --- */
void inicializarClientes(Cliente **clientes, int *cantidad, int *capacidad);
void liberarClientes(Cliente **clientes);
int buscarClientePorNombre(const Cliente *clientes, int cantidad, const char *nombre);

/* Agrega un cliente nuevo y devuelve el ID que se le asigno. */
int agregarCliente(Cliente **clientes, int *cantidad, int *capacidad, const char *nombre, int edad);
int generarNuevoIdCliente(const Cliente *clientes, int cantidad);

/* --- Ventas --- */
void inicializarVentas(Venta **ventas, int *cantidad, int *capacidad);
void liberarVentas(Venta **ventas);
int generarNuevoIdVenta(const Venta *ventas, int cantidad);

/* Registra una venta:
 *  1) Busca el vehiculo por su ID dentro del inventario.
 *  2) Verifica que siga disponible.
 *  3) Marca ese vehiculo como NO disponible (a traves del puntero
 *     "inventario", por lo que el cambio se refleja en el arreglo
 *     original que vive en main(), sin necesidad de devolverlo).
 *  4) Crea el registro de Venta correspondiente.
 * Devuelve 1 si la venta se registro con exito, 0 en caso contrario
 * (por ejemplo, si el vehiculo ya no estaba disponible). */
int registrarVenta(Vehiculo *inventario, int cantidadVehiculos, int idVehiculo,
                    Venta **ventas, int *cantidadVentas, int *capacidadVentas,
                    int idCliente, const char *nombreCliente,
                    const char *vendedor, float precioVenta);

void listarVentas(const Venta *ventas, int cantidad);

#endif
