#ifndef INVENTARIO_H
#define INVENTARIO_H

/* ============================================================
 * INVENTARIO.H
 * Modulo de gestion del inventario de vehiculos de la
 * concesionaria "Ruedas de Oro".
 * ============================================================ */

#define MAX_CADENA 30
#define ARCHIVO_INVENTARIO "inventario.dat"

/* Estructura que representa un vehiculo del inventario. */
typedef struct {
    int id;
    char marca[MAX_CADENA];
    char modelo[MAX_CADENA];
    char tipo[MAX_CADENA];     /* camioneta, sedan, suv, etc.            */
    char estado[MAX_CADENA];   /* "nuevo" o "usado"                      */
    float precio;
    int disponible;            /* 1 = disponible para la venta, 0 = vendido */
} Vehiculo;

/* --- Gestion de memoria dinamica del arreglo de vehiculos --- */

/* Reserva memoria inicial para el arreglo de vehiculos.
 * Recibe un PUNTERO al puntero del arreglo (Vehiculo **) porque la
 * funcion necesita modificar la direccion a la que apunta "inventario"
 * en la funcion que la llamo (main). Si recibiera solo Vehiculo *,
 * cualquier cambio de direccion se perderia al salir de la funcion. */
void inicializarInventario(Vehiculo **inventario, int *cantidad, int *capacidad);

/* Libera la memoria dinamica reservada para el inventario. */
void liberarInventario(Vehiculo **inventario);

/* Agrega un nuevo vehiculo al final del arreglo dinamico.
 * Si no hay espacio suficiente, el arreglo se redimensiona (realloc)
 * automaticamente duplicando su capacidad. */
void agregarVehiculo(Vehiculo **inventario, int *cantidad, int *capacidad,
                      const char *marca, const char *modelo, const char *tipo,
                      const char *estado, float precio, int disponible);

/* --- Listados --- */
void listarInventario(const Vehiculo *inventario, int cantidad);
void listarInventarioDisponible(const Vehiculo *inventario, int cantidad);

/* --- Busquedas --- */

/* Busca un vehiculo por su ID. Devuelve el INDICE dentro del arreglo
 * (no el ID) o -1 si no se encuentra. Se devuelve el indice porque
 * permite a quien llama modificar directamente ese elemento del
 * arreglo (por ejemplo, para actualizar su disponibilidad). */
int buscarPorId(const Vehiculo *inventario, int cantidad, int id);

/* Busqueda multicriterio. Cada criterio de texto puede ser una cadena
 * vacia ("") para indicar "cualquiera". presupuestoMax <= 0 significa
 * "sin limite de presupuesto". Solo se consideran vehiculos disponibles.
 * Los INDICES (no los IDs) de los vehiculos que cumplen se guardan en
 * el arreglo "resultados" (que el llamador debe reservar previamente),
 * y la funcion devuelve cuantos resultados encontro. */
int buscarMulticriterio(const Vehiculo *inventario, int cantidad,
                         const char *tipo, const char *estado, const char *marca,
                         float presupuestoMax, int *resultados, int maxResultados);

/* --- Utilidades --- */
int generarNuevoId(const Vehiculo *inventario, int cantidad);
void actualizarDisponibilidad(Vehiculo *inventario, int cantidad, int id, int disponible);

/* Compara dos cadenas ignorando mayusculas/minusculas. Se implementa
 * manualmente (en vez de usar strcasecmp, que no es ISO C estandar)
 * para que el proyecto compile igual en cualquier compilador GCC. */
int cadenasIgualesSinMayus(const char *a, const char *b);

#endif
