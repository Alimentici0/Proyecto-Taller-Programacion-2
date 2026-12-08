#include "persistencia_mecanicos.h"
#include "../persistencia/GestorArchivos.hpp"

Resultado guardarMecanico(const Mecanico& nuevo, int& idAsignado) {
    return GestorArchivos::guardar<Mecanico>(RUTA_MECANICOS, nuevo, idAsignado);
}

Resultado leerMecanicoPorID(int id, Mecanico& destino, long* posicionLeida) {
    return GestorArchivos::leerPorID<Mecanico>(RUTA_MECANICOS, id, destino, posicionLeida);
}

Resultado sobrescribirMecanico(Mecanico& m) {
    return GestorArchivos::sobrescribir<Mecanico>(RUTA_MECANICOS, m);
}

Resultado marcarMecanicoEliminado(int id) {
    return GestorArchivos::marcarEliminado<Mecanico>(RUTA_MECANICOS, id);
}

Resultado contarMecanicosActivos(int& cantidad) {
    return GestorArchivos::contarActivos<Mecanico>(RUTA_MECANICOS, cantidad);
}
