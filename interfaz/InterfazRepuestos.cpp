#include "Interfaz.hpp"
#include "../persistencia/Constantes.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Validaciones.hpp"

#include <iomanip>
#include <iostream>

using namespace std;

void Interfaz::mostrarRepuestoEnLinea(const Repuesto& r) {
    cout << "ID: " << r.getId() << " | " << r.getCodigo() << " | " << r.getNombre();
    if (r.getMarca()[0] != '\0') cout << " (" << r.getMarca() << ")";
    cout << " | $" << fixed << setprecision(2) << r.getPrecio()
         << " | Stock: " << r.getStock() << " (min " << r.getStockMinimo() << ")";
    if (r.estaBajoStock()) cout << "  ** BAJO STOCK **";
    cout << "\n";
}

void Interfaz::registrarRepuestoUI() {
    char codigo[20], nombre[100], marca[50];
    float precio = 0.0f;
    int stock = 0, stockMinimo = 0;

    cout << "\n--- REGISTRAR NUEVO REPUESTO ---\n";
    if (!leerLinea("Codigo: ", codigo, sizeof(codigo))) return;
    if (!leerLinea("Nombre: ", nombre, sizeof(nombre))) return;
    if (!leerLinea("Marca (opcional): ", marca, sizeof(marca))) return;
    if (!leerDecimal("Precio unitario: ", precio)) return;
    if (!leerEntero("Stock inicial: ", stock)) return;
    if (!leerEntero("Stock minimo: ", stockMinimo)) return;

    if (!Validaciones::textoVacio(codigo) && !Validaciones::textoVacio(nombre) &&
        Validaciones::esPrecioValido(precio) && (stock < 0 || stockMinimo < 0)) {
        mostrarError(ERR_STOCK_INVALIDO);
        return;
    }

    Repuesto r(codigo, nombre, marca, precio, stock, stockMinimo);

    int id;
    Resultado res = OperacionesRepuestos::registrar(r, id);
    if (res == EXITO) {
        cout << "Exito! Repuesto " << r.getNombre() << " registrado con el ID #" << id << ".\n";
    } else if (res == ERR_DUPLICADO) {
        cout << "ERROR: ya existe un repuesto activo con el codigo " << r.getCodigo() << ".\n";
    } else {
        mostrarError(res);
    }
}

void Interfaz::listarRepuestosUI() {
    int total;
    Resultado res = OperacionesRepuestos::cantidadRegistrados(total);
    if (res != EXITO) { mostrarError(res); return; }

    cout << "\n--- INVENTARIO DE REPUESTOS ---\n";
    int mostrados = 0;
    for (int id = 1; id <= total; id++) {
        Repuesto r;
        res = OperacionesRepuestos::obtenerPorID(id, r);
        if (res == ERR_ELIMINADO) continue;
        if (res != EXITO) { mostrarError(res); return; }
        mostrarRepuestoEnLinea(r);
        mostrados++;
    }
    if (mostrados == 0) cout << "No hay repuestos registrados.\n";
}

void Interfaz::buscarRepuestoPorIdUI() {
    int id;
    cout << "\n--- BUSCAR REPUESTO POR ID ---\n";
    if (!leerEntero("ID del repuesto: ", id)) return;

    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorID(id, r);
    if (res == EXITO) mostrarRepuestoEnLinea(r);
    else if (res == ERR_ELIMINADO) cout << "El repuesto con ID " << id << " (" << r.getCodigo() << " - " << r.getNombre() << ") fue ELIMINADO.\n";
    else if (res == ERR_NO_EXISTE) cout << "No existe ningun repuesto con el ID " << id << ".\n";
    else mostrarError(res);
}

void Interfaz::buscarRepuestoPorCodigoUI() {
    char codigo[20];
    cout << "\n--- BUSCAR REPUESTO POR CODIGO ---\n";
    if (!leerLinea("Codigo exacto: ", codigo, sizeof(codigo))) return;

    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorCodigo(codigo, r);
    if (res == EXITO) mostrarRepuestoEnLinea(r);
    else if (res == ERR_NO_EXISTE) cout << "No hay ningun repuesto activo con el codigo " << codigo << ".\n";
    else mostrarError(res);
}

void Interfaz::buscarRepuestoPorNombreUI() {
    char texto[100];
    cout << "\n--- BUSCAR REPUESTOS POR NOMBRE ---\n";
    if (!leerLinea("Nombre (o parte): ", texto, sizeof(texto))) return;

    Repuesto resultados[MAX_RESULTADOS_BUSQUEDA];
    int cantidad;
    bool hayMas;
    Resultado res = OperacionesRepuestos::buscarPorNombre(texto, resultados, cantidad, hayMas);
    if (res != EXITO) { mostrarError(res); return; }

    if (cantidad == 0) { cout << "No se encontraron repuestos.\n"; return; }
    for (int i = 0; i < cantidad; i++) mostrarRepuestoEnLinea(resultados[i]);
    if (hayMas) {
        cout << "AVISO: hay mas coincidencias; solo se muestran las primeras " << MAX_RESULTADOS_BUSQUEDA << ".\n";
    }
}

void Interfaz::entradaRepuestoUI() {
    int id, cantidad;
    cout << "\n--- ENTRADA DE MERCANCIA (SUMAR STOCK) ---\n";
    if (!leerEntero("ID del repuesto: ", id)) return;
    if (!leerEntero("Cantidad a ingresar: ", cantidad)) return;

    Resultado res = OperacionesRepuestos::registrarEntrada(id, cantidad);
    if (res != EXITO) { mostrarError(res); return; }

    Repuesto r;
    if (OperacionesRepuestos::obtenerPorID(id, r) == EXITO) {
        cout << "Entrada registrada. " << r.getNombre() << " ahora tiene " << r.getStock() << " unidades.\n";
    }
}

void Interfaz::cambiarPrecioRepuestoUI() {
    int id;
    float nuevoPrecio;
    cout << "\n--- ACTUALIZAR PRECIO DE REPUESTO ---\n";
    if (!leerEntero("ID del repuesto: ", id)) return;
    if (!leerDecimal("Nuevo precio: ", nuevoPrecio)) return;

    Resultado res = OperacionesRepuestos::cambiarPrecio(id, nuevoPrecio);
    if (res == EXITO) cout << "Precio actualizado (las ordenes anteriores conservan su precio historico).\n";
    else mostrarError(res);
}

void Interfaz::eliminarRepuestoUI() {
    int id;
    cout << "\n--- ELIMINAR REPUESTO ---\n";
    if (!leerEntero("ID del repuesto: ", id)) return;

    Repuesto r;
    Resultado res = OperacionesRepuestos::obtenerPorID(id, r);
    if (res == ERR_ELIMINADO) { cout << "El repuesto ya estaba eliminado.\n"; return; }
    if (res != EXITO) { mostrarError(res); return; }

    res = OperacionesRepuestos::eliminar(id);
    if (res == EXITO) cout << "Repuesto " << r.getCodigo() << " - " << r.getNombre() << " eliminado.\n";
    else if (res == ERR_REPUESTO_EN_USO) {
        cout << "ERROR: no se puede eliminar " << r.getCodigo() << " - " << r.getNombre()
             << ": aparece en el detalle de alguna orden de servicio.\n";
    } else mostrarError(res);
}

void Interfaz::menuRepuestos() {
    int opcion = -1;
    do {
        cout << "\n--- INVENTARIO DE REPUESTOS ---\n"
             << "1. Registrar repuesto\n"
             << "2. Listar repuestos\n"
             << "3. Buscar por ID\n"
             << "4. Buscar por codigo\n"
             << "5. Buscar por nombre\n"
             << "6. Entrada de mercancia\n"
             << "7. Cambiar precio\n"
             << "8. Eliminar repuesto\n"
             << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) return;

        switch (opcion) {
            case 1: registrarRepuestoUI(); break;
            case 2: listarRepuestosUI(); break;
            case 3: buscarRepuestoPorIdUI(); break;
            case 4: buscarRepuestoPorCodigoUI(); break;
            case 5: buscarRepuestoPorNombreUI(); break;
            case 6: entradaRepuestoUI(); break;
            case 7: cambiarPrecioRepuestoUI(); break;
            case 8: eliminarRepuestoUI(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}
