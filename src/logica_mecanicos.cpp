#include "logica_mecanicos.h"
#include "../mecanicos/OperacionesMecanicos.hpp"

bool especialidadValida(const char* especialidad) {
    return Mecanico::especialidadValida(especialidad);
}

Resultado registrarMecanico(const Mecanico& datos, int& idAsignado) {
    return OperacionesMecanicos::registrar(datos, idAsignado);
}

Resultado obtenerMecanicoPorID(int id, Mecanico& resultado) {
    return OperacionesMecanicos::obtenerPorID(id, resultado);
}

Resultado contarOrdenesAbiertasDeMecanico(int idMecanico, int& cantidad) {
    return OperacionesMecanicos::contarOrdenesAbiertas(idMecanico, cantidad);
}

Resultado darDeBajaMecanico(int id) {
    return OperacionesMecanicos::darDeBaja(id);
}

Resultado cantidadMecanicosRegistrados(int& total) {
    return OperacionesMecanicos::cantidadRegistrados(total);
}

Resultado cantidadMecanicosActivos(int& activos) {
    return OperacionesMecanicos::cantidadActivos(activos);
}
