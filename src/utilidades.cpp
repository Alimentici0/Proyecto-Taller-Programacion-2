#include "utilidades.h"
#include "../utilidades/Formatos.hpp"
#include "../utilidades/Validaciones.hpp"

void copiarTexto(char* destino, size_t capacidad, const char* origen) {
    Formatos::copiarTexto(destino, capacidad, origen);
}

void aMayusculas(char* texto) {
    Formatos::aMayusculas(texto);
}

void recortarEspacios(char* texto) {
    Formatos::recortarEspacios(texto);
}

bool textoVacio(const char* texto) {
    return Validaciones::textoVacio(texto);
}

bool igualesIgnorandoMayusculas(const char* a, const char* b) {
    return Formatos::igualesIgnorandoMayusculas(a, b);
}

bool contieneIgnorandoMayusculas(const char* texto, const char* patron) {
    return Formatos::contieneIgnorandoMayusculas(texto, patron);
}

bool fechaValida(const char* fecha) {
    return Validaciones::fechaValida(fecha);
}

void obtenerFechaActual(char* fecha) {
    Formatos::obtenerFechaActual(fecha);
}

void obtenerMarcaTiempoBackup(char* marca, size_t capacidad) {
    Formatos::obtenerMarcaTiempoBackup(marca, capacidad);
}
