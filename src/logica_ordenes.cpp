#include "logica_ordenes.h"

Resultado abrirOrden(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                     const char* descripcionFalla, int& idOrden) {
    return OperacionesOrdenes::abrir(idVehiculo, idMecanico, kilometrajeIngreso,
                                     descripcionFalla, idOrden);
}

Resultado obtenerOrdenPorID(int id, OrdenServicio& resultado) {
    return OperacionesOrdenes::obtenerPorID(id, resultado);
}

Resultado obtenerVistaOrden(int id, VistaOrden& vista) {
    return OperacionesOrdenes::obtenerVista(id, vista);
}

float calcularTotalRepuestos(const OrdenServicio& orden) {
    return orden.calcularTotalRepuestos();
}

float calcularTotalOrden(const OrdenServicio& orden) {
    return orden.calcularTotal();
}

Resultado buscarOrdenesDeVehiculo(int idVehiculo, int ids[], int maximo,
                                  int& cantidad, bool& hayMas) {
    return OperacionesOrdenes::buscarPorVehiculo(idVehiculo, ids, maximo, cantidad, hayMas);
}

Resultado cantidadOrdenesRegistradas(int& total) {
    return OperacionesOrdenes::cantidadRegistradas(total);
}

Resultado agregarRepuestoAOrden(int idOrden, int idRepuesto, int cantidad) {
    return OperacionesOrdenes::agregarRepuesto(idOrden, idRepuesto, cantidad);
}

Resultado quitarRepuestoDeOrden(int idOrden, int idRepuesto) {
    return OperacionesOrdenes::quitarRepuesto(idOrden, idRepuesto);
}

Resultado cerrarOrden(int idOrden, float manoObra) {
    return OperacionesOrdenes::cerrar(idOrden, manoObra);
}

Resultado anularOrden(int idOrden) {
    return OperacionesOrdenes::anular(idOrden);
}
