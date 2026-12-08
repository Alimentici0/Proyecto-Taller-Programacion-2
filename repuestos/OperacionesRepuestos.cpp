#include "OperacionesRepuestos.hpp"
#include "../persistencia/Constantes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../src/persistencia_ordenes.h"

static Resultado repuestoEstaEnAlgunaOrden(int idRepuesto, bool& enUso) {
    enUso = false;
    ArchivoHeader h;
    Resultado r = GestorArchivos::leerHeader(RUTA_ORDENES, h);
    if (r != EXITO) return r;

    for (int id = 1; id <= h.cantidadRegistros; id++) {
        OrdenServicio orden;
        r = leerOrdenPorID(id, orden);
        if (r != EXITO) return r;
        for (int i = 0; i < orden.numLineas; i++) {
            if (orden.lineas[i].idRepuesto == idRepuesto) {
                enUso = true;
                return EXITO;
            }
        }
    }
    return EXITO;
}

Resultado OperacionesRepuestos::registrar(const Repuesto& datos, int& idAsignado) {
    if (Validaciones::textoVacio(datos.getCodigo()) ||
        Validaciones::textoVacio(datos.getNombre())) {
        return ERR_DATOS_INVALIDOS;
    }
    if (!Validaciones::esPrecioValido(datos.getPrecio())) return ERR_PRECIO_INVALIDO;
    if (!Validaciones::esNoNegativo(datos.getStock()) ||
        !Validaciones::esNoNegativo(datos.getStockMinimo())) {
        return ERR_STOCK_INVALIDO;
    }

    Repuesto existente;
    Resultado r = obtenerPorCodigo(datos.getCodigo(), existente);
    if (r == EXITO) return ERR_DUPLICADO;
    if (r != ERR_NO_EXISTE) return r;

    return GestorArchivos::guardar<Repuesto>(RUTA_REPUESTOS, datos, idAsignado);
}

Resultado OperacionesRepuestos::obtenerPorID(int id, Repuesto& resultado) {
    Resultado r = GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS, id, resultado);
    if (r != EXITO) return r;
    return resultado.estaEliminado() ? ERR_ELIMINADO : EXITO;
}

Resultado OperacionesRepuestos::obtenerPorCodigo(const char* codigo, Repuesto& resultado) {
    bool encontrado = false;
    Resultado r = GestorArchivos::recorrer<Repuesto>(
        RUTA_REPUESTOS,
        [&](const Repuesto& actual) {
            if (Formatos::igualesIgnorandoMayusculas(actual.getCodigo(), codigo)) {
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

Resultado OperacionesRepuestos::buscarPorNombre(const char* texto, Repuesto resultados[],
                                                int& cantidad, bool& hayMas) {
    cantidad = 0;
    hayMas = false;
    if (Validaciones::textoVacio(texto)) return ERR_DATOS_INVALIDOS;

    return GestorArchivos::recorrer<Repuesto>(
        RUTA_REPUESTOS,
        [&](const Repuesto& actual) {
            if (!Formatos::contieneIgnorandoMayusculas(actual.getNombre(), texto)) {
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

Resultado OperacionesRepuestos::registrarEntrada(int id, int cantidad) {
    if (!Validaciones::esPositivo(cantidad)) return ERR_CANTIDAD_INVALIDA;

    Repuesto actual;
    Resultado r = obtenerPorID(id, actual);
    if (r != EXITO) return r;
    if (!actual.agregarStock(cantidad)) return ERR_CANTIDAD_INVALIDA;

    return GestorArchivos::sobrescribir<Repuesto>(RUTA_REPUESTOS, actual);
}

Resultado OperacionesRepuestos::cambiarPrecio(int id, float nuevoPrecio) {
    if (!Validaciones::esPrecioValido(nuevoPrecio)) return ERR_PRECIO_INVALIDO;

    Repuesto actual;
    Resultado r = obtenerPorID(id, actual);
    if (r != EXITO) return r;

    actual.setPrecio(nuevoPrecio);
    return GestorArchivos::sobrescribir<Repuesto>(RUTA_REPUESTOS, actual);
}

Resultado OperacionesRepuestos::eliminar(int id) {
    Repuesto actual;
    Resultado r = obtenerPorID(id, actual);
    if (r != EXITO) return r;

    bool enUso = false;
    r = repuestoEstaEnAlgunaOrden(id, enUso);
    if (r != EXITO) return r;
    if (enUso) return ERR_REPUESTO_EN_USO;

    return GestorArchivos::marcarEliminado<Repuesto>(RUTA_REPUESTOS, id);
}

Resultado OperacionesRepuestos::cantidadRegistrados(int& total) {
    ArchivoHeader h;
    Resultado r = GestorArchivos::leerHeader(RUTA_REPUESTOS, h);
    if (r != EXITO) return r;
    total = h.cantidadRegistros;
    return EXITO;
}

Resultado OperacionesRepuestos::cantidadActivos(int& activos) {
    return GestorArchivos::contarActivos<Repuesto>(RUTA_REPUESTOS, activos);
}
