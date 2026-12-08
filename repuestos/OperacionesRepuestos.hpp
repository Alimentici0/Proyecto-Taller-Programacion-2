#ifndef OPERACIONES_REPUESTOS_HPP
#define OPERACIONES_REPUESTOS_HPP

#include "Repuesto.hpp"
#include "../persistencia/Resultado.hpp"

class OperacionesRepuestos {
public:
    OperacionesRepuestos() = delete;

    static Resultado registrar(const Repuesto& datos, int& idAsignado);
    static Resultado obtenerPorID(int id, Repuesto& resultado);
    static Resultado obtenerPorCodigo(const char* codigo, Repuesto& resultado);
    static Resultado buscarPorNombre(const char* texto, Repuesto resultados[],
                                     int& cantidad, bool& hayMas);
    static Resultado registrarEntrada(int id, int cantidad);
    static Resultado cambiarPrecio(int id, float nuevoPrecio);
    static Resultado eliminar(int id);
    static Resultado cantidadRegistrados(int& total);
    static Resultado cantidadActivos(int& activos);
};

#endif
