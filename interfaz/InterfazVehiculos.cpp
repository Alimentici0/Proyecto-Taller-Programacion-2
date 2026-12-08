#include "Interfaz.hpp"
#include "../persistencia/ArchivoHeader.hpp"
#include "../persistencia/Constantes.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../vehiculos/Vehiculo.hpp"

#include <cstdlib>
#include <iostream>

using namespace std;

void Interfaz::mostrarVehiculo(const Vehiculo& v) {
    cout << "  ID: " << v.getId() << " | Placa: " << v.getPlaca() << "\n"
         << "  Vehiculo: " << v.getMarca() << " " << v.getModelo()
         << " (" << v.getAnio() << ") | Km: " << v.getKilometraje() << "\n"
         << "  Propietario: " << v.getNombrePropietario()
         << " | Cedula: " << v.getCedulaPropietario()
         << " | Telefono: " << v.getTelefonoPropietario() << "\n";
}

void Interfaz::mostrarVehiculoEnLinea(const Vehiculo& v) {
    cout << "ID: " << v.getId() << " | Placa: " << v.getPlaca()
         << " | " << v.getMarca() << " " << v.getModelo()
         << " | Anio: " << v.getAnio() << " | Km: " << v.getKilometraje()
         << " | Propietario: " << v.getNombrePropietario() << "\n";
}

void Interfaz::registrarVehiculoUI() {
    char placa[10], marca[50], modelo[50];
    int anio = 0, kilometraje = 0;
    char propietario[100], cedula[20], telefono[20];

    cout << "\n--- REGISTRAR NUEVO VEHICULO ---\n";
    if (!leerLinea("Placa: ", placa, sizeof(placa))) return;
    if (!leerLinea("Marca: ", marca, sizeof(marca))) return;
    if (!leerLinea("Modelo: ", modelo, sizeof(modelo))) return;
    if (!leerEntero("Anio: ", anio)) return;
    if (!leerEntero("Kilometraje: ", kilometraje)) return;
    if (!leerLinea("Nombre del propietario: ", propietario, sizeof(propietario))) return;
    if (!leerLinea("Cedula del propietario: ", cedula, sizeof(cedula))) return;
    if (!leerLinea("Telefono del propietario: ", telefono, sizeof(telefono))) return;

    if (kilometraje < 0) {
        mostrarError(ERR_KILOMETRAJE_INVALIDO);
        return;
    }

    Vehiculo v(placa, marca, modelo, anio, kilometraje, propietario, cedula, telefono);

    int id;
    Resultado r = OperacionesVehiculos::registrar(v, id);
    if (r == EXITO) {
        cout << "Exito! Vehiculo " << v.getMarca() << " " << v.getModelo()
             << " registrado con el ID #" << id << ".\n";
    } else if (r == ERR_DUPLICADO) {
        cout << "ERROR: ya existe un vehiculo activo con la placa " << v.getPlaca() << ".\n";
    } else {
        mostrarError(r);
    }
}

void Interfaz::listarVehiculosUI() {
    int total;
    Resultado r = OperacionesVehiculos::cantidadRegistrados(total);
    if (r != EXITO) { mostrarError(r); return; }

    int mostrados = 0;
    cout << "\n--- LISTA DE VEHICULOS REGISTRADOS ---\n";
    for (int id = 1; id <= total; id++) {
        Vehiculo v;
        r = OperacionesVehiculos::obtenerPorID(id, v);
        if (r == ERR_ELIMINADO) continue;
        if (r != EXITO) { mostrarError(r); return; }
        mostrarVehiculoEnLinea(v);
        mostrados++;
    }
    if (mostrados == 0) cout << "No hay vehiculos registrados.\n";
    else cout << "Total: " << mostrados << " vehiculo(s).\n";
}

void Interfaz::buscarVehiculoPorIdUI() {
    int id;
    cout << "\n--- BUSCAR VEHICULO POR ID ---\n";
    if (!leerEntero("ID del vehiculo: ", id)) return;

    Vehiculo v;
    long posicion = -1;
    Resultado r = OperacionesVehiculos::obtenerPorID(id, v, &posicion);

    if (MODO_DEPURACION && posicion >= 0) {
        cout << "[DEPURACION] Registro leido directamente en el byte " << posicion
             << " = " << sizeof(ArchivoHeader) << " + (" << id << " - 1) * " << Vehiculo::tamano()
             << " (sin recorrer el archivo)\n";
    }

    if (r == EXITO) {
        mostrarVehiculo(v);
    } else if (r == ERR_ELIMINADO) {
        cout << "El vehiculo con ID " << id << " (placa " << v.getPlaca()
             << ", " << v.getMarca() << " " << v.getModelo()
             << ") fue ELIMINADO.\n";
    } else if (r == ERR_NO_EXISTE) {
        cout << "No existe ningun vehiculo con el ID " << id << ".\n";
    } else {
        mostrarError(r);
    }
}

void Interfaz::buscarVehiculoPorPlacaUI() {
    char placa[10];
    cout << "\n--- BUSCAR VEHICULO POR PLACA ---\n";
    if (!leerLinea("Placa exacta: ", placa, sizeof(placa))) return;

    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, v);
    if (r == EXITO) mostrarVehiculo(v);
    else if (r == ERR_NO_EXISTE) cout << "No hay ningun vehiculo activo con la placa " << placa << ".\n";
    else mostrarError(r);
}

void Interfaz::buscarVehiculoPorPropietarioUI() {
    char texto[100];
    cout << "\n--- BUSCAR VEHICULOS POR PROPIETARIO ---\n";
    if (!leerLinea("Nombre (o parte del nombre): ", texto, sizeof(texto))) return;

    Vehiculo resultados[MAX_RESULTADOS_BUSQUEDA];
    int cantidad;
    bool hayMas;
    Resultado r = OperacionesVehiculos::buscarPorPropietario(texto, resultados, cantidad, hayMas);
    if (r != EXITO) { mostrarError(r); return; }

    if (cantidad == 0) {
        cout << "No se encontraron vehiculos con ese propietario.\n";
        return;
    }
    for (int i = 0; i < cantidad; i++) mostrarVehiculoEnLinea(resultados[i]);
    cout << cantidad << " resultado(s).\n";
    if (hayMas) {
        cout << "AVISO: hay mas coincidencias; solo se muestran las primeras " << MAX_RESULTADOS_BUSQUEDA
             << ". Escriba una busqueda mas especifica.\n";
    }
}

void Interfaz::actualizarVehiculoUI() {
    int id;
    cout << "\n--- ACTUALIZAR VEHICULO ---\n";
    if (!leerEntero("ID del vehiculo: ", id)) return;

    Vehiculo actual;
    Resultado r = OperacionesVehiculos::obtenerPorID(id, actual);
    if (r == ERR_ELIMINADO) { cout << "El vehiculo con ID " << id << " fue ELIMINADO; no se puede actualizar.\n"; return; }
    if (r != EXITO) { mostrarError(r); return; }

    mostrarVehiculo(actual);
    cout << "(Deje vacio para mantener el valor actual. La placa, el kilometraje y el ID no se modifican.)\n";

    Vehiculo nuevo = actual;
    char texto[100];
    if (!leerLinea("Marca: ", texto, sizeof(texto))) return;
    if (!Validaciones::textoVacio(texto)) nuevo.setMarca(texto);
    if (!leerLinea("Modelo: ", texto, sizeof(texto))) return;
    if (!Validaciones::textoVacio(texto)) nuevo.setModelo(texto);
    if (!leerLinea("Anio: ", texto, sizeof(texto))) return;
    if (!Validaciones::textoVacio(texto)) {
        if (!nuevo.setAnio(atoi(texto))) {
            mostrarError(ERR_ANIO_INVALIDO);
            return;
        }
    }
    if (!leerLinea("Nombre del propietario: ", texto, sizeof(texto))) return;
    if (!Validaciones::textoVacio(texto)) nuevo.setNombrePropietario(texto);
    if (!leerLinea("Cedula del propietario: ", texto, sizeof(texto))) return;
    if (!Validaciones::textoVacio(texto)) nuevo.setCedulaPropietario(texto);
    if (!leerLinea("Telefono del propietario: ", texto, sizeof(texto))) return;
    if (!Validaciones::textoVacio(texto)) nuevo.setTelefonoPropietario(texto);

    r = OperacionesVehiculos::actualizar(id, nuevo);
    if (r == EXITO) cout << "Vehiculo actualizado.\n";
    else mostrarError(r);
}

void Interfaz::eliminarVehiculoUI() {
    int id;
    cout << "\n--- ELIMINAR VEHICULO ---\n";
    if (!leerEntero("ID del vehiculo: ", id)) return;

    Vehiculo v;
    Resultado r = OperacionesVehiculos::obtenerPorID(id, v);
    if (r == ERR_ELIMINADO) { cout << "El vehiculo con ID " << id << " ya estaba eliminado.\n"; return; }
    if (r != EXITO) { mostrarError(r); return; }

    r = OperacionesVehiculos::eliminar(id);
    if (r == EXITO) {
        cout << "Vehiculo " << v.getMarca() << " " << v.getModelo()
             << " (placa " << v.getPlaca() << ") eliminado.\n";
    } else if (r == ERR_TIENE_ORDENES) {
        cout << "ERROR: no se puede eliminar el vehiculo " << v.getMarca() << " " << v.getModelo()
             << " (placa " << v.getPlaca() << "): tiene ordenes de servicio registradas.\n";
    } else {
        mostrarError(r);
    }
}

void Interfaz::menuVehiculos() {
    int opcion = -1;
    do {
        cout << "\n--- GESTION DE VEHICULOS ---\n"
             << "1. Registrar vehiculo\n"
             << "2. Listar vehiculos\n"
             << "3. Buscar por ID\n"
             << "4. Buscar por placa\n"
             << "5. Buscar por propietario\n"
             << "6. Actualizar vehiculo\n"
             << "7. Eliminar vehiculo\n"
             << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) return;

        switch (opcion) {
            case 1: registrarVehiculoUI(); break;
            case 2: listarVehiculosUI(); break;
            case 3: buscarVehiculoPorIdUI(); break;
            case 4: buscarVehiculoPorPlacaUI(); break;
            case 5: buscarVehiculoPorPropietarioUI(); break;
            case 6: actualizarVehiculoUI(); break;
            case 7: eliminarVehiculoUI(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}
