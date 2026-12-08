#ifndef LOGICA_ORDENES_H
#define LOGICA_ORDENES_H

#include "../ordenes/OperacionesOrdenes.hpp"

Resultado abrirOrden(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                     const char* descripcionFalla, int& idOrden);
Resultado obtenerOrdenPorID(int id, OrdenServicio& resultado);
Resultado obtenerVistaOrden(int id, VistaOrden& vista);
float calcularTotalRepuestos(const OrdenServicio& orden);
float calcularTotalOrden(const OrdenServicio& orden);
Resultado buscarOrdenesDeVehiculo(int idVehiculo, int ids[], int maximo,
                                  int& cantidad, bool& hayMas);
Resultado cantidadOrdenesRegistradas(int& total);
Resultado agregarRepuestoAOrden(int idOrden, int idRepuesto, int cantidad);
Resultado quitarRepuestoDeOrden(int idOrden, int idRepuesto);
Resultado cerrarOrden(int idOrden, float manoObra);
Resultado anularOrden(int idOrden);

#endif
