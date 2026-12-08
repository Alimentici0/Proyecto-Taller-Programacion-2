#include "persistencia_ordenes.h"
#include "../persistencia/GestorArchivos.hpp"

Resultado guardarOrden(const OrdenServicio& nueva, int& idAsignado) {
    return GestorArchivos::guardar<OrdenServicio>(RUTA_ORDENES, nueva, idAsignado);
}

Resultado leerOrdenPorID(int id, OrdenServicio& destino, long* posicionLeida) {
    return GestorArchivos::leerPorID<OrdenServicio>(RUTA_ORDENES, id, destino, posicionLeida);
}

Resultado sobrescribirOrden(OrdenServicio& o) {
    return GestorArchivos::sobrescribir<OrdenServicio>(RUTA_ORDENES, o);
}
