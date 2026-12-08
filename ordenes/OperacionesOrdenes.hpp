#ifndef OPERACIONES_ORDENES_HPP
#define OPERACIONES_ORDENES_HPP

#include "OrdenServicio.hpp"
#include "../persistencia/Resultado.hpp"

const int MAX_HISTORIAL_VEHICULO = 50;

struct VistaOrden {
    OrdenServicio orden;
    bool  vehiculoEncontrado;
    char  placa[10];
    char  descripcionVehiculo[110];
    char  propietario[100];
    bool  mecanicoEncontrado;
    char  nombreMecanico[100];
    bool  mecanicoDeBaja;
    float totalRepuestos;
    float total;
};

class OperacionesOrdenes {
public:
    OperacionesOrdenes() = delete;

    static Resultado abrir(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                           const char* descripcionFalla, int& idOrden);
    static Resultado obtenerPorID(int id, OrdenServicio& resultado);
    static Resultado obtenerVista(int id, VistaOrden& vista);
    static Resultado buscarPorVehiculo(int idVehiculo, int ids[], int maximo,
                                       int& cantidad, bool& hayMas);
    static Resultado cantidadRegistradas(int& total);

    static Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad);
    static Resultado quitarRepuesto(int idOrden, int idRepuesto);
    static Resultado cerrar(int idOrden, float manoObra);
    static Resultado anular(int idOrden);
};

#endif
