#include "OperacionesVehiculos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../src/persistencia_ordenes.h"

static Resultado validarCamposEditables(const Vehiculo& v) {
    if (Validaciones::textoVacio(v.getMarca()) ||
        Validaciones::textoVacio(v.getModelo()) ||
        Validaciones::textoVacio(v.getNombrePropietario())) {
        return ERR_DATOS_INVALIDOS;
    }
    if (!Validaciones::enRango(v.getAnio(), ANIO_MINIMO, ANIO_MAXIMO)) {
        return ERR_ANIO_INVALIDO;
    }
    return EXITO;
}

static Resultado vehiculoTieneOrdenes(int idVehiculo, bool& tiene) {
    tiene = false;
    ArchivoHeader h;
    Resultado r = GestorArchivos::leerHeader(RUTA_ORDENES, h);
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

Resultado OperacionesVehiculos::registrar(const Vehiculo& datos, int& idAsignado) {
    if (Validaciones::textoVacio(datos.getPlaca())) return ERR_DATOS_INVALIDOS;
    Resultado r = validarCamposEditables(datos);
    if (r != EXITO) return r;
    if (!Validaciones::esNoNegativo(datos.getKilometraje())) return ERR_KILOMETRAJE_INVALIDO;

    Vehiculo existente;
    r = obtenerPorPlaca(datos.getPlaca(), existente);
    if (r == EXITO) return ERR_DUPLICADO;
    if (r != ERR_NO_EXISTE) return r;

    return GestorArchivos::guardar<Vehiculo>(RUTA_VEHICULOS, datos, idAsignado);
}

Resultado OperacionesVehiculos::obtenerPorID(int id, Vehiculo& resultado, long* posicion) {
    Resultado r = GestorArchivos::leerPorID<Vehiculo>(RUTA_VEHICULOS, id, resultado, posicion);
    if (r != EXITO) return r;
    return resultado.estaEliminado() ? ERR_ELIMINADO : EXITO;
}

Resultado OperacionesVehiculos::obtenerPorPlaca(const char* placa, Vehiculo& resultado) {
    bool encontrado = false;
    Resultado r = GestorArchivos::recorrer<Vehiculo>(
        RUTA_VEHICULOS,
        [&](const Vehiculo& actual) {
            if (Formatos::igualesIgnorandoMayusculas(actual.getPlaca(), placa)) {
                resultado = actual;
                encontrado = true;
                return false;
            }
            return true;
        },
        true
    );
    if (r != EXITO) return r;
    return encontrado ? EXITO : ERR_NO_EXISTE;
}

Resultado OperacionesVehiculos::buscarPorPropietario(const char* texto, Vehiculo resultados[],
                                                     int& cantidad, bool& hayMas) {
    cantidad = 0;
    hayMas = false;
    if (Validaciones::textoVacio(texto)) return ERR_DATOS_INVALIDOS;

    return GestorArchivos::recorrer<Vehiculo>(
        RUTA_VEHICULOS,
        [&](const Vehiculo& actual) {
            if (!Formatos::contieneIgnorandoMayusculas(actual.getNombrePropietario(), texto)) {
                return true;
            }
            if (cantidad == MAX_RESULTADOS_BUSQUEDA) {
                hayMas = true;
                return false;
            }
            resultados[cantidad++] = actual;
            return true;
        },
        true
    );
}

Resultado OperacionesVehiculos::cantidadRegistrados(int& total) {
    ArchivoHeader h;
    Resultado r = GestorArchivos::leerHeader(RUTA_VEHICULOS, h);
    if (r != EXITO) return r;
    total = h.cantidadRegistros;
    return EXITO;
}

Resultado OperacionesVehiculos::cantidadActivos(int& activos) {
    return GestorArchivos::contarActivos<Vehiculo>(RUTA_VEHICULOS, activos);
}

Resultado OperacionesVehiculos::actualizar(int id, const Vehiculo& nuevosDatos) {
    Vehiculo actual;
    Resultado r = obtenerPorID(id, actual);
    if (r != EXITO) return r;

    r = validarCamposEditables(nuevosDatos);
    if (r != EXITO) return r;

    actual.setMarca(nuevosDatos.getMarca());
    actual.setModelo(nuevosDatos.getModelo());
    actual.setAnio(nuevosDatos.getAnio());
    actual.setNombrePropietario(nuevosDatos.getNombrePropietario());
    actual.setCedulaPropietario(nuevosDatos.getCedulaPropietario());
    actual.setTelefonoPropietario(nuevosDatos.getTelefonoPropietario());

    return GestorArchivos::sobrescribir<Vehiculo>(RUTA_VEHICULOS, actual);
}

Resultado OperacionesVehiculos::eliminar(int id) {
    Vehiculo actual;
    Resultado r = obtenerPorID(id, actual);
    if (r != EXITO) return r;

    bool tieneOrdenes = false;
    r = vehiculoTieneOrdenes(id, tieneOrdenes);
    if (r != EXITO) return r;
    if (tieneOrdenes) return ERR_TIENE_ORDENES;

    return GestorArchivos::marcarEliminado<Vehiculo>(RUTA_VEHICULOS, id);
}
