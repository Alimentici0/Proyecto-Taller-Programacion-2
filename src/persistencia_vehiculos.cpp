#include "persistencia_vehiculos.h"
#include "../persistencia/GestorArchivos.hpp"

Resultado guardarVehiculo(const Vehiculo& nuevo, int& idAsignado) {
    return GestorArchivos::guardar<Vehiculo>(RUTA_VEHICULOS, nuevo, idAsignado);
}

Resultado leerVehiculoPorID(int id, Vehiculo& destino, long* posicionLeida) {
    return GestorArchivos::leerPorID<Vehiculo>(RUTA_VEHICULOS, id, destino, posicionLeida);
}

Resultado sobrescribirVehiculo(Vehiculo& v) {
    return GestorArchivos::sobrescribir<Vehiculo>(RUTA_VEHICULOS, v);
}

Resultado marcarVehiculoEliminado(int id) {
    return GestorArchivos::marcarEliminado<Vehiculo>(RUTA_VEHICULOS, id);
}

Resultado contarVehiculosActivos(int& cantidad) {
    return GestorArchivos::contarActivos<Vehiculo>(RUTA_VEHICULOS, cantidad);
}
