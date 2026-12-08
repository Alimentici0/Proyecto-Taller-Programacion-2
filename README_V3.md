# Proyecto 3: POO y Modularización del Taller Mecánico

**Asignatura:** Programación 2 — Universidad Rafael Urdaneta (Trimestre 2026-C)  
**Profesor:** Ing. Víctor Kneider  

---

## 1. Estructura de carpetas y responsabilidades

```text
.
├── taller/         # Entidad Taller y OperacionesTaller (datos del taller en taller.bin)
├── vehiculos/      # Entidad Vehiculo y OperacionesVehiculos
├── mecanicos/      # Entidad Mecanico y OperacionesMecanicos
├── repuestos/      # Entidad Repuesto y OperacionesRepuestos
├── ordenes/        # LineaDetalle, OrdenServicio, OperacionesOrdenes, Reportes y Mantenimiento
├── persistencia/   # ArchivoHeader, Constantes, Resultado y GestorArchivos (templates)
├── interfaz/       # Clase Interfaz (menús, lectura segura, presentación)
├── utilidades/     # Clases estáticas no instanciables Validaciones y Formatos
├── main.cpp        # Punto de entrada mínimo: inicializa archivos y delega en Interfaz
├── Makefile        # Compilación modular e incremental (-Wall -Wextra -MMD -MP)
├── datos/          # Archivos .bin del Proyecto 2 (compatibles sin conversión)
└── pruebas/        # Entradas, salidas, script de regresión y diff_v2_v3.txt
```

### Responsabilidad de cada módulo
- **Clases de entidad (`Taller`, `Vehiculo`, `Mecanico`, `Repuesto`, `LineaDetalle`, `OrdenServicio`):** encapsulan los atributos en `private`, validan las reglas propias de un único registro en sus setters (conservando el valor anterior si se rechaza), verifican su completitud (`estaCompleto()`) y garantizan compatibilidad binaria byte a byte mediante `static_assert` (`sizeof` idéntico al Proyecto 2 y `std::is_trivially_copyable`). No usan `cin`/`cout` ni abren archivos.
- **Operaciones por dominio (`OperacionesTaller`, `OperacionesVehiculos`, `OperacionesMecanicos`, `OperacionesRepuestos`, `OperacionesOrdenes`, `Reportes`, `Mantenimiento`):** aplican reglas de negocio entre múltiples registros o archivos (unicidad, límites, integridad referencial, operaciones compuestas con orden conservador de escritura). No usan `cin`/`cout` ni calculan offsets.
- **`GestorArchivos` (`persistencia/`):** implementa una sola vez con templates las 5 operaciones de archivo (`guardar`, `leerPorID`, `sobrescribir`, `marcarEliminado`, `contarActivos`), operaciones sobre `ArchivoHeader`, cálculo de posiciones por ID, recorrido genérico (`recorrer`) y lectura/escritura de registro único (`taller.bin`). No conoce reglas de negocio.
- **`Interfaz` (`interfaz/`):** concentra todos los menús, la lectura segura de entrada (`leerLinea`, `leerEntero`, `leerDecimal`) y la presentación de resultados y errores.
- **`Validaciones` y `Formatos` (`utilidades/`):** clases utilitarias con constructor eliminado (`= delete`) y métodos exclusivamente `static` para validación de formato y formateo/comparación de texto y fechas.
- **`main.cpp`:** inicializa los archivos `.bin`, verifica el registro inicial del taller y entrega el control a `Interfaz::ejecutar`.

---

## 2. Compilación y ejecución

### Compilar (incremental y sin advertencias)
```bash
make
```
Genera los archivos objeto (`.o`) y dependencias (`.d`) dentro de `build/` y enlaza el ejecutable `./taller_v3` con `-std=c++17 -Wall -Wextra`.

### Limpiar archivos generados
```bash
make clean
```

### Ejecutar
```bash
./taller_v3
```
Para pruebas automatizadas con entrada redirigida (modo eco):
```bash
./taller_v3 --eco < pruebas/entrada_1a.txt
```

### Ejecutar regresión completa
```bash
./pruebas/ejecutar_pruebas.sh
```

---

## 3. Firmas públicas de clases y módulos de operaciones

### `utilidades/Validaciones` (`Validaciones() = delete`)
- `static bool textoVacio(const char* texto);`
- `static bool fechaValida(const char* fecha);`
- `static bool enRango(int valor, int minimo, int maximo);`
- `static bool esPositivo(int valor);`
- `static bool esNoNegativo(int valor);`
- `static bool esPrecioValido(float precio);`
- `static bool esMontoNoNegativo(float monto);`

### `utilidades/Formatos` (`Formatos() = delete`)
- `static void copiarTexto(char* destino, size_t capacidad, const char* origen);`
- `static void aMayusculas(char* texto);`
- `static void recortarEspacios(char* texto);`
- `static bool igualesIgnorandoMayusculas(const char* a, const char* b);`
- `static bool contieneIgnorandoMayusculas(const char* texto, const char* patron);`
- `static void obtenerFechaActual(char* fecha);`
- `static void obtenerMarcaTiempoBackup(char* marca, size_t capacidad);`
- `static void formatearFechaHora(time_t fecha, char* destino, size_t capacidad);`

### `taller/Taller` (360 bytes) y `taller/OperacionesTaller`
- **Constructores:** `Taller()`, `Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono)`
- **Getters `const`:** `getNombre()`, `getRif()`, `getDireccion()`, `getTelefono()`, `getFechaCreacion()`, `getFechaUltimaModificacion()`
- **Setters:** `bool setNombre(...)`, `bool setRif(...)`, `bool setDireccion(...)`, `bool setTelefono(...)`
- **Utilidad:** `bool estaCompleto() const`, `static size_t tamano()`, `void inicializarParaPersistencia(time_t ahora)`
- **`OperacionesTaller`:** `estaRegistrado()`, `registrar(const Taller&)`, `cargar(Taller&)`

### `vehiculos/Vehiculo` (288 bytes) y `vehiculos/OperacionesVehiculos`
- **Constructores:** `Vehiculo()`, `Vehiculo(placa, marca, modelo, anio, kilometraje, nombrePropietario, cedulaPropietario, telefonoPropietario)`
- **Getters `const`:** `getId()`, `getPlaca()`, `getMarca()`, `getModelo()`, `getAnio()`, `getKilometraje()`, `getNombrePropietario()`, `getCedulaPropietario()`, `getTelefonoPropietario()`, `estaEliminado()`, `getFechaCreacion()`, `getFechaUltimaModificacion()`
- **Setters:** `setMarca`, `setModelo`, `setAnio`, `setKilometraje`, `setNombrePropietario`, `setCedulaPropietario`, `setTelefonoPropietario` (`id`, `placa` y `fechaCreacion` no tienen setter público)
- **Utilidad:** `estaCompleto() const`, `static size_t tamano()`, interfaz mínima de persistencia
- **`OperacionesVehiculos`:** `registrar`, `obtenerPorID`, `obtenerPorPlaca`, `buscarPorPropietario`, `actualizar`, `eliminar`, `cantidadRegistrados`, `cantidadActivos`

### `mecanicos/Mecanico` (176 bytes) y `mecanicos/OperacionesMecanicos`
- **Constructores:** `Mecanico()`, `Mecanico(nombre, cedula, especialidad, fechaIngreso)`
- **Getters `const`:** `getId()`, `getNombre()`, `getCedula()`, `getEspecialidad()`, `getFechaIngreso()`, `estaEliminado()`, `getFechaCreacion()`, `getFechaUltimaModificacion()`
- **Setters:** `setNombre`, `setEspecialidad`, `setFechaIngreso` (`id`, `cedula` y `fechaCreacion` no tienen setter público)
- **Utilidad:** `estaCompleto() const`, `static size_t tamano()`, `static bool especialidadValida(const char*)`, interfaz mínima de persistencia
- **`OperacionesMecanicos`:** `registrar`, `obtenerPorID`, `contarOrdenesAbiertas`, `darDeBaja`, `cantidadRegistrados`, `cantidadActivos`

### `repuestos/Repuesto` (208 bytes) y `repuestos/OperacionesRepuestos`
- **Constructores:** `Repuesto()`, `Repuesto(codigo, nombre, marca, precio, stock, stockMinimo)`
- **Getters `const`:** `getId()`, `getCodigo()`, `getNombre()`, `getMarca()`, `getPrecio()`, `getStock()`, `getStockMinimo()`, `estaEliminado()`, `getFechaCreacion()`, `getFechaUltimaModificacion()`
- **Setters y stock:** `setNombre`, `setMarca`, `setPrecio`, `setStock`, `setStockMinimo`, `agregarStock(int)`, `descontarStock(int)`, `estaBajoStock() const` (`id`, `codigo` y `fechaCreacion` no tienen setter público)
- **Utilidad:** `estaCompleto() const`, `static size_t tamano()`, interfaz mínima de persistencia
- **`OperacionesRepuestos`:** `registrar`, `obtenerPorID`, `obtenerPorCodigo`, `buscarPorNombre`, `registrarEntrada`, `cambiarPrecio`, `eliminar`, `cantidadRegistrados`, `cantidadActivos`

### `ordenes/LineaDetalle` (12 bytes), `ordenes/OrdenServicio` (520 bytes) y módulos asociados
- **`LineaDetalle`:** `LineaDetalle()`, `LineaDetalle(idRepuesto, cantidad, precioUnitario)`, `getIdRepuesto()`, `getCantidad()`, `getPrecioUnitario()`, `getSubtotal()`, `setCantidad(int)`, `agregarUnidades(int)`, `setPrecioUnitario(float)`, `estaCompleto()`, `static size_t tamano()`
- **`OrdenServicio`:** `OrdenServicio()`, `OrdenServicio(idVehiculo, idMecanico, kilometrajeIngreso, descripcionFalla)`, getters para todos los campos y `getLinea(int)`, `estaAbierta()`, `estaCerrada()`, `estaAnulada()`, `setDescripcionFalla`, `setKilometrajeIngreso`, `setManoObra`, `buscarIndiceLinea`, `contieneRepuesto`, `agregarLinea`, `quitarLinea`, `calcularTotalRepuestos`, `calcularTotal`, `cerrar`, `anular`, `estaCompleto()`, `static size_t tamano()`, interfaz mínima de persistencia
- **`OperacionesOrdenes`:** `abrir`, `obtenerPorID`, `obtenerVista`, `buscarPorVehiculo`, `cantidadRegistradas`, `agregarRepuesto`, `quitarRepuesto`, `cerrar`, `anular`
- **`Reportes`:** `totalFacturadoVehiculo`, `repuestosMasUsados`, `facturacionMecanico`
- **`Mantenimiento`:** `verificarIntegridad`, `crearBackup`

### `interfaz/Interfaz`
- `explicit Interfaz(bool eco = false);`
- `bool pedirYRegistrarTaller();`
- `void ejecutar(const char* nombreTaller);`

---

## 4. Interfaz mínima que exige `GestorArchivos` a todo `T`

Para que las plantillas de `GestorArchivos` operen sobre cualquier entidad (`Vehiculo`, `Mecanico`, `Repuesto`, `OrdenServicio`) sin conocer su estructura interna ni exponer setters públicos de campos inmutables (`id`, `fechaCreacion`), toda entidad `T` implementa exactamente estos 6 métodos:

1. `int getId() const`: necesario en `guardar` (para retornar el `idAsignado`) y en `sobrescribir` (para validar rango `1..cantidadRegistros` y calcular la posición física en disco `posicionPorID(registro.getId(), T::tamano())`).
2. `bool estaEliminado() const`: necesario en `marcarEliminado` (evita restar dos veces `registrosActivos` en el header si ya estaba eliminado) y en `recorrer(..., soloActivos = true)`.
3. `void inicializarParaPersistencia(int nuevoId, time_t ahora)`: usado por `guardar` al crear un nuevo registro en disco; asigna el `id` correlativo, `eliminado = false`, `fechaCreacion = ahora` y `fechaUltimaModificacion = ahora`.
4. `void registrarModificacion(time_t ahora)`: usado por `sobrescribir` para actualizar `fechaUltimaModificacion` antes de escribir los bytes.
5. `void aplicarBajaLogica(time_t ahora)`: usado por `marcarEliminado` para marcar `eliminado = true` y actualizar `fechaUltimaModificacion`.
6. `static size_t tamano()`: devuelve `sizeof(T)` para calcular offsets (`posicionRegistro`, `posicionPorID`) y el número exacto de bytes a leer/escribir con `read`/`write`.

---

## 5. Ubicación de las reglas de las líneas de la orden (Sección 3.3)

En nuestro diseño binario del Proyecto 2, las líneas de detalle (`LineaDetalle lineas[MAX_LINEAS_ORDEN]` + `int numLineas`) forman parte física del registro `OrdenServicio` (520 bytes fijos). Por eso, todas las reglas propias del detalle —buscar si un repuesto ya está en la orden, acumular unidades conservando el `precioUnitario` histórico original, respetar el límite de `MAX_LINEAS_ORDEN = 20`, eliminar una línea desplazando las posteriores y calcular `calcularTotalRepuestos()` y `calcularTotal()`— viven encapsuladas dentro de la clase **`OrdenServicio`** (`agregarLinea`, `quitarLinea`, `buscarIndiceLinea`, `contieneRepuesto`, `calcularTotalRepuestos`, `calcularTotal`).

Por su parte, **`OperacionesOrdenes`** coordina exclusivamente las reglas entre archivos distintos (verificar que el repuesto exista, esté activo y tenga stock suficiente; descontar el stock en `repuestos.bin` antes de guardar la orden; y devolver el stock tras quitar una línea o anular la orden).

---

## 6. Resultado de la regresión (Caso de Uso 2)

Se ejecutó `./pruebas/ejecutar_pruebas.sh` con las 18 entradas de prueba del Proyecto 2 (`1a`–`10b`) y se compararon todas las salidas mediante `diff -u` contra las salidas de referencia del Proyecto 2 (guardado en `pruebas/diff_v2_v3.txt`).

- **Resultado:** Todas las operaciones, mensajes de error, validaciones, cálculos monetarios, reportes y verificaciones de integridad produjeron salidas **idénticas** al Proyecto 2.
- **Única diferencia observada:** En `salida_7a.txt`, el nombre de la carpeta de respaldo generada por `crearBackup` refleja el minuto de ejecución del reloj del sistema (`backup_2026-12-08_19-18` vs `backup_2026-12-08_19-32`). No existe ninguna diferencia funcional ni de formato.

---

## 7. Verificación de los Casos de Uso 4, 5 y 6

- **Caso de Uso 4 (`std::string` en `Vehiculo`):** Al agregar `std::string extra;` a `Vehiculo`, la compilación se detuvo inmediatamente por ambos `static_assert`:
  ```text
  vehiculos/Vehiculo.hpp:65:32: error: static assertion failed: Vehiculo debe mantener exactamente 288 bytes para compatibilidad con Proyecto 2
  vehiculos/Vehiculo.hpp:65:32: note: the comparison reduces to ‘(320 == 288)’
  vehiculos/Vehiculo.hpp:67:53: error: static assertion failed: Vehiculo debe poder escribirse byte a byte
  ```
- **Caso de Uso 5 (compilación incremental):** Tras `make clean && make`, al modificar únicamente `repuestos/Repuesto.cpp`, `make` recompiló solo `build/repuestos/Repuesto.o` y re-enlazó `./taller_v3` sin tocar el resto de módulos.
- **Caso de Uso 6 (utilidades no instanciables):** Al escribir `Validaciones v;` en `main.cpp`, el compilador rechazó la compilación:
  ```text
  main.cpp:25:18: error: use of deleted function ‘Validaciones::Validaciones()’
  ```

---

## 8. Preguntas de análisis

### 1. ¿Por qué los métodos template deben implementarse en el `.hpp`?
Un template no es código ejecutable compilado por sí mismo, sino una plantilla a partir de la cual el compilador genera código concreto (instanciación) cada vez que un `.cpp` lo invoca con un tipo específico (`Vehiculo`, `Mecanico`, etc.). Al compilar por separado cada unidad de traducción (`.cpp`), si la implementación de un método template está en `GestorArchivos.cpp` y no en `GestorArchivos.hpp`, otros archivos como `OperacionesVehiculos.cpp` solo ven la declaración en el `.hpp` y asumen que el enlazador encontrará la definición; pero al compilar `GestorArchivos.cpp`, nadie le pidió instanciar `contarActivos<Vehiculo>`, por lo que ese símbolo nunca se genera en `GestorArchivos.o`.

Al mover temporalmente `GestorArchivos::contarActivos` a `GestorArchivos.cpp` y compilar, el enlazador falló con:
```text
/usr/bin/ld: build/vehiculos/OperacionesVehiculos.o: in function `OperacionesVehiculos::cantidadActivos(int&)':
vehiculos/OperacionesVehiculos.cpp:103: undefined reference to `Resultado GestorArchivos::contarActivos<Vehiculo>(char const*, int&)'
/usr/bin/ld: build/mecanicos/OperacionesMecanicos.o: in function `OperacionesMecanicos::cantidadActivos(int&)':
mecanicos/OperacionesMecanicos.cpp:86: undefined reference to `Resultado GestorArchivos::contarActivos<Mecanico>(char const*, int&)'
/usr/bin/ld: build/repuestos/OperacionesRepuestos.o: in function `OperacionesRepuestos::cantidadActivos(int&)':
repuestos/OperacionesRepuestos.cpp:132: undefined reference to `Resultado GestorArchivos::contarActivos<Repuesto>(char const*, int&)'
collect2: error: ld returned 1 exit status
```

### 2. Además de `std::string`, otros dos cambios que hacen fallar `std::is_trivially_copyable` y sus consecuencias en `read` / `write`
1. **Agregar un destructor definido por el usuario (por ejemplo, `~Vehiculo() {}`):** aunque esté vacío, el estándar C++ deja de considerar la clase como trivialmente destruible y, por ende, deja de ser `trivially_copyable` (`static assertion failed: Vehiculo debe poder escribirse byte a byte`).
2. **Agregar una función `virtual` (por ejemplo, `virtual void dummy() const {}`):** introduce un puntero oculto a la tabla de métodos virtuales (*vptr*), lo que rompe tanto `std::is_trivially_copyable` como el tamaño exacto de 288 bytes (pasa a 296 bytes en 64 bits).

**¿Qué pasaría con `read` / `write` si se permitieran?**
- Con un `vptr` (función virtual), `write` grabaría en disco una dirección de memoria virtual válida solo en esa ejecución del proceso; al leer el registro en otra ejecución con `read`, se sobrescribiría el `vptr` del objeto con una dirección inválida de un proceso anterior, causando corrupción de memoria o *segmentation fault* al invocar cualquier método virtual.
- Con miembros no triviales (como `std::string` o punteros dinámicos con destructor), `write` copiaría punteros internos a memoria del *heap*; al volver a leer con `read` en otra ejecución, esos punteros apuntarían a direcciones basura o ajenas, provocando fallos de segmentación y doble liberación (*double free*) al destruirse el objeto.

### 3. ¿Por qué la regla "placa única entre los vehículos activos" no puede implementarse en el setter de `Vehiculo`? ¿Dónde la ubicaron?
Un objeto `Vehiculo` solo conoce y protege sus propios atributos en memoria; no tiene acceso al archivo `datos/vehiculos.bin` ni conoce qué otros vehículos existen registrados en disco (además de que las clases de entidad no deben abrir archivos ni consultar otros registros). Por esa razón, la validación de unicidad de placa pertenece al nivel de **operaciones del dominio**, y se ubicó en **`OperacionesVehiculos::registrar`**, que consulta los vehículos activos mediante `OperacionesVehiculos::obtenerPorPlaca` (apoyado en `GestorArchivos::recorrer<Vehiculo>`) antes de guardar el nuevo registro.
