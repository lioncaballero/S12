#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "inventario.h"
#include "ventas.h"

/* ============================================================
 * ARCHIVOS.H
 * Modulo encargado de TODA la persistencia en disco del sistema:
 * lectura y escritura de inventario.dat, clientes.dat y ventas.dat.
 * ============================================================ */

/* --- Inventario --- */

/* Carga el inventario desde un archivo de texto delimitado por '|'.
 * Si el archivo no existe, la funcion simplemente retorna y el
 * inventario queda vacio (ya fue inicializado antes con malloc). */
void cargarInventarioDesdeArchivo(Vehiculo **inventario, int *cantidad, int *capacidad, const char *nombreArchivo);

/* Vuelca el arreglo de vehiculos completo al archivo, sobrescribiendolo.
 * Se llama tanto al agregar un vehiculo como al registrar una venta,
 * para que el estado de "disponible" siempre quede persistido. */
void guardarInventarioEnArchivo(const Vehiculo *inventario, int cantidad, const char *nombreArchivo);

/* Si el archivo de inventario no existe todavia (primera ejecucion),
 * lo crea con un set de datos de prueba que incluye el caso de Ruben:
 * camionetas usadas Chevrolet con precio <= $14.000. */
void crearInventarioPruebaSiNoExiste(const char *nombreArchivo);

/* --- Clientes --- */
void cargarClientesDesdeArchivo(Cliente **clientes, int *cantidad, int *capacidad, const char *nombreArchivo);
void guardarClientesEnArchivo(const Cliente *clientes, int cantidad, const char *nombreArchivo);

/* --- Ventas --- */
void cargarVentasDesdeArchivo(Venta **ventas, int *cantidad, int *capacidad, const char *nombreArchivo);
void guardarVentasEnArchivo(const Venta *ventas, int cantidad, const char *nombreArchivo);

#endif
