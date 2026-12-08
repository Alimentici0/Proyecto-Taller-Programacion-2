// ====================================================================
// presentacion_menu.cpp
// Arranque (primer uso: datos del taller) y menu principal.
// ====================================================================
#include "presentacion.h"
#include "logica_taller.h"

#include <iostream>
#include <cstring>
#include <cstdio>

using namespace std;

// Primer arranque: pide los datos del taller y crea taller.bin
bool pedirYRegistrarTaller() {
    cout << "\n=== PRIMER ARRANQUE: DATOS DEL TALLER ===\n";
    while (true) {
        char nombre[100], rif[20], direccion[200], telefono[20];
        if (!leerLinea("Nombre del taller: ", nombre, sizeof(nombre))) return false;
        if (!leerLinea("RIF: ", rif, sizeof(rif))) return false;
        if (!leerLinea("Direccion: ", direccion, sizeof(direccion))) return false;
        if (!leerLinea("Telefono: ", telefono, sizeof(telefono))) return false;
        Taller t(nombre, rif, direccion, telefono);

        Resultado r = registrarTaller(t);
        if (r == EXITO) {
            cout << "Taller registrado correctamente.\n";
            return true;
        }
        mostrarError(r);
        if (r == ERR_ARCHIVO) return false;
    }
}

void ejecutarMenuPrincipal(const char* nombreTaller) {
    int opcion = -1;
    do {
        char linea[80];
        snprintf(linea, sizeof(linea), "   Taller: %s", nombreTaller);

        cout << "\n";
        imprimirBordeCaja('=');
        imprimirLineaCaja("   SISTEMA DE GESTION DE TALLER");
        imprimirLineaCaja(linea);
        imprimirBordeCaja('=');
        imprimirLineaCaja("1. Gestion de Vehiculos");
        imprimirLineaCaja("2. Gestion de Mecanicos");
        imprimirLineaCaja("3. Inventario de Repuestos");
        imprimirLineaCaja("4. Ordenes de Servicio");
        imprimirLineaCaja("5. Reportes");
        imprimirLineaCaja("6. Mantenimiento");
        imprimirLineaCaja("0. Salir");
        imprimirBordeCaja('=');

        if (!leerEntero("Seleccione una opcion: ", opcion)) return;     // fin de la entrada

        switch (opcion) {
            case 1: menuVehiculos(); break;
            case 2: menuMecanicos(); break;
            case 3: menuRepuestos(); break;
            case 4: menuOrdenes(); break;
            case 5: menuReportes(); break;
            case 6: menuMantenimiento(); break;
            case 0: cout << "Hasta pronto. Los datos quedaron guardados en la carpeta datos/.\n"; break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}
