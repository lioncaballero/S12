#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include "inventario.h"
#include "ventas.h"
#include "archivos.h"

/* ============================================================
 * MAIN.C
 * Punto de entrada del Sistema de Gestion de Inventario y
 * Clientes (SGIC) - Concesionaria "Ruedas de Oro".
 * ============================================================ */

/* ---------- Prototipos de funciones de menu (locales a este archivo) ---------- */
void menuInventario(Vehiculo **inventario, int *cantidadVeh, int *capacidadVeh);
void menuVentas(Vehiculo *inventario, int cantidadVeh,
                Cliente **clientes, int *cantidadCli, int *capacidadCli,
                Venta **ventas, int *cantidadVentas, int *capacidadVentas);
void flujoRegistrarVenta(Vehiculo *inventario, int cantidadVeh,
                          Cliente **clientes, int *cantidadCli, int *capacidadCli,
                          Venta **ventas, int *cantidadVentas, int *capacidadVentas);
void mostrarVehiculosPorIndices(const Vehiculo *inventario, const int *indices, int n);

/* ---------- Utilidades de entrada segura y validada por consola ---------- */
int leerCadena(char *destino, int tam);
int leerEntero(const char *mensaje, int minimo, int maximo);
float leerFloat(const char *mensaje, float minimo, float maximo);
void leerTexto(char *destino, int tam, int permitirVacio, const char *mensaje);

int main(void) {
    /* Cada conjunto de datos se maneja con TRES variables:
     *   - el puntero al arreglo dinamico (Vehiculo *, Cliente *, Venta *)
     *   - la cantidad de elementos actualmente usados
     *   - la capacidad actualmente reservada en memoria
     * Esto permite hacer crecer los arreglos con realloc segun haga falta. */
    Vehiculo *inventario; int cantidadVeh, capacidadVeh;
    Cliente *clientes;    int cantidadCli, capacidadCli;
    Venta *ventas;        int cantidadVentas, capacidadVentas;

    inicializarInventario(&inventario, &cantidadVeh, &capacidadVeh);
    inicializarClientes(&clientes, &cantidadCli, &capacidadCli);
    inicializarVentas(&ventas, &cantidadVentas, &capacidadVentas);

    /* Si es la primera vez que se ejecuta el programa, se crea un
     * inventario de prueba en disco (incluye el caso de Ruben). */
    crearInventarioPruebaSiNoExiste(ARCHIVO_INVENTARIO);

    /* Carga inicial: TODO lo que el programa "sabe" al arrancar viene
     * de los archivos en disco. Esta es la persistencia exigida. */
    cargarInventarioDesdeArchivo(&inventario, &cantidadVeh, &capacidadVeh, ARCHIVO_INVENTARIO);
    cargarClientesDesdeArchivo(&clientes, &cantidadCli, &capacidadCli, ARCHIVO_CLIENTES);
    cargarVentasDesdeArchivo(&ventas, &cantidadVentas, &capacidadVentas, ARCHIVO_VENTAS);

    printf("=====================================================\n");
    printf("  Sistema de Gestion de Inventario y Clientes (SGIC)\n");
    printf("           Concesionaria \"Ruedas de Oro\"\n");
    printf("=====================================================\n");
    printf("Inventario cargado: %d vehiculo(s).\n", cantidadVeh);
    printf("Clientes cargados:  %d\n", cantidadCli);
    printf("Ventas cargadas:    %d\n", cantidadVentas);

    int opcion;
    do {
        printf("\n----------- MENU PRINCIPAL -----------\n");
        printf("1. Gestion de Inventario\n");
        printf("2. Gestion de Ventas\n");
        printf("3. Guardar y Salir\n");
        printf("---------------------------------------\n");
        opcion = leerEntero("Seleccione una opcion: ", 1, 3);

        switch (opcion) {
            case 1:
                menuInventario(&inventario, &cantidadVeh, &capacidadVeh);
                break;
            case 2:
                menuVentas(inventario, cantidadVeh,
                           &clientes, &cantidadCli, &capacidadCli,
                           &ventas, &cantidadVentas, &capacidadVentas);
                break;
            case 3:
                /* Persistencia final antes de cerrar el programa. */
                guardarInventarioEnArchivo(inventario, cantidadVeh, ARCHIVO_INVENTARIO);
                guardarClientesEnArchivo(clientes, cantidadCli, ARCHIVO_CLIENTES);
                guardarVentasEnArchivo(ventas, cantidadVentas, ARCHIVO_VENTAS);
                printf("\nDatos guardados correctamente. Hasta pronto!\n");
                break;
            default:
                /* Inalcanzable: leerEntero ya garantiza un valor entre 1 y 3. */
                break;
        }
    } while (opcion != 3);

    /* Liberacion de toda la memoria dinamica antes de terminar el programa. */
    liberarInventario(&inventario);
    liberarClientes(&clientes);
    liberarVentas(&ventas);

    return 0;
}

/* ================================================================
 *                       MENU DE INVENTARIO
 * ================================================================ */
void menuInventario(Vehiculo **inventario, int *cantidadVeh, int *capacidadVeh) {
    int opcion;
    do {
        printf("\n------ GESTION DE INVENTARIO ------\n");
        printf("1. Agregar vehiculo\n");
        printf("2. Listar todo el inventario\n");
        printf("3. Listar solo vehiculos disponibles\n");
        printf("4. Buscar vehiculo por ID\n");
        printf("5. Busqueda multicriterio\n");
        printf("6. Volver al menu principal\n");
        opcion = leerEntero("Seleccione una opcion: ", 1, 6);

        switch (opcion) {
            case 1: {
                char marca[MAX_CADENA], modelo[MAX_CADENA], tipo[MAX_CADENA], estado[MAX_CADENA];

                /* Campos obligatorios (permitirVacio = 0): no aceptan texto vacio
                 * ni cadenas puramente numericas (ej. una marca no puede ser "123"). */
                leerTexto(marca, MAX_CADENA, 0, "Marca: ");
                leerTexto(modelo, MAX_CADENA, 0, "Modelo: ");
                leerTexto(tipo, MAX_CADENA, 0, "Tipo (camioneta/sedan/suv/...): ");
                leerTexto(estado, MAX_CADENA, 0, "Estado (nuevo/usado): ");

                /* Precio: no puede ser negativo ni cero; se limita a un maximo
                 * razonable para detectar errores de tipeo (ej. de mas digitos). */
                float precio = leerFloat("Precio: ", 0.01f, 100000000.0f);

                /* Disponibilidad: solo se aceptan 0 o 1, ningun otro entero. */
                int disponible = leerEntero("Disponible? (1 = Si, 0 = No): ", 0, 1);

                /* "inventario" aqui ya es Vehiculo** (se recibio asi como
                 * parametro), por eso se pasa directo sin "&" adicional. */
                agregarVehiculo(inventario, cantidadVeh, capacidadVeh,
                                 marca, modelo, tipo, estado, precio, disponible);

                /* Persistencia inmediata: cada alta queda guardada en disco al instante. */
                guardarInventarioEnArchivo(*inventario, *cantidadVeh, ARCHIVO_INVENTARIO);
                printf("Vehiculo agregado y guardado correctamente.\n");
                break;
            }
            case 2:
                listarInventario(*inventario, *cantidadVeh);
                break;
            case 3:
                listarInventarioDisponible(*inventario, *cantidadVeh);
                break;
            case 4: {
                /* El ID de un vehiculo siempre es positivo: se rechaza 0 y negativos. */
                int id = leerEntero("Ingrese el ID del vehiculo: ", 1, 999999);
                int idx = buscarPorId(*inventario, *cantidadVeh, id);
                if (idx == -1) {
                    printf("No se encontro ningun vehiculo con ese ID.\n");
                } else {
                    int indices[1] = { idx };
                    mostrarVehiculosPorIndices(*inventario, indices, 1);
                }
                break;
            }
            case 5: {
                char tipo[MAX_CADENA], estado[MAX_CADENA], marca[MAX_CADENA];

                /* En la busqueda los campos SI pueden quedar vacios
                 * (permitirVacio = 1): vacio significa "cualquiera". Pero si
                 * el usuario escribe algo, igual se valida que no sea
                 * puramente numerico ni una cadena truncada/demasiado larga. */
                leerTexto(tipo, MAX_CADENA, 1, "Tipo de vehiculo (vacio = cualquiera): ");
                leerTexto(estado, MAX_CADENA, 1, "Estado nuevo/usado (vacio = cualquiera): ");
                leerTexto(marca, MAX_CADENA, 1, "Marca (vacio = cualquiera): ");

                /* Presupuesto: 0 significa "sin limite", pero no puede ser negativo. */
                float presupuesto = leerFloat("Presupuesto maximo (0 = sin limite): ", 0.0f, 100000000.0f);

                int indices[100];
                int n = buscarMulticriterio(*inventario, *cantidadVeh, tipo, estado, marca,
                                             presupuesto, indices, 100);
                if (n == 0) {
                    printf("\nNo se encontraron vehiculos disponibles que cumplan esos criterios.\n");
                } else {
                    printf("\nSe encontraron %d vehiculo(s):\n", n);
                    mostrarVehiculosPorIndices(*inventario, indices, n);
                }
                break;
            }
            case 6:
                break;
            default:
                /* Inalcanzable: leerEntero ya garantiza un valor entre 1 y 6. */
                break;
        }
    } while (opcion != 6);
}

/* ================================================================
 *                         MENU DE VENTAS
 * ================================================================ */
void menuVentas(Vehiculo *inventario, int cantidadVeh,
                Cliente **clientes, int *cantidadCli, int *capacidadCli,
                Venta **ventas, int *cantidadVentas, int *capacidadVentas) {
    int opcion;
    do {
        printf("\n------ GESTION DE VENTAS ------\n");
        printf("1. Registrar nueva venta (filtrar inventario y vender)\n");
        printf("2. Listar historial de ventas\n");
        printf("3. Volver al menu principal\n");
        opcion = leerEntero("Seleccione una opcion: ", 1, 3);

        switch (opcion) {
            case 1:
                flujoRegistrarVenta(inventario, cantidadVeh,
                                     clientes, cantidadCli, capacidadCli,
                                     ventas, cantidadVentas, capacidadVentas);
                break;
            case 2:
                listarVentas(*ventas, *cantidadVentas);
                break;
            case 3:
                break;
            default:
                /* Inalcanzable: leerEntero ya garantiza un valor entre 1 y 3. */
                break;
        }
    } while (opcion != 3);
}

/* ================================================================
 * Flujo completo de registro de venta. Reproduce exactamente el
 * caso pedido: el vendedor (ej. "Jose") filtra el inventario con
 * los parametros del cliente (ej. "Ruben": camioneta, usada,
 * Chevrolet, presupuesto $14.000) y luego selecciona uno de los
 * vehiculos resultantes para concretar la venta.
 * ================================================================ */
void flujoRegistrarVenta(Vehiculo *inventario, int cantidadVeh,
                          Cliente **clientes, int *cantidadCli, int *capacidadCli,
                          Venta **ventas, int *cantidadVentas, int *capacidadVentas) {
    char vendedor[MAX_NOMBRE];
    printf("\n--- Registro de nueva venta ---\n");
    leerTexto(vendedor, MAX_NOMBRE, 0, "Nombre del vendedor: ");

    char tipo[MAX_CADENA], estado[MAX_CADENA], marca[MAX_CADENA];
    printf("\n-- Filtros segun lo que busca el cliente --\n");
    leerTexto(tipo, MAX_CADENA, 1, "Tipo de vehiculo (ej. camioneta, vacio = cualquiera): ");
    leerTexto(estado, MAX_CADENA, 1, "Estado nuevo/usado (vacio = cualquiera): ");
    leerTexto(marca, MAX_CADENA, 1, "Marca (ej. Chevrolet, vacio = cualquiera): ");
    float presupuesto = leerFloat("Presupuesto maximo del cliente (0 = sin limite): ", 0.0f, 100000000.0f);

    int indices[100];
    int n = buscarMulticriterio(inventario, cantidadVeh, tipo, estado, marca, presupuesto, indices, 100);

    if (n == 0) {
        printf("\nNo hay vehiculos disponibles que cumplan estos criterios. Venta cancelada.\n");
        return;
    }

    printf("\nVehiculos disponibles segun los criterios indicados:\n");
    mostrarVehiculosPorIndices(inventario, indices, n);

    /* El ID a comprar siempre es positivo. La pertenencia al filtro se
     * valida aparte (mas abajo), porque el rango valido de IDs depende
     * del inventario completo, no solo de los resultados filtrados. */
    int idSeleccionado = leerEntero("\nIngrese el ID del vehiculo que el cliente desea comprar: ", 1, 999999);

    /* Validamos que el ID elegido pertenezca realmente a los resultados
     * filtrados (evita que se "venda" un vehiculo fuera del filtro). */
    int valido = 0;
    for (int i = 0; i < n; i++) {
        if (inventario[indices[i]].id == idSeleccionado) {
            valido = 1;
            break;
        }
    }
    if (!valido) {
        printf("El ID ingresado no corresponde a ninguno de los vehiculos filtrados. Venta cancelada.\n");
        return;
    }

    char nombreCliente[MAX_NOMBRE];
    leerTexto(nombreCliente, MAX_NOMBRE, 0, "\nNombre del cliente: ");

    /* La edad de un cliente nunca puede ser negativa ni absurdamente alta. */
    int edadCliente = leerEntero("Edad del cliente: ", 1, 120);

    /* Si el cliente ya existe (por nombre) se reutiliza su ID;
     * si no, se registra como cliente nuevo. */
    int idxCliente = buscarClientePorNombre(*clientes, *cantidadCli, nombreCliente);
    int idCliente;
    if (idxCliente == -1) {
        idCliente = agregarCliente(clientes, cantidadCli, capacidadCli, nombreCliente, edadCliente);
    } else {
        idCliente = (*clientes)[idxCliente].id;
    }

    int idxVehiculo = buscarPorId(inventario, cantidadVeh, idSeleccionado);
    float precioVenta = inventario[idxVehiculo].precio;

    int ok = registrarVenta(inventario, cantidadVeh, idSeleccionado,
                             ventas, cantidadVentas, capacidadVentas,
                             idCliente, nombreCliente, vendedor, precioVenta);

    if (ok) {
        /* Persistencia inmediata de los tres archivos involucrados en la transaccion. */
        guardarInventarioEnArchivo(inventario, cantidadVeh, ARCHIVO_INVENTARIO);
        guardarClientesEnArchivo(*clientes, *cantidadCli, ARCHIVO_CLIENTES);
        guardarVentasEnArchivo(*ventas, *cantidadVentas, ARCHIVO_VENTAS);

        printf("\n*** VENTA REGISTRADA CON EXITO ***\n");
        printf("Vehiculo ID %d vendido a %s (vendedor: %s) por $%.2f\n",
               idSeleccionado, nombreCliente, vendedor, precioVenta);
    } else {
        printf("\nNo se pudo registrar la venta: el vehiculo ya no esta disponible.\n");
    }
}

void mostrarVehiculosPorIndices(const Vehiculo *inventario, const int *indices, int n) {
    printf("\n%-4s %-12s %-14s %-12s %-8s %-12s %-10s\n",
           "ID", "Marca", "Modelo", "Tipo", "Estado", "Precio", "Disponible");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        const Vehiculo *v = &inventario[indices[i]];
        printf("%-4d %-12s %-14s %-12s %-8s $%-11.2f %-10s\n",
               v->id, v->marca, v->modelo, v->tipo, v->estado, v->precio,
               v->disponible ? "Si" : "No");
    }
}

/* ================================================================
 *                  UTILIDADES DE ENTRADA SEGURA Y VALIDADA
 * ================================================================ */

/* Lee una linea completa con fgets (evita el clasico problema de
 * desbordamiento de scanf("%s")) y elimina el salto de linea final.
 *
 * Devuelve:
 *   0 -> la linea se leyo completa, sin problemas.
 *   1 -> la linea ingresada era MAS LARGA que el buffer disponible
 *        (el caso de "caracteres infinitos", ej. una fila de 300
 *        letras 'e'). En ese caso se descarta todo el resto de la
 *        linea hasta el siguiente '\n' (para no contaminar la
 *        siguiente lectura) y se avisa a quien llamo, que debe
 *        pedir el dato nuevamente.
 */
int leerCadena(char *destino, int tam) {
    if (fgets(destino, tam, stdin) == NULL) {
        destino[0] = '\0';
        return 0;
    }

    size_t len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n') {
        destino[len - 1] = '\0';
        return 0; /* lectura completa, sin truncamiento */
    }

    /* No se encontro '\n' dentro del buffer: la linea ingresada era
     * mas larga que el espacio disponible. Vaciamos el resto del
     * buffer de entrada (stdin) caracter por caracter hasta el
     * proximo salto de linea o EOF. */
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
    return 1; /* indica truncamiento: la entrada era invalida */
}

/* Lee un numero ENTERO validando que:
 *  - no exceda el buffer interno (evita cadenas "infinitas")
 *  - sea efectivamente un numero (rechaza letras, simbolos, vacio)
 *  - no se haya desbordado el rango de "long"/"int" (numeros gigantes)
 *  - este dentro de [minimo, maximo] (esto es lo que bloquea, por
 *    ejemplo, los numeros negativos cuando minimo = 0 o 1)
 * Vuelve a pedir el dato en bucle hasta que sea valido. */
int leerEntero(const char *mensaje, int minimo, int maximo) {
    char buffer[40];
    long valor;
    char *fin;

    while (1) {
        printf("%s", mensaje);
        int truncado = leerCadena(buffer, sizeof(buffer));

        if (truncado) {
            printf("Error: la entrada es demasiado larga. Ingrese un numero entero valido.\n");
            continue;
        }
        if (buffer[0] == '\0') {
            printf("Error: debe ingresar un valor. Intente nuevamente.\n");
            continue;
        }

        errno = 0;
        valor = strtol(buffer, &fin, 10);

        /* "fin" debe haber avanzado desde "buffer" y debe apuntar al
         * caracter nulo final: si no, la cadena tenia letras o
         * simbolos no numericos (ej. "12a", "abc", "e"). */
        if (fin == buffer || *fin != '\0') {
            printf("Error: debe ingresar unicamente numeros enteros (sin letras ni simbolos). Intente nuevamente.\n");
            continue;
        }
        if (errno == ERANGE || valor < INT_MIN || valor > INT_MAX) {
            printf("Error: el numero ingresado es demasiado grande. Intente nuevamente.\n");
            continue;
        }
        if (valor < minimo || valor > maximo) {
            printf("Error: el valor debe estar entre %d y %d. Intente nuevamente.\n", minimo, maximo);
            continue;
        }
        return (int) valor;
    }
}

/* Equivalente a leerEntero, pero para numeros DECIMALES (precios,
 * presupuestos). Misma logica de validacion: longitud, formato,
 * desborde y rango [minimo, maximo]. */
float leerFloat(const char *mensaje, float minimo, float maximo) {
    char buffer[40];
    float valor;
    char *fin;

    while (1) {
        printf("%s", mensaje);
        int truncado = leerCadena(buffer, sizeof(buffer));

        if (truncado) {
            printf("Error: la entrada es demasiado larga. Ingrese un numero valido.\n");
            continue;
        }
        if (buffer[0] == '\0') {
            printf("Error: debe ingresar un valor. Intente nuevamente.\n");
            continue;
        }

        errno = 0;
        valor = strtof(buffer, &fin);

        if (fin == buffer || *fin != '\0') {
            printf("Error: debe ingresar unicamente numeros (use punto decimal, sin letras). Intente nuevamente.\n");
            continue;
        }
        if (errno == ERANGE) {
            printf("Error: el numero ingresado esta fuera de rango. Intente nuevamente.\n");
            continue;
        }
        if (valor < minimo || valor > maximo) {
            printf("Error: el valor debe estar entre %.2f y %.2f. Intente nuevamente.\n", minimo, maximo);
            continue;
        }
        return valor;
    }
}

/* Lee un campo de TEXTO (nombres, marca, modelo, tipo, estado, etc.)
 * validando que:
 *  - no exceda el tamano del buffer "tam" (evita "caracteres infinitos";
 *    si se excede, se rechaza por completo en vez de truncarlo en
 *    silencio, para que el usuario reingrese algo mas corto)
 *  - no quede vacio, salvo que "permitirVacio" sea 1 (usado en los
 *    filtros de busqueda, donde vacio significa "cualquiera")
 *  - no sea una cadena puramente numerica (ej. "12345"), ya que un
 *    nombre, marca, tipo o estado no puede ser solo un numero. Las
 *    cadenas que MEZCLAN letras y numeros (ej. modelos "S10", "BT-50")
 *    si se aceptan, porque corresponden a casos reales. */
void leerTexto(char *destino, int tam, int permitirVacio, const char *mensaje) {
    while (1) {
        printf("%s", mensaje);
        int truncado = leerCadena(destino, tam);

        if (truncado) {
            printf("Error: el texto ingresado es demasiado largo (maximo %d caracteres). Intente nuevamente.\n", tam - 1);
            continue;
        }

        if (destino[0] == '\0') {
            if (permitirVacio) {
                return; /* campo vacio permitido (significa "cualquiera" en un filtro) */
            }
            printf("Error: este campo no puede quedar vacio. Intente nuevamente.\n");
            continue;
        }

        int esPuramenteNumerico = 1;
        for (int i = 0; destino[i] != '\0'; i++) {
            if (!isdigit((unsigned char) destino[i]) && destino[i] != ' ') {
                esPuramenteNumerico = 0;
                break;
            }
        }
        if (esPuramenteNumerico) {
            printf("Error: este campo debe contener texto, no puede ser solo numeros. Intente nuevamente.\n");
            continue;
        }

        return;
    }
}
