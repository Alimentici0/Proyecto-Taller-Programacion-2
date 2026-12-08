#ifndef OPERACIONES_VEHICULOS_HPP
#define OPERACIONES_VEHICULOS_HPP

#include "Vehiculo.hpp"
#include "../persistencia/Constantes.hpp"
#include "../persistencia/Resultado.hpp"

class OperacionesVehiculos {
public:
    OperacionesVehiculos() = delete;

    static Resultado registrar(const Vehiculo& datos, int& idAsignado);
    static Resultado obtenerPorID(int id, Vehiculo& resultado, long* posicion = nullptr);
    static Resultado obtenerPorPlaca(const char* placa, Vehiculo& resultado);
    static Resultado buscarPorPropietario(const char* texto, Vehiculo resultados[],
                                          int& cantidad, bool& hayMas);
    static Resultado actualizar(int id, const Vehiculo& nuevosDatos);
    static Resultado eliminar(int id);
    static Resultado cantidadRegistrados(int& total);
    static Resultado cantidadActivos(int& activos);
};

#endif
