#include "logica_taller.h"
#include "../taller/OperacionesTaller.hpp"

bool tallerRegistrado() {
    return OperacionesTaller::estaRegistrado();
}

Resultado registrarTaller(const Taller& datos) {
    return OperacionesTaller::registrar(datos);
}

Resultado cargarTaller(Taller& resultado) {
    return OperacionesTaller::cargar(resultado);
}
