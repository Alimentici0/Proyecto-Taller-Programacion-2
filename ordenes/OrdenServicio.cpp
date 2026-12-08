#include "OrdenServicio.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

#include <cstring>

OrdenServicio::OrdenServicio()
    : id(0), idVehiculo(0), idMecanico(0), kilometrajeIngreso(0),
      manoObra(0.0f), numLineas(0), eliminado(false),
      fechaCreacion(0), fechaUltimaModificacion(0) {
    memset(fechaApertura, 0, sizeof(fechaApertura));
    memset(fechaCierre, 0, sizeof(fechaCierre));
    memset(estado, 0, sizeof(estado));
    memset(descripcionFalla, 0, sizeof(descripcionFalla));
}

OrdenServicio::OrdenServicio(int idVehiculo_, int idMecanico_, int kilometrajeIngreso_,
                             const char* descripcionFalla_)
    : OrdenServicio() {
    if (Validaciones::esPositivo(idVehiculo_)) idVehiculo = idVehiculo_;
    if (Validaciones::esPositivo(idMecanico_)) idMecanico = idMecanico_;
    setKilometrajeIngreso(kilometrajeIngreso_);
    setDescripcionFalla(descripcionFalla_);
    Formatos::obtenerFechaActual(fechaApertura);
    Formatos::copiarTexto(estado, sizeof(estado), ESTADO_ABIERTA);
}

int OrdenServicio::getId() const { return id; }
int OrdenServicio::getIdVehiculo() const { return idVehiculo; }
int OrdenServicio::getIdMecanico() const { return idMecanico; }
const char* OrdenServicio::getFechaApertura() const { return fechaApertura; }
const char* OrdenServicio::getFechaCierre() const { return fechaCierre; }
const char* OrdenServicio::getEstado() const { return estado; }
const char* OrdenServicio::getDescripcionFalla() const { return descripcionFalla; }
int OrdenServicio::getKilometrajeIngreso() const { return kilometrajeIngreso; }
float OrdenServicio::getManoObra() const { return manoObra; }
int OrdenServicio::getNumLineas() const { return numLineas; }
const LineaDetalle& OrdenServicio::getLinea(int indice) const { return lineas[indice]; }
bool OrdenServicio::estaEliminado() const { return eliminado; }
time_t OrdenServicio::getFechaCreacion() const { return fechaCreacion; }
time_t OrdenServicio::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool OrdenServicio::estaAbierta() const {
    return std::strcmp(estado, ESTADO_ABIERTA) == 0;
}

bool OrdenServicio::estaCerrada() const {
    return std::strcmp(estado, ESTADO_CERRADA) == 0;
}

bool OrdenServicio::estaAnulada() const {
    return std::strcmp(estado, ESTADO_ANULADA) == 0;
}

bool OrdenServicio::setDescripcionFalla(const char* nuevaDescripcion) {
    if (Validaciones::textoVacio(nuevaDescripcion)) return false;
    Formatos::copiarTexto(descripcionFalla, sizeof(descripcionFalla), nuevaDescripcion);
    return true;
}

bool OrdenServicio::setKilometrajeIngreso(int nuevoKilometraje) {
    if (!Validaciones::esNoNegativo(nuevoKilometraje)) return false;
    kilometrajeIngreso = nuevoKilometraje;
    return true;
}

bool OrdenServicio::setManoObra(float nuevaManoObra) {
    if (!Validaciones::esMontoNoNegativo(nuevaManoObra)) return false;
    manoObra = nuevaManoObra;
    return true;
}

int OrdenServicio::buscarIndiceLinea(int idRepuesto) const {
    for (int i = 0; i < numLineas; i++) {
        if (lineas[i].getIdRepuesto() == idRepuesto) return i;
    }
    return -1;
}

bool OrdenServicio::contieneRepuesto(int idRepuesto) const {
    return buscarIndiceLinea(idRepuesto) >= 0;
}

Resultado OrdenServicio::agregarLinea(int idRepuesto, int cantidad, float precioUnitario) {
    if (!estaAbierta()) return ERR_ESTADO_INCORRECTO;
    if (!Validaciones::esPositivo(cantidad)) return ERR_CANTIDAD_INVALIDA;

    int pos = buscarIndiceLinea(idRepuesto);
    if (pos >= 0) {
        lineas[pos].agregarUnidades(cantidad); // conserva precio historico original
        return EXITO;
    }

    if (numLineas >= MAX_LINEAS_ORDEN) return ERR_LIMITE_LINEAS;
    lineas[numLineas] = LineaDetalle(idRepuesto, cantidad, precioUnitario);
    numLineas++;
    return EXITO;
}

Resultado OrdenServicio::quitarLinea(int idRepuesto, int& cantidadLiberada) {
    if (!estaAbierta()) return ERR_ESTADO_INCORRECTO;

    int pos = buscarIndiceLinea(idRepuesto);
    if (pos < 0) return ERR_LINEA_NO_EXISTE;

    cantidadLiberada = lineas[pos].getCantidad();
    for (int i = pos; i < numLineas - 1; i++) {
        lineas[i] = lineas[i + 1];
    }
    lineas[numLineas - 1] = LineaDetalle();
    numLineas--;
    return EXITO;
}

float OrdenServicio::calcularTotalRepuestos() const {
    float suma = 0.0f;
    for (int i = 0; i < numLineas; i++) {
        suma += lineas[i].getSubtotal();
    }
    return suma;
}

float OrdenServicio::calcularTotal() const {
    return manoObra + calcularTotalRepuestos();
}

Resultado OrdenServicio::cerrar(float montoManoObra) {
    if (!estaAbierta()) return ERR_ESTADO_INCORRECTO;
    if (!Validaciones::esMontoNoNegativo(montoManoObra)) return ERR_MANO_OBRA_INVALIDA;
    if (numLineas == 0 && montoManoObra <= 0.0f) return ERR_ORDEN_VACIA;

    manoObra = montoManoObra;
    Formatos::obtenerFechaActual(fechaCierre);
    Formatos::copiarTexto(estado, sizeof(estado), ESTADO_CERRADA);
    return EXITO;
}

Resultado OrdenServicio::anular() {
    if (estaAnulada()) return ERR_ESTADO_INCORRECTO;
    Formatos::copiarTexto(estado, sizeof(estado), ESTADO_ANULADA);
    return EXITO;
}

bool OrdenServicio::estaCompleto() const {
    return Validaciones::esPositivo(idVehiculo) &&
           Validaciones::esPositivo(idMecanico) &&
           !Validaciones::textoVacio(descripcionFalla) &&
           Validaciones::esNoNegativo(kilometrajeIngreso) &&
           (estaAbierta() || estaCerrada() || estaAnulada());
}

size_t OrdenServicio::tamano() {
    return sizeof(OrdenServicio);
}

void OrdenServicio::inicializarParaPersistencia(int nuevoId, time_t ahora) {
    id = nuevoId;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}

void OrdenServicio::registrarModificacion(time_t ahora) {
    fechaUltimaModificacion = ahora;
}

void OrdenServicio::aplicarBajaLogica(time_t ahora) {
    eliminado = true;
    fechaUltimaModificacion = ahora;
}
