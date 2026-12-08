#include "Repuesto.hpp"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

#include <climits>
#include <cstring>

Repuesto::Repuesto()
    : id(0), precio(0.0f), stock(0), stockMinimo(0),
      eliminado(false), fechaCreacion(0), fechaUltimaModificacion(0) {
    memset(codigo, 0, sizeof(codigo));
    memset(nombre, 0, sizeof(nombre));
    memset(marca, 0, sizeof(marca));
}

Repuesto::Repuesto(const char* codigo_, const char* nombre_, const char* marca_,
                   float precio_, int stock_, int stockMinimo_)
    : Repuesto() {
    if (codigo_ && !Validaciones::textoVacio(codigo_)) {
        Formatos::copiarTexto(codigo, sizeof(codigo), codigo_);
        Formatos::recortarEspacios(codigo);
        Formatos::aMayusculas(codigo);
    }
    setNombre(nombre_);
    setMarca(marca_);
    setPrecio(precio_);
    setStock(stock_);
    setStockMinimo(stockMinimo_);
}

int Repuesto::getId() const { return id; }
const char* Repuesto::getCodigo() const { return codigo; }
const char* Repuesto::getNombre() const { return nombre; }
const char* Repuesto::getMarca() const { return marca; }
float Repuesto::getPrecio() const { return precio; }
int Repuesto::getStock() const { return stock; }
int Repuesto::getStockMinimo() const { return stockMinimo; }
bool Repuesto::estaEliminado() const { return eliminado; }
time_t Repuesto::getFechaCreacion() const { return fechaCreacion; }
time_t Repuesto::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Repuesto::setNombre(const char* nuevoNombre) {
    if (Validaciones::textoVacio(nuevoNombre)) return false;
    Formatos::copiarTexto(nombre, sizeof(nombre), nuevoNombre);
    return true;
}

bool Repuesto::setMarca(const char* nuevaMarca) {
    if (!nuevaMarca) return false;
    Formatos::copiarTexto(marca, sizeof(marca), nuevaMarca);
    return true;
}

bool Repuesto::setPrecio(float nuevoPrecio) {
    if (!Validaciones::esPrecioValido(nuevoPrecio)) return false;
    precio = nuevoPrecio;
    return true;
}

bool Repuesto::setStock(int nuevoStock) {
    if (!Validaciones::esNoNegativo(nuevoStock)) return false;
    stock = nuevoStock;
    return true;
}

bool Repuesto::setStockMinimo(int nuevoStockMinimo) {
    if (!Validaciones::esNoNegativo(nuevoStockMinimo)) return false;
    stockMinimo = nuevoStockMinimo;
    return true;
}

bool Repuesto::agregarStock(int cantidad) {
    if (!Validaciones::esPositivo(cantidad)) return false;
    if (stock > INT_MAX - cantidad) return false;
    stock += cantidad;
    return true;
}

bool Repuesto::descontarStock(int cantidad) {
    if (!Validaciones::esPositivo(cantidad)) return false;
    if (stock < cantidad) return false;
    stock -= cantidad;
    return true;
}

bool Repuesto::estaBajoStock() const {
    return stock <= stockMinimo;
}

bool Repuesto::estaCompleto() const {
    return !Validaciones::textoVacio(codigo) &&
           !Validaciones::textoVacio(nombre) &&
           Validaciones::esPrecioValido(precio) &&
           Validaciones::esNoNegativo(stock) &&
           Validaciones::esNoNegativo(stockMinimo);
}

size_t Repuesto::tamano() {
    return sizeof(Repuesto);
}

void Repuesto::inicializarParaPersistencia(int nuevoId, time_t ahora) {
    id = nuevoId;
    eliminado = false;
    fechaCreacion = ahora;
    fechaUltimaModificacion = ahora;
}

void Repuesto::registrarModificacion(time_t ahora) {
    fechaUltimaModificacion = ahora;
}

void Repuesto::aplicarBajaLogica(time_t ahora) {
    eliminado = true;
    fechaUltimaModificacion = ahora;
}
