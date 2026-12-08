#include "OperacionesTaller.hpp"
#include "../persistencia/Constantes.hpp"
#include "../persistencia/GestorArchivos.hpp"

#include <ctime>

bool OperacionesTaller::estaRegistrado() {
    return GestorArchivos::existeArchivo(RUTA_TALLER);
}

Resultado OperacionesTaller::registrar(const Taller& datos) {
    if (!datos.estaCompleto()) return ERR_DATOS_INVALIDOS;

    Taller copia = datos;
    copia.inicializarParaPersistencia(std::time(nullptr));
    return GestorArchivos::guardarRegistroUnico<Taller>(RUTA_TALLER, copia);
}

Resultado OperacionesTaller::cargar(Taller& resultado) {
    return GestorArchivos::leerRegistroUnico<Taller>(RUTA_TALLER, resultado);
}
