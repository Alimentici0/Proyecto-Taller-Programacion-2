#include "Taller.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

#include <cstring>

Taller::Taller() : fechaCreacion(0), fechaUltimaModificacion(0) {
    memset(nombre, 0, sizeof(nombre));
    memset(rif, 0, sizeof(rif));
    memset(direccion, 0, sizeof(direccion));
    memset(telefono, 0, sizeof(telefono));
}

Taller::Taller(const char* nombre_, const char* rif_,
               const char* direccion_, const char* telefono_)
    : Taller() {
    setNombre(nombre_);
    setRif(rif_);
    setDireccion(direccion_);
    setTelefono(telefono_);
}

const char* Taller::getNombre() const { return nombre; }
const char* Taller::getRif() const { return rif; }
const char* Taller::getDireccion() const { return direccion; }
const char* Taller::getTelefono() const { return telefono; }
time_t Taller::getFechaCreacion() const { return fechaCreacion; }
time_t Taller::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Taller::setNombre(const char* nuevoNombre) {
    if (Validaciones::textoVacio(nuevoNombre)) return false;
    Formatos::copiarTexto(nombre, sizeof(nombre), nuevoNombre);
    return true;
}

bool Taller::setRif(const char* nuevoRif) {
    if (Validaciones::textoVacio(nuevoRif)) return false;
    Formatos::copiarTexto(rif, sizeof(rif), nuevoRif);
    return true;
}

bool Taller::setDireccion(const char* nuevaDireccion) {
    if (!nuevaDireccion) return false;
    Formatos::copiarTexto(direccion, sizeof(direccion), nuevaDireccion);
    return true;
}

bool Taller::setTelefono(const char* nuevoTelefono) {
    if (!nuevoTelefono) return false;
    Formatos::copiarTexto(telefono, sizeof(telefono), nuevoTelefono);
    return true;
}

bool Taller::estaCompleto() const {
    return !Validaciones::textoVacio(nombre) &&
           !Validaciones::textoVacio(rif);
}

size_t Taller::tamano() {
    return sizeof(Taller);
}

void Taller::inicializarParaPersistencia(time_t ahora) {
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}
