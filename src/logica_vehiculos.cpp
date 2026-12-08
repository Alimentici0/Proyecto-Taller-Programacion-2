#include "logica_vehiculos.h"
#include "../vehiculos/OperacionesVehiculos.hpp"

Resultado registrarVehiculo(const Vehiculo& datos, int& idAsignado) {
    return OperacionesVehiculos::registrar(datos, idAsignado);
}

Resultado obtenerVehiculoPorID(int id, Vehiculo& resultado, long* posicion) {
    return OperacionesVehiculos::obtenerPorID(id, resultado, posicion);
}

Resultado obtenerVehiculoPorPlaca(const char* placa, Vehiculo& resultado) {
    return OperacionesVehiculos::obtenerPorPlaca(placa, resultado);
}

Resultado buscarVehiculosPorPropietario(const char* texto, Vehiculo resultados[],
                                        int& cantidad, bool& hayMas) {
    return OperacionesVehiculos::buscarPorPropietario(texto, resultados, cantidad, hayMas);
}

Resultado cantidadVehiculosRegistrados(int& total) {
    return OperacionesVehiculos::cantidadRegistrados(total);
}

Resultado cantidadVehiculosActivos(int& activos) {
    return OperacionesVehiculos::cantidadActivos(activos);
}

Resultado actualizarVehiculo(int id, const Vehiculo& nuevosDatos) {
    return OperacionesVehiculos::actualizar(id, nuevosDatos);
}

Resultado eliminarVehiculo(int id) {
    return OperacionesVehiculos::eliminar(id);
}
