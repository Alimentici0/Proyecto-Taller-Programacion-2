#include "persistencia_taller.h"
#include "../persistencia/GestorArchivos.hpp"

#include <ctime>

bool existeTallerGuardado() {
    return GestorArchivos::existeArchivo(RUTA_TALLER);
}

Resultado guardarTaller(const Taller& datos) {
    Taller copia = datos;
    copia.inicializarParaPersistencia(time(nullptr));
    return GestorArchivos::guardarRegistroUnico<Taller>(RUTA_TALLER, copia);
}

Resultado leerTaller(Taller& destino) {
    return GestorArchivos::leerRegistroUnico<Taller>(RUTA_TALLER, destino);
}
