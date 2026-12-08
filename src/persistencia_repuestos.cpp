#include "persistencia_repuestos.h"
#include "../persistencia/GestorArchivos.hpp"

Resultado guardarRepuesto(const Repuesto& nuevo, int& idAsignado) {
    return GestorArchivos::guardar<Repuesto>(RUTA_REPUESTOS, nuevo, idAsignado);
}

Resultado leerRepuestoPorID(int id, Repuesto& destino, long* posicionLeida) {
    return GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS, id, destino, posicionLeida);
}

Resultado sobrescribirRepuesto(Repuesto& rep) {
    return GestorArchivos::sobrescribir<Repuesto>(RUTA_REPUESTOS, rep);
}

Resultado marcarRepuestoEliminado(int id) {
    return GestorArchivos::marcarEliminado<Repuesto>(RUTA_REPUESTOS, id);
}

Resultado contarRepuestosActivos(int& cantidad) {
    return GestorArchivos::contarActivos<Repuesto>(RUTA_REPUESTOS, cantidad);
}
