#include "Mecanico.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

#include <cstring>

static const char* const ESPECIALIDADES[] = {
    "MOTOR", "FRENOS", "ELECTRICIDAD", "SUSPENSION", "GENERAL"
};
static const int CANTIDAD_ESPECIALIDADES = 5;

Mecanico::Mecanico()
    : id(0), eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {
    memset(nombre, 0, sizeof(nombre));
    memset(cedula, 0, sizeof(cedula));
    memset(especialidad, 0, sizeof(especialidad));
    memset(fechaIngreso, 0, sizeof(fechaIngreso));
}

Mecanico::Mecanico(const char* nombre_, const char* cedula_,
                   const char* especialidad_, const char* fechaIngreso_)
    : Mecanico() {
    setNombre(nombre_);
    if (cedula_ && !Validaciones::textoVacio(cedula_)) {
        Formatos::copiarTexto(cedula, sizeof(cedula), cedula_);
        Formatos::recortarEspacios(cedula);
    }
    setEspecialidad(especialidad_);
    setFechaIngreso(fechaIngreso_);
}

int Mecanico::getId() const { return id; }
const char* Mecanico::getNombre() const { return nombre; }
const char* Mecanico::getCedula() const { return cedula; }
const char* Mecanico::getEspecialidad() const { return especialidad; }
const char* Mecanico::getFechaIngreso() const { return fechaIngreso; }
bool Mecanico::estaEliminado() const { return eliminado; }
time_t Mecanico::getFechaCreacion() const { return fechaCreacion; }
time_t Mecanico::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Mecanico::especialidadValida(const char* esp) {
    if (!esp) return false;
    for (int i = 0; i < CANTIDAD_ESPECIALIDADES; i++) {
        if (Formatos::igualesIgnorandoMayusculas(esp, ESPECIALIDADES[i])) return true;
    }
    return false;
}

bool Mecanico::setNombre(const char* nuevoNombre) {
    if (Validaciones::textoVacio(nuevoNombre)) return false;
    Formatos::copiarTexto(nombre, sizeof(nombre), nuevoNombre);
    return true;
}

bool Mecanico::setEspecialidad(const char* nuevaEspecialidad) {
    if (!especialidadValida(nuevaEspecialidad)) return false;
    Formatos::copiarTexto(especialidad, sizeof(especialidad), nuevaEspecialidad);
    Formatos::aMayusculas(especialidad);
    return true;
}

bool Mecanico::setFechaIngreso(const char* nuevaFecha) {
    if (!Validaciones::fechaValida(nuevaFecha)) return false;
    Formatos::copiarTexto(fechaIngreso, sizeof(fechaIngreso), nuevaFecha);
    return true;
}

bool Mecanico::estaCompleto() const {
    return !Validaciones::textoVacio(nombre) &&
           !Validaciones::textoVacio(cedula) &&
           especialidadValida(especialidad) &&
           Validaciones::fechaValida(fechaIngreso);
}

size_t Mecanico::tamano() {
    return sizeof(Mecanico);
}

void Mecanico::inicializarParaPersistencia(int nuevoId, time_t ahora) {
    id = nuevoId;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}

void Mecanico::registrarModificacion(time_t ahora) {
    fechaUltimaModificacion = ahora;
}

void Mecanico::aplicarBajaLogica(time_t ahora) {
    eliminado = true;
    fechaUltimaModificacion = ahora;
}
