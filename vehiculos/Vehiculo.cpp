#include "Vehiculo.hpp"
#include "../persistencia/Constantes.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

#include <cstring>

Vehiculo::Vehiculo()
    : id(0), anio(0), kilometraje(0), eliminado(false),
      fechaCreacion(0), fechaUltimaModificacion(0) {
    memset(placa, 0, sizeof(placa));
    memset(marca, 0, sizeof(marca));
    memset(modelo, 0, sizeof(modelo));
    memset(nombrePropietario, 0, sizeof(nombrePropietario));
    memset(cedulaPropietario, 0, sizeof(cedulaPropietario));
    memset(telefonoPropietario, 0, sizeof(telefonoPropietario));
}

Vehiculo::Vehiculo(const char* placa_, const char* marca_, const char* modelo_,
                   int anio_, int kilometraje_, const char* nombrePropietario_,
                   const char* cedulaPropietario_, const char* telefonoPropietario_)
    : Vehiculo() {
    if (placa_ && !Validaciones::textoVacio(placa_)) {
        Formatos::copiarTexto(placa, sizeof(placa), placa_);
        Formatos::recortarEspacios(placa);
        Formatos::aMayusculas(placa);
    }
    setMarca(marca_);
    setModelo(modelo_);
    setAnio(anio_);
    setKilometraje(kilometraje_);
    setNombrePropietario(nombrePropietario_);
    setCedulaPropietario(cedulaPropietario_);
    setTelefonoPropietario(telefonoPropietario_);
}

int Vehiculo::getId() const { return id; }
const char* Vehiculo::getPlaca() const { return placa; }
const char* Vehiculo::getMarca() const { return marca; }
const char* Vehiculo::getModelo() const { return modelo; }
int Vehiculo::getAnio() const { return anio; }
int Vehiculo::getKilometraje() const { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const { return telefonoPropietario; }
bool Vehiculo::estaEliminado() const { return eliminado; }
time_t Vehiculo::getFechaCreacion() const { return fechaCreacion; }
time_t Vehiculo::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Vehiculo::setMarca(const char* nuevaMarca) {
    if (Validaciones::textoVacio(nuevaMarca)) return false;
    Formatos::copiarTexto(marca, sizeof(marca), nuevaMarca);
    return true;
}

bool Vehiculo::setModelo(const char* nuevoModelo) {
    if (Validaciones::textoVacio(nuevoModelo)) return false;
    Formatos::copiarTexto(modelo, sizeof(modelo), nuevoModelo);
    return true;
}

bool Vehiculo::setAnio(int nuevoAnio) {
    if (!Validaciones::enRango(nuevoAnio, ANIO_MINIMO, ANIO_MAXIMO)) return false;
    anio = nuevoAnio;
    return true;
}

bool Vehiculo::setKilometraje(int nuevoKilometraje) {
    if (!Validaciones::esNoNegativo(nuevoKilometraje)) return false;
    kilometraje = nuevoKilometraje;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* nuevoNombre) {
    if (Validaciones::textoVacio(nuevoNombre)) return false;
    Formatos::copiarTexto(nombrePropietario, sizeof(nombrePropietario), nuevoNombre);
    return true;
}

bool Vehiculo::setCedulaPropietario(const char* nuevaCedula) {
    if (!nuevaCedula) return false;
    Formatos::copiarTexto(cedulaPropietario, sizeof(cedulaPropietario), nuevaCedula);
    return true;
}

bool Vehiculo::setTelefonoPropietario(const char* nuevoTelefono) {
    if (!nuevoTelefono) return false;
    Formatos::copiarTexto(telefonoPropietario, sizeof(telefonoPropietario), nuevoTelefono);
    return true;
}

bool Vehiculo::estaCompleto() const {
    return !Validaciones::textoVacio(placa) &&
           !Validaciones::textoVacio(marca) &&
           !Validaciones::textoVacio(modelo) &&
           !Validaciones::textoVacio(nombrePropietario) &&
           Validaciones::enRango(anio, ANIO_MINIMO, ANIO_MAXIMO) &&
           Validaciones::esNoNegativo(kilometraje);
}

size_t Vehiculo::tamano() {
    return sizeof(Vehiculo);
}

void Vehiculo::inicializarParaPersistencia(int nuevoId, time_t ahora) {
    id = nuevoId;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}

void Vehiculo::registrarModificacion(time_t ahora) {
    fechaUltimaModificacion = ahora;
}

void Vehiculo::aplicarBajaLogica(time_t ahora) {
    eliminado = true;
    fechaUltimaModificacion = ahora;
}
