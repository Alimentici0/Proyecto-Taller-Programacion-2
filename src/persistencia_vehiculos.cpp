#include "persistencia_vehiculos.h"

#include <fstream>
#include <ctime>

using namespace std;

Resultado guardarVehiculo(const Vehiculo& nuevo, int& idAsignado) {
    ArchivoHeader h;
    Resultado r = leerHeader(RUTA_VEHICULOS, h);
    if (r != EXITO) return r;

    Vehiculo v = nuevo;
    v.inicializarParaPersistencia(h.proximoID, time(nullptr));

    fstream f(RUTA_VEHICULOS, ios::in | ios::out | ios::binary);
    if (!f) return ERR_ARCHIVO;
    f.seekp(posicionRegistro(h.cantidadRegistros, Vehiculo::tamano()));
    f.write(reinterpret_cast<const char*>(&v), Vehiculo::tamano());
    f.flush();
    if (!f) return ERR_ARCHIVO;
    f.close();

    h.cantidadRegistros++;
    h.registrosActivos++;
    h.proximoID++;
    r = actualizarHeader(RUTA_VEHICULOS, h);
    if (r != EXITO) return r;

    idAsignado = v.getId();
    return EXITO;
}

Resultado leerVehiculoPorID(int id, Vehiculo& destino, long* posicionLeida) {
    ArchivoHeader h;
    Resultado r = leerHeader(RUTA_VEHICULOS, h);
    if (r != EXITO) return r;

    if (id < 1 || id > h.cantidadRegistros) return ERR_NO_EXISTE;

    ifstream f(RUTA_VEHICULOS, ios::binary);
    if (!f) return ERR_ARCHIVO;

    long posicion = posicionPorID(id, Vehiculo::tamano());
    f.seekg(posicion);
    f.read(reinterpret_cast<char*>(&destino), Vehiculo::tamano());
    if (!f) return ERR_ARCHIVO;

    if (posicionLeida) *posicionLeida = posicion;
    return EXITO;
}

Resultado sobrescribirVehiculo(Vehiculo& v) {
    ArchivoHeader h;
    Resultado r = leerHeader(RUTA_VEHICULOS, h);
    if (r != EXITO) return r;
    if (v.getId() < 1 || v.getId() > h.cantidadRegistros) return ERR_NO_EXISTE;

    v.registrarModificacion(time(nullptr));

    fstream f(RUTA_VEHICULOS, ios::in | ios::out | ios::binary);
    if (!f) return ERR_ARCHIVO;
    f.seekp(posicionPorID(v.getId(), Vehiculo::tamano()));
    f.write(reinterpret_cast<const char*>(&v), Vehiculo::tamano());
    f.flush();
    return f ? EXITO : ERR_ARCHIVO;
}

Resultado marcarVehiculoEliminado(int id) {
    Vehiculo v;
    Resultado r = leerVehiculoPorID(id, v);
    if (r != EXITO) return r;
    if (v.estaEliminado()) return ERR_ELIMINADO;

    v.aplicarBajaLogica(time(nullptr));
    r = sobrescribirVehiculo(v);
    if (r != EXITO) return r;

    ArchivoHeader h;
    r = leerHeader(RUTA_VEHICULOS, h);
    if (r != EXITO) return r;
    h.registrosActivos--;
    return actualizarHeader(RUTA_VEHICULOS, h);
}

Resultado contarVehiculosActivos(int& cantidad) {
    ArchivoHeader h;
    Resultado r = leerHeader(RUTA_VEHICULOS, h);
    if (r != EXITO) return r;
    cantidad = h.registrosActivos;
    return EXITO;
}
