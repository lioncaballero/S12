# Sistema de Gestion de Inventario y Clientes (SGIC)
### Concesionaria "Ruedas de Oro"

## 1. Estructura del proyecto

```
main.c         -> Punto de entrada. Menus principal, inventario y ventas.
inventario.h   -> Struct Vehiculo y prototipos del modulo de inventario.
inventario.c   -> CRUD de vehiculos, busqueda multicriterio, memoria dinamica.
ventas.h       -> Structs Cliente y Venta, prototipos del modulo de ventas.
ventas.c       -> Alta de clientes y registro de ventas (vincula cliente-vehiculo-vendedor).
archivos.h     -> Prototipos de persistencia (carga/guardado en disco).
archivos.c     -> Lectura y escritura de inventario.dat, clientes.dat y ventas.dat.
```

## 2. Compilacion (GCC)

Desde la carpeta del proyecto:

```bash
gcc -std=c11 -Wall -Wextra -o sgic main.c inventario.c ventas.c archivos.c
```

Compila sin errores ni warnings (probado con `-Wall -Wextra -pedantic`).

Ejecucion:

```bash
./sgic        # Linux / macOS
sgic.exe      # Windows (MinGW)
```

## 3. Persistencia en archivos

El sistema usa 3 archivos de texto plano (delimitados por `|`), que se crean
en la misma carpeta donde se ejecuta el programa:

- `inventario.dat` -> uno por vehiculo: `id|marca|modelo|tipo|estado|precio|disponible`
- `clientes.dat`   -> uno por cliente: `id|nombre|edad`
- `ventas.dat`     -> uno por venta: `idVenta|idVehiculo|idCliente|nombreCliente|vendedor|precioVenta|fecha`

Si `inventario.dat` no existe (primera ejecucion), el programa lo crea
automaticamente con 9 vehiculos de prueba (funcion
`crearInventarioPruebaSiNoExiste` en `archivos.c`). Entre ellos hay 3
camionetas usadas Chevrolet con precio <= $14.000 (IDs 1, 2 y 9), pensadas
exactamente para el caso de Ruben.

Cada alta de vehiculo y cada venta se guarda **de inmediato** en disco (no
solo al salir del programa), y ademas se vuelve a guardar todo al elegir
"Guardar y Salir" en el menu principal.

## 4. Caso de prueba: Ruben y Jose

Para reproducir el escenario pedido:

1. Ejecutar el programa (se genera `inventario.dat` con los 9 vehiculos de prueba).
2. Menu principal -> opcion **2** (Gestion de Ventas).
3. Opcion **1** (Registrar nueva venta).
4. Vendedor: `Jose`
5. Filtros: tipo = `camioneta`, estado = `usado`, marca = `Chevrolet`,
   presupuesto = `14000`
6. El sistema muestra los vehiculos que cumplen (IDs 1, 2 y 9).
7. Jose elige el ID `1` (Chevrolet LUV D-Max, $13.500).
8. Cliente: `Ruben`, edad `56`.
9. El sistema registra la venta, marca el vehiculo ID 1 como no disponible
   y guarda los tres archivos.

Resultado verificado en `inventario.dat`, `clientes.dat` y `ventas.dat`
tras este flujo:

```
inventario.dat -> 1|Chevrolet|LUV D-Max|camioneta|usado|13500.00|0   (ya no disponible)
clientes.dat   -> 1|Ruben|56
ventas.dat     -> 1|1|1|Ruben|Jose|13500.00|<fecha del dia>
```

## 5. Validacion de entradas por consola

Ninguna parte del programa llama a `scanf`/`fgets` directamente: toda
lectura de teclado pasa por 4 funciones centralizadas en `main.c`, cada
una con un bucle `while (1)` que solo retorna cuando el dato es valido:

| Funcion      | Para que se usa                                          | Que rechaza |
|--------------|-----------------------------------------------------------|-------------|
| `leerCadena`     | Base interna de las otras 3 funciones                 | Lineas mas largas que el buffer disponible: se descartan **por completo** (no se truncan en silencio) y se vacia el resto de stdin hasta el siguiente `\n` |
| `leerEntero(msg, minimo, maximo)`  | Opciones de menu, IDs, edad, disponible (0/1) | Texto no numerico, valores fuera de `[minimo, maximo]` (asi se bloquean **todos los negativos**, fijando minimo en 0 o 1), entradas vacias o desbordadas |
| `leerFloat(msg, minimo, maximo)`   | Precio, presupuesto                            | Texto no numerico, valores fuera de `[minimo, maximo]` (precio exige minimo 0.01, nunca negativo ni cero) |
| `leerTexto(dest, tam, permitirVacio, msg)` | Marca, modelo, tipo, estado, nombres | Cadenas mas largas que `tam` (caso de "caracteres infinitos"), cadenas vacias (salvo que `permitirVacio = 1`, usado en los filtros donde vacio = "cualquiera"), y cadenas **puramente numericas** (ej. `"12345"` como nombre o marca) |

Casos puntuales que esta version corrige:

- **Numeros negativos**: bloqueados en precio, presupuesto, edad, ID,
  disponibilidad y opciones de menu, fijando el parametro `minimo` de
  `leerEntero`/`leerFloat` en 0 o 1 segun corresponda.
- **Cadenas extremadamente largas** (ej. 300 caracteres `'e'` seguidos):
  `leerCadena` detecta que la linea no cupo en el buffer (no encontro
  `'\n'` antes de llenarlo) y la rechaza por completo, pidiendo el dato
  de nuevo en vez de aceptar una version truncada.
- **Numeros donde se espera texto** (ej. escribir `12345` como nombre
  de cliente, vendedor o marca): `leerTexto` rechaza cualquier cadena
  compuesta unicamente por digitos y espacios. Los modelos
  alfanumericos reales (`S10`, `BT-50`, `D-Max`) se siguen aceptando,
  porque combinan letras y numeros (no son "puramente" numericos).
- **Letras donde se espera un numero** (ej. escribir `"abc"` o una fila
  de letras `'e'` como precio): `leerEntero`/`leerFloat` usan
  `strtol`/`strtof` y verifican que toda la cadena se haya convertido;
  si quedo algun caracter sin convertir, se rechaza.

## 6. Puntos clave para el informe (punteros y ficheros)

- **Punteros dobles (`Tipo **`)**: se usan en `inicializarInventario`,
  `agregarVehiculo`, `agregarCliente`, etc. para que la funcion pueda
  modificar la direccion de memoria del arreglo dinamico que vive en
  `main()` (necesario cuando `realloc` cambia esa direccion).
- **Punteros simples (`Tipo *`)**: se usan en `registrarVenta` para
  modificar directamente un elemento del arreglo de inventario
  (`inventario[indice].disponible = 0`) sin tener que devolver nada.
- **`realloc`**: el inventario, los clientes y las ventas crecen
  dinamicamente duplicando su capacidad cuando se llenan, sin un limite
  fijo de elementos.
- **Persistencia**: separada en su propio modulo (`archivos.c`) para
  mantener el principio de responsabilidad unica; ninguna otra parte del
  programa abre archivos directamente.
