#include "logica_vehiculos.h"
#include "persistencia_ordenes.h"
#include "utilidades.h"

#include <cstring>

using namespace std;

static Resultado validarCamposEditables(const Vehiculo& v) {
    if (textoVacio(v.getMarca()) || textoVacio(v.getModelo()) || textoVacio(v.getNombrePropietario())) {
        return ERR_DATOS_INVALIDOS;
    }
    if (v.getAnio() < ANIO_MINIMO || v.getAnio() > ANIO_MAXIMO) return ERR_ANIO_INVALIDO;
    return EXITO;
}

static Resultado vehiculoTieneOrdenes(int idVehiculo, bool& tiene) {
    tiene = false;
    ArchivoHeader h;
    Resultado r = leerHeader(RUTA_ORDENES, h);
    if (r != EXITO) return r;

    for (int id = 1; id <= h.cantidadRegistros; id++) {
        OrdenServicio orden;
        r = leerOrdenPorID(id, orden);
        if (r != EXITO) return r;
        if (orden.idVehiculo == idVehiculo) {
            tiene = true;
            return EXITO;
        }
    }
    return EXITO;
}

Resultado registrarVehiculo(const Vehiculo& datos, int& idAsignado) {
    if (textoVacio(datos.getPlaca())) return ERR_DATOS_INVALIDOS;
    Resultado r = validarCamposEditables(datos);
    if (r != EXITO) return r;
    if (datos.getKilometraje() < 0) return ERR_KILOMETRAJE_INVALIDO;

    Vehiculo existente;
    r = obtenerVehiculoPorPlaca(datos.getPlaca(), existente);
    if (r == EXITO) return ERR_DUPLICADO;
    if (r != ERR_NO_EXISTE) return r;

    return guardarVehiculo(datos, idAsignado);
}

Resultado obtenerVehiculoPorID(int id, Vehiculo& resultado, long* posicion) {
    Resultado r = leerVehiculoPorID(id, resultado, posicion);
    if (r != EXITO) return r;
    return resultado.estaEliminado() ? ERR_ELIMINADO : EXITO;
}

Resultado obtenerVehiculoPorPlaca(const char* placa, Vehiculo& resultado) {
    int total;
    Resultado r = cantidadVehiculosRegistrados(total);
    if (r != EXITO) return r;

    for (int id = 1; id <= total; id++) {
        Vehiculo actual;
        r = leerVehiculoPorID(id, actual);
        if (r != EXITO) return r;
        if (actual.estaEliminado()) continue;
        if (igualesIgnorandoMayusculas(actual.getPlaca(), placa)) {
            resultado = actual;
            return EXITO;
        }
    }
    return ERR_NO_EXISTE;
}

Resultado buscarVehiculosPorPropietario(const char* texto, Vehiculo resultados[],
                                        int& cantidad, bool& hayMas) {
    cantidad = 0;
    hayMas = false;
    if (textoVacio(texto)) return ERR_DATOS_INVALIDOS;

    int total;
    Resultado r = cantidadVehiculosRegistrados(total);
    if (r != EXITO) return r;

    for (int id = 1; id <= total; id++) {
        Vehiculo actual;
        r = leerVehiculoPorID(id, actual);
        if (r != EXITO) return r;
        if (actual.estaEliminado()) continue;
        if (!contieneIgnorandoMayusculas(actual.getNombrePropietario(), texto)) continue;

        if (cantidad == MAX_RESULTADOS_BUSQUEDA) {
            hayMas = true;
            break;
        }
        resultados[cantidad++] = actual;
    }
    return EXITO;
}

Resultado cantidadVehiculosRegistrados(int& total) {
    ArchivoHeader h;
    Resultado r = leerHeader(RUTA_VEHICULOS, h);
    if (r != EXITO) return r;
    total = h.cantidadRegistros;
    return EXITO;
}

Resultado cantidadVehiculosActivos(int& activos) {
    return contarVehiculosActivos(activos);
}

Resultado actualizarVehiculo(int id, const Vehiculo& nuevosDatos) {
    Vehiculo actual;
    Resultado r = obtenerVehiculoPorID(id, actual);
    if (r != EXITO) return r;

    r = validarCamposEditables(nuevosDatos);
    if (r != EXITO) return r;

    actual.setMarca(nuevosDatos.getMarca());
    actual.setModelo(nuevosDatos.getModelo());
    actual.setAnio(nuevosDatos.getAnio());
    actual.setNombrePropietario(nuevosDatos.getNombrePropietario());
    actual.setCedulaPropietario(nuevosDatos.getCedulaPropietario());
    actual.setTelefonoPropietario(nuevosDatos.getTelefonoPropietario());

    return sobrescribirVehiculo(actual);
}

Resultado eliminarVehiculo(int id) {
    Vehiculo actual;
    Resultado r = obtenerVehiculoPorID(id, actual);
    if (r != EXITO) return r;

    bool tieneOrdenes;
    r = vehiculoTieneOrdenes(id, tieneOrdenes);
    if (r != EXITO) return r;
    if (tieneOrdenes) return ERR_TIENE_ORDENES;

    return marcarVehiculoEliminado(id);
}
