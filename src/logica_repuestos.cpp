#include "logica_repuestos.h"
#include "../repuestos/OperacionesRepuestos.hpp"

Resultado cantidadRepuestosRegistrados(int& total) {
    return OperacionesRepuestos::cantidadRegistrados(total);
}

Resultado cantidadRepuestosActivos(int& activos) {
    return OperacionesRepuestos::cantidadActivos(activos);
}

bool repuestoBajoStock(const Repuesto& repuesto) {
    return repuesto.estaBajoStock();
}

Resultado registrarRepuesto(const Repuesto& datos, int& idAsignado) {
    return OperacionesRepuestos::registrar(datos, idAsignado);
}

Resultado obtenerRepuestoPorID(int id, Repuesto& resultado) {
    return OperacionesRepuestos::obtenerPorID(id, resultado);
}

Resultado obtenerRepuestoPorCodigo(const char* codigo, Repuesto& resultado) {
    return OperacionesRepuestos::obtenerPorCodigo(codigo, resultado);
}

Resultado buscarRepuestosPorNombre(const char* texto, Repuesto resultados[],
                                   int& cantidad, bool& hayMas) {
    return OperacionesRepuestos::buscarPorNombre(texto, resultados, cantidad, hayMas);
}

Resultado registrarEntradaRepuesto(int id, int cantidad) {
    return OperacionesRepuestos::registrarEntrada(id, cantidad);
}

Resultado cambiarPrecioRepuesto(int id, float nuevoPrecio) {
    return OperacionesRepuestos::cambiarPrecio(id, nuevoPrecio);
}

Resultado eliminarRepuesto(int id) {
    return OperacionesRepuestos::eliminar(id);
}
