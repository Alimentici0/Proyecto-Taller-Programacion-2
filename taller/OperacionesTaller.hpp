#ifndef OPERACIONES_TALLER_HPP
#define OPERACIONES_TALLER_HPP

#include "Taller.hpp"
#include "../persistencia/Resultado.hpp"

class OperacionesTaller {
public:
    OperacionesTaller() = delete;

    static bool estaRegistrado();
    static Resultado registrar(const Taller& datos);
    static Resultado cargar(Taller& resultado);
};

#endif
