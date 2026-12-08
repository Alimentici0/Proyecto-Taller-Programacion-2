#ifndef OPERACIONES_MECANICOS_HPP
#define OPERACIONES_MECANICOS_HPP

#include "Mecanico.hpp"
#include "../persistencia/Resultado.hpp"

class OperacionesMecanicos {
public:
    OperacionesMecanicos() = delete;

    static Resultado registrar(const Mecanico& datos, int& idAsignado);
    static Resultado obtenerPorID(int id, Mecanico& resultado);
    static Resultado contarOrdenesAbiertas(int idMecanico, int& cantidad);
    static Resultado darDeBaja(int id);
    static Resultado cantidadRegistrados(int& total);
    static Resultado cantidadActivos(int& activos);
};

#endif
