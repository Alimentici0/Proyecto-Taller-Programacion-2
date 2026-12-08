#include "OperacionesMecanicos.hpp"
#include "../persistencia/Constantes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../src/persistencia_ordenes.h"

#include <cstring>

static Resultado cedulaYaRegistrada(const char* cedula, bool& existe) {
    existe = false;
    return GestorArchivos::recorrer<Mecanico>(
        RUTA_MECANICOS,
        [&](const Mecanico& actual) {
            if (Formatos::igualesIgnorandoMayusculas(actual.getCedula(), cedula)) {
                existe = true;
                return false;
            }
            return true;
        },
        false // incluye dados de baja
    );
}

Resultado OperacionesMecanicos::registrar(const Mecanico& datos, int& idAsignado) {
    if (Validaciones::textoVacio(datos.getNombre()) ||
        Validaciones::textoVacio(datos.getCedula())) {
        return ERR_DATOS_INVALIDOS;
    }
    if (!Mecanico::especialidadValida(datos.getEspecialidad())) {
        return ERR_ESPECIALIDAD_INVALIDA;
    }
    if (!Validaciones::fechaValida(datos.getFechaIngreso())) {
        return ERR_FECHA_INVALIDA;
    }

    bool duplicada = false;
    Resultado r = cedulaYaRegistrada(datos.getCedula(), duplicada);
    if (r != EXITO) return r;
    if (duplicada) return ERR_DUPLICADO;

    return GestorArchivos::guardar<Mecanico>(RUTA_MECANICOS, datos, idAsignado);
}

Resultado OperacionesMecanicos::obtenerPorID(int id, Mecanico& resultado) {
    Resultado r = GestorArchivos::leerPorID<Mecanico>(RUTA_MECANICOS, id, resultado);
    if (r != EXITO) return r;
    return resultado.estaEliminado() ? ERR_ELIMINADO : EXITO;
}

Resultado OperacionesMecanicos::contarOrdenesAbiertas(int idMecanico, int& cantidad) {
    cantidad = 0;
    ArchivoHeader h;
    Resultado r = GestorArchivos::leerHeader(RUTA_ORDENES, h);
    if (r != EXITO) return r;

    for (int id = 1; id <= h.cantidadRegistros; id++) {
        OrdenServicio orden;
        r = leerOrdenPorID(id, orden);
        if (r != EXITO) return r;
        if (orden.idMecanico == idMecanico && std::strcmp(orden.estado, ESTADO_ABIERTA) == 0) {
            cantidad++;
        }
    }
    return EXITO;
}

Resultado OperacionesMecanicos::darDeBaja(int id) {
    Mecanico actual;
    Resultado r = obtenerPorID(id, actual);
    if (r != EXITO) return r;

    int abiertas = 0;
    r = contarOrdenesAbiertas(id, abiertas);
    if (r != EXITO) return r;
    if (abiertas > 0) return ERR_TIENE_ORDENES_ABIERTAS;

    return GestorArchivos::marcarEliminado<Mecanico>(RUTA_MECANICOS, id);
}

Resultado OperacionesMecanicos::cantidadRegistrados(int& total) {
    ArchivoHeader h;
    Resultado r = GestorArchivos::leerHeader(RUTA_MECANICOS, h);
    if (r != EXITO) return r;
    total = h.cantidadRegistros;
    return EXITO;
}

Resultado OperacionesMecanicos::cantidadActivos(int& activos) {
    return GestorArchivos::contarActivos<Mecanico>(RUTA_MECANICOS, activos);
}
