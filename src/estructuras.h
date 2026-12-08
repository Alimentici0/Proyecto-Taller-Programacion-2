#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <ctime>
#include <type_traits>
#include "../persistencia/Constantes.hpp"
#include "../persistencia/ArchivoHeader.hpp"
#include "../taller/Taller.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../repuestos/Repuesto.hpp"

struct LineaDetalle {
    int   idRepuesto;
    int   cantidad;
    float precioUnitario;
};

struct OrdenServicio {
    int    id;
    int    idVehiculo;
    int    idMecanico;
    char   fechaApertura[11];
    char   fechaCierre[11];
    char   estado[12];
    char   descripcionFalla[200];
    int    kilometrajeIngreso;
    float  manoObra;

    int          numLineas;
    LineaDetalle lineas[MAX_LINEAS_ORDEN];

    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

static_assert(std::is_trivially_copyable<LineaDetalle>::value, "LineaDetalle debe ser copiable a bytes");
static_assert(std::is_trivially_copyable<OrdenServicio>::value, "OrdenServicio debe ser copiable a bytes");

#endif
