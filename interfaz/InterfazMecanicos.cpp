#include "Interfaz.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"

#include <iostream>

using namespace std;

void Interfaz::mostrarMecanico(const Mecanico& m, bool deBaja) {
    cout << "  ID: " << m.getId() << " | " << m.getNombre()
         << (deBaja ? "  [DADO DE BAJA]" : "") << "\n"
         << "  Cedula: " << m.getCedula() << " | Especialidad: " << m.getEspecialidad()
         << " | Ingreso: " << m.getFechaIngreso() << "\n";
}

void Interfaz::registrarMecanicoUI() {
    char nombre[100], cedula[20], especialidad[20], fechaIngreso[11];
    cout << "\n--- REGISTRAR NUEVO MECANICO ---\n";
    if (!leerLinea("Nombre: ", nombre, sizeof(nombre))) return;
    if (!leerLinea("Cedula: ", cedula, sizeof(cedula))) return;
    if (!leerLinea("Especialidad (MOTOR/FRENOS/ELECTRICIDAD/SUSPENSION/GENERAL): ",
                   especialidad, sizeof(especialidad))) return;
    if (!leerLinea("Fecha de ingreso (AAAA-MM-DD): ", fechaIngreso, sizeof(fechaIngreso))) return;

    Mecanico m(nombre, cedula, especialidad, fechaIngreso);

    int id;
    Resultado r = OperacionesMecanicos::registrar(m, id);
    if (r == EXITO) {
        cout << "Exito! Mecanico " << m.getNombre() << " registrado con el ID #" << id << ".\n";
    } else if (r == ERR_DUPLICADO) {
        cout << "ERROR: ya existe un mecanico con la cedula " << m.getCedula() << ".\n";
    } else {
        mostrarError(r);
    }
}

void Interfaz::listarMecanicosUI() {
    int total;
    Resultado r = OperacionesMecanicos::cantidadRegistrados(total);
    if (r != EXITO) { mostrarError(r); return; }

    cout << "\n--- LISTA DE MECANICOS ---\n";
    int mostrados = 0;
    for (int id = 1; id <= total; id++) {
        Mecanico m;
        r = OperacionesMecanicos::obtenerPorID(id, m);
        if (r != EXITO && r != ERR_ELIMINADO) { mostrarError(r); return; }

        cout << "ID: " << m.getId() << " | " << m.getNombre() << " | Cedula: " << m.getCedula()
             << " | " << m.getEspecialidad() << " | Ingreso: " << m.getFechaIngreso();
        if (r == ERR_ELIMINADO) {
            cout << " | [DADO DE BAJA]";
        } else {
            int abiertas;
            if (OperacionesMecanicos::contarOrdenesAbiertas(id, abiertas) == EXITO) {
                cout << " | Ordenes abiertas: " << abiertas;
            }
        }
        cout << "\n";
        mostrados++;
    }
    if (mostrados == 0) cout << "No hay mecanicos registrados.\n";
}

void Interfaz::buscarMecanicoPorIdUI() {
    int id;
    cout << "\n--- BUSCAR MECANICO POR ID ---\n";
    if (!leerEntero("ID del mecanico: ", id)) return;

    Mecanico m;
    Resultado r = OperacionesMecanicos::obtenerPorID(id, m);
    if (r == EXITO) mostrarMecanico(m, false);
    else if (r == ERR_ELIMINADO) mostrarMecanico(m, true);
    else if (r == ERR_NO_EXISTE) cout << "No existe ningun mecanico con el ID " << id << ".\n";
    else mostrarError(r);
}

void Interfaz::darDeBajaMecanicoUI() {
    int id;
    cout << "\n--- DAR DE BAJA A UN MECANICO ---\n";
    if (!leerEntero("ID del mecanico: ", id)) return;

    Mecanico m;
    Resultado r = OperacionesMecanicos::obtenerPorID(id, m);
    if (r == ERR_ELIMINADO) { cout << "El mecanico " << m.getNombre() << " ya estaba dado de baja.\n"; return; }
    if (r != EXITO) { mostrarError(r); return; }

    r = OperacionesMecanicos::darDeBaja(id);
    if (r == EXITO) {
        cout << "Mecanico " << m.getNombre() << " dado de baja. Su historial de ordenes se conserva.\n";
    } else if (r == ERR_TIENE_ORDENES_ABIERTAS) {
        int abiertas = 0;
        OperacionesMecanicos::contarOrdenesAbiertas(id, abiertas);
        cout << "ERROR: no se puede dar de baja a " << m.getNombre() << ": tiene " << abiertas
             << " orden(es) ABIERTA(S). Cierrelas o anulelas primero.\n";
    } else {
        mostrarError(r);
    }
}

void Interfaz::menuMecanicos() {
    int opcion = -1;
    do {
        cout << "\n--- GESTION DE MECANICOS ---\n"
             << "1. Registrar mecanico\n"
             << "2. Listar mecanicos\n"
             << "3. Buscar por ID\n"
             << "4. Dar de baja\n"
             << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) return;

        switch (opcion) {
            case 1: registrarMecanicoUI(); break;
            case 2: listarMecanicosUI(); break;
            case 3: buscarMecanicoPorIdUI(); break;
            case 4: darDeBajaMecanicoUI(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}
