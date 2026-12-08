#include "OperacionesOrdenes.hpp"
#include "../persistencia/Constantes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

#include <cstdio>
#include <cstring>

static Resultado vehiculoTieneOrdenAbierta(int idVehiculo, bool& tiene) {
    tiene = false;
    return GestorArchivos::recorrer<OrdenServicio>(
        RUTA_ORDENES,
        [&](const OrdenServicio& orden) {
            if (orden.getIdVehiculo() == idVehiculo && orden.estaAbierta()) {
                tiene = true;
                return false;
            }
            return true;
        }
    );
}

static Resultado cargarOrdenExistente(int idOrden, OrdenServicio& orden) {
    Resultado r = GestorArchivos::leerPorID<OrdenServicio>(RUTA_ORDENES, idOrden, orden);
    return (r == ERR_NO_EXISTE) ? ERR_ORDEN_NO_EXISTE : r;
}

Resultado OperacionesOrdenes::obtenerPorID(int id, OrdenServicio& resultado) {
    return cargarOrdenExistente(id, resultado);
}

Resultado OperacionesOrdenes::cantidadRegistradas(int& total) {
    ArchivoHeader h;
    Resultado r = GestorArchivos::leerHeader(RUTA_ORDENES, h);
    if (r != EXITO) return r;
    total = h.cantidadRegistros;
    return EXITO;
}

Resultado OperacionesOrdenes::obtenerVista(int id, VistaOrden& vista) {
    std::memset(&vista, 0, sizeof(VistaOrden));
    Resultado r = cargarOrdenExistente(id, vista.orden);
    if (r != EXITO) return r;

    Vehiculo veh;
    if (GestorArchivos::leerPorID<Vehiculo>(RUTA_VEHICULOS, vista.orden.getIdVehiculo(), veh) == EXITO) {
        vista.vehiculoEncontrado = true;
        Formatos::copiarTexto(vista.placa, sizeof(vista.placa), veh.getPlaca());
        std::snprintf(vista.descripcionVehiculo, sizeof(vista.descripcionVehiculo),
                      "%s %s (%d)", veh.getMarca(), veh.getModelo(), veh.getAnio());
        Formatos::copiarTexto(vista.propietario, sizeof(vista.propietario), veh.getNombrePropietario());
    } else {
        Formatos::copiarTexto(vista.placa, sizeof(vista.placa), "?");
        Formatos::copiarTexto(vista.descripcionVehiculo, sizeof(vista.descripcionVehiculo), "(vehiculo no encontrado)");
    }

    Mecanico mec;
    if (GestorArchivos::leerPorID<Mecanico>(RUTA_MECANICOS, vista.orden.getIdMecanico(), mec) == EXITO) {
        vista.mecanicoEncontrado = true;
        Formatos::copiarTexto(vista.nombreMecanico, sizeof(vista.nombreMecanico), mec.getNombre());
        vista.mecanicoDeBaja = mec.estaEliminado();
    } else {
        Formatos::copiarTexto(vista.nombreMecanico, sizeof(vista.nombreMecanico), "(mecanico no encontrado)");
    }

    vista.totalRepuestos = vista.orden.calcularTotalRepuestos();
    vista.total = vista.orden.calcularTotal();
    return EXITO;
}

Resultado OperacionesOrdenes::buscarPorVehiculo(int idVehiculo, int ids[], int maximo,
                                                int& cantidad, bool& hayMas) {
    cantidad = 0;
    hayMas = false;
    return GestorArchivos::recorrer<OrdenServicio>(
        RUTA_ORDENES,
        [&](const OrdenServicio& orden) {
            if (orden.getIdVehiculo() != idVehiculo) return true;
            if (cantidad >= maximo) {
                hayMas = true;
                return false;
            }
            ids[cantidad++] = orden.getId();
            return true;
        }
    );
}

Resultado OperacionesOrdenes::abrir(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                                    const char* descripcionFalla, int& idOrden) {
    if (Validaciones::textoVacio(descripcionFalla)) return ERR_DATOS_INVALIDOS;

    Vehiculo veh;
    Resultado r = GestorArchivos::leerPorID<Vehiculo>(RUTA_VEHICULOS, idVehiculo, veh);
    if (r == ERR_NO_EXISTE) return ERR_VEHICULO_NO_EXISTE;
    if (r != EXITO) return r;
    if (veh.estaEliminado()) return ERR_VEHICULO_ELIMINADO;

    Mecanico mec;
    r = GestorArchivos::leerPorID<Mecanico>(RUTA_MECANICOS, idMecanico, mec);
    if (r == ERR_NO_EXISTE) return ERR_MECANICO_NO_EXISTE;
    if (r != EXITO) return r;
    if (mec.estaEliminado()) return ERR_MECANICO_ELIMINADO;

    bool vehiculoOcupado = false;
    r = vehiculoTieneOrdenAbierta(idVehiculo, vehiculoOcupado);
    if (r != EXITO) return r;
    if (vehiculoOcupado) return ERR_VEHICULO_CON_ORDEN_ABIERTA;

    int abiertas = 0;
    r = OperacionesMecanicos::contarOrdenesAbiertas(idMecanico, abiertas);
    if (r != EXITO) return r;
    if (abiertas >= MAX_ORDENES_ABIERTAS_MECANICO) return ERR_MECANICO_LIMITE_ORDENES;

    if (kilometrajeIngreso < veh.getKilometraje()) return ERR_KILOMETRAJE_INVALIDO;

    OrdenServicio nueva(idVehiculo, idMecanico, kilometrajeIngreso, descripcionFalla);

    r = GestorArchivos::guardar<OrdenServicio>(RUTA_ORDENES, nueva, idOrden);
    if (r != EXITO) return r;

    veh.setKilometraje(kilometrajeIngreso);
    return GestorArchivos::sobrescribir<Vehiculo>(RUTA_VEHICULOS, veh);
}

Resultado OperacionesOrdenes::agregarRepuesto(int idOrden, int idRepuesto, int cantidad) {
    if (!Validaciones::esPositivo(cantidad)) return ERR_CANTIDAD_INVALIDA;

    OrdenServicio orden;
    Resultado r = cargarOrdenExistente(idOrden, orden);
    if (r != EXITO) return r;
    if (!orden.estaAbierta()) return ERR_ESTADO_INCORRECTO;

    Repuesto rep;
    r = GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS, idRepuesto, rep);
    if (r == ERR_NO_EXISTE) return ERR_REPUESTO_NO_EXISTE;
    if (r != EXITO) return r;
    if (rep.estaEliminado()) return ERR_REPUESTO_ELIMINADO;
    if (rep.getStock() < cantidad) return ERR_STOCK_INSUFICIENTE;

    r = orden.agregarLinea(idRepuesto, cantidad, rep.getPrecio());
    if (r != EXITO) return r;

    rep.descontarStock(cantidad);
    r = GestorArchivos::sobrescribir<Repuesto>(RUTA_REPUESTOS, rep);
    if (r != EXITO) return r;

    return GestorArchivos::sobrescribir<OrdenServicio>(RUTA_ORDENES, orden);
}

Resultado OperacionesOrdenes::quitarRepuesto(int idOrden, int idRepuesto) {
    OrdenServicio orden;
    Resultado r = cargarOrdenExistente(idOrden, orden);
    if (r != EXITO) return r;
    if (!orden.estaAbierta()) return ERR_ESTADO_INCORRECTO;
    if (!orden.contieneRepuesto(idRepuesto)) return ERR_LINEA_NO_EXISTE;

    Repuesto rep;
    r = GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS, idRepuesto, rep);
    if (r == ERR_NO_EXISTE) return ERR_REPUESTO_NO_EXISTE;
    if (r != EXITO) return r;

    int unidadesADevolver = 0;
    r = orden.quitarLinea(idRepuesto, unidadesADevolver);
    if (r != EXITO) return r;

    r = GestorArchivos::sobrescribir<OrdenServicio>(RUTA_ORDENES, orden);
    if (r != EXITO) return r;

    rep.agregarStock(unidadesADevolver);
    return GestorArchivos::sobrescribir<Repuesto>(RUTA_REPUESTOS, rep);
}

Resultado OperacionesOrdenes::cerrar(int idOrden, float manoObra) {
    OrdenServicio orden;
    Resultado r = cargarOrdenExistente(idOrden, orden);
    if (r != EXITO) return r;

    r = orden.cerrar(manoObra);
    if (r != EXITO) return r;

    return GestorArchivos::sobrescribir<OrdenServicio>(RUTA_ORDENES, orden);
}

Resultado OperacionesOrdenes::anular(int idOrden) {
    OrdenServicio orden;
    Resultado r = cargarOrdenExistente(idOrden, orden);
    if (r != EXITO) return r;
    if (orden.estaAnulada()) return ERR_ESTADO_INCORRECTO;

    for (int i = 0; i < orden.getNumLineas(); i++) {
        Repuesto rep;
        r = GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS,
                                               orden.getLinea(i).getIdRepuesto(), rep);
        if (r == ERR_NO_EXISTE) return ERR_REPUESTO_NO_EXISTE;
        if (r != EXITO) return r;
    }

    r = orden.anular();
    if (r != EXITO) return r;

    r = GestorArchivos::sobrescribir<OrdenServicio>(RUTA_ORDENES, orden);
    if (r != EXITO) return r;

    for (int i = 0; i < orden.getNumLineas(); i++) {
        Repuesto rep;
        const LineaDetalle& linea = orden.getLinea(i);
        r = GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS, linea.getIdRepuesto(), rep);
        if (r != EXITO) return r;
        rep.agregarStock(linea.getCantidad());
        r = GestorArchivos::sobrescribir<Repuesto>(RUTA_REPUESTOS, rep);
        if (r != EXITO) return r;
    }
    return EXITO;
}
