#include "Interfaz.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../ordenes/Mantenimiento.hpp"
#include "../ordenes/Reportes.hpp"

#include <cstdio>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

static string dinero(float valor) {
    char texto[40];
    snprintf(texto, sizeof(texto), "$%.2f", valor);
    return texto;
}

void Interfaz::reporteHistorialVehiculoUI() {
    char placa[10];
    cout << "\n=== REPORTE 1: HISTORIAL DE UN VEHICULO ===\n";
    if (!leerLinea("Placa: ", placa, sizeof(placa))) return;
    mostrarHistorialVehiculo(placa);
}

void Interfaz::reporteRepuestosMasUsadosUI() {
    cout << "\n=== REPORTE 2: REPUESTOS MAS USADOS (ordenes CERRADAS) ===\n";
    FilaRepuestoMasUsado top[TOP_REPUESTOS];
    int cantidad;
    Resultado r = Reportes::repuestosMasUsados(top, cantidad);
    if (r != EXITO) { mostrarError(r); return; }

    if (cantidad == 0) {
        cout << "Todavia no hay repuestos consumidos en ordenes cerradas.\n";
        return;
    }

    cout << left << setw(5) << "Pos" << setw(14) << "Codigo" << setw(34) << "Repuesto" << "Unidades\n";
    cout << string(63, '-') << "\n";
    for (int i = 0; i < cantidad; i++) {
        cout << left << setw(5) << (i + 1) << setw(14) << top[i].codigo
             << setw(34) << top[i].nombre << top[i].unidades << "\n";
    }
}

void Interfaz::reporteFacturacionMecanicosUI() {
    cout << "\n=== REPORTE 3: FACTURACION POR MECANICO (ordenes CERRADAS) ===\n";
    int total;
    Resultado r = OperacionesMecanicos::cantidadRegistrados(total);
    if (r != EXITO) { mostrarError(r); return; }
    if (total == 0) { cout << "No hay mecanicos registrados.\n"; return; }

    cout << left << setw(26) << "Mecanico" << right << setw(9) << "Ordenes"
         << setw(14) << "Mano obra" << setw(14) << "Repuestos" << setw(14) << "Total" << "\n";
    cout << string(77, '-') << "\n";

    float granManoObra = 0, granRepuestos = 0;
    int granOrdenes = 0;
    for (int id = 1; id <= total; id++) {
        FilaFacturacionMecanico fila;
        r = Reportes::facturacionMecanico(id, fila);
        if (r != EXITO) { mostrarError(r); return; }

        char nombre[140];
        snprintf(nombre, sizeof(nombre), "%s%s", fila.nombre, fila.deBaja ? " (baja)" : "");
        cout << left << setw(26) << nombre << right << setw(9) << fila.ordenesCerradas
             << setw(14) << dinero(fila.totalManoObra) << setw(14) << dinero(fila.totalRepuestos)
             << setw(14) << dinero(fila.totalManoObra + fila.totalRepuestos) << "\n";
        granOrdenes += fila.ordenesCerradas;
        granManoObra += fila.totalManoObra;
        granRepuestos += fila.totalRepuestos;
    }
    cout << string(77, '-') << "\n";
    cout << left << setw(26) << "TOTAL TALLER" << right << setw(9) << granOrdenes
         << setw(14) << dinero(granManoObra) << setw(14) << dinero(granRepuestos)
         << setw(14) << dinero(granManoObra + granRepuestos) << "\n";
}

void Interfaz::menuReportes() {
    int opcion = -1;
    do {
        cout << "\n--- REPORTES ---\n"
             << "1. Historial de un vehiculo\n"
             << "2. Repuestos mas usados (top 10)\n"
             << "3. Facturacion por mecanico\n"
             << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) return;

        switch (opcion) {
            case 1: reporteHistorialVehiculoUI(); break;
            case 2: reporteRepuestosMasUsadosUI(); break;
            case 3: reporteFacturacionMecanicosUI(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}

void Interfaz::verificarIntegridadUI() {
    cout << "\n--- VERIFICACION DE INTEGRIDAD ---\n";
    ReporteIntegridad rep;
    Resultado r = Mantenimiento::verificarIntegridad(rep);
    if (r != EXITO) { mostrarError(r); return; }

    for (int i = 0; i < rep.mensajesGuardados; i++) cout << rep.mensajes[i] << "\n";
    if (rep.totalProblemas > rep.mensajesGuardados) {
        cout << "... y " << (rep.totalProblemas - rep.mensajesGuardados) << " problema(s) mas no listados.\n";
    }
    if (rep.totalProblemas == 0) cout << "No se encontraron problemas.\n";

    cout << "\n";
    imprimirBordeCaja('=');
    imprimirLineaCaja("   VERIFICACION DE INTEGRIDAD");
    imprimirBordeCaja('=');

    auto imprimirContador = [&](const char* etiqueta, int valor) {
        char linea[60];
        snprintf(linea, sizeof(linea), "%s %d", etiqueta, valor);
        imprimirLineaCaja(linea);
    };

    imprimirContador("Vehiculos verificados:  ", rep.vehiculosVerificados);
    imprimirContador("Mecanicos verificados:  ", rep.mecanicosVerificados);
    imprimirContador("Repuestos verificados:  ", rep.repuestosVerificados);
    imprimirContador("Ordenes verificadas:    ", rep.ordenesVerificadas);
    imprimirContador("Problemas encontrados:  ", rep.totalProblemas);
    imprimirBordeCaja('=');
}

void Interfaz::crearBackupUI() {
    cout << "\n--- CREAR BACKUP ---\n";
    char ruta[100];
    Resultado r = Mantenimiento::crearBackup(ruta, sizeof(ruta));
    if (r == EXITO) cout << "Backup creado en la carpeta " << ruta << "/ (copia de todos los archivos .bin).\n";
    else { mostrarError(r); cout << "El backup quedo incompleto en " << ruta << "/.\n"; }
}

void Interfaz::menuMantenimiento() {
    int opcion = -1;
    do {
        cout << "\n--- MANTENIMIENTO ---\n"
             << "1. Verificar integridad de los datos\n"
             << "2. Crear backup\n"
             << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) return;

        switch (opcion) {
            case 1: verificarIntegridadUI(); break;
            case 2: crearBackupUI(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}
