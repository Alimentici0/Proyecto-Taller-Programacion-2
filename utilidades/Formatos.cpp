#include "Formatos.hpp"

#include <cstring>
#include <cctype>
#include <cstdio>

using namespace std;

void Formatos::copiarTexto(char* destino, size_t capacidad, const char* origen) {
    if (!destino || capacidad == 0) return;
    memset(destino, 0, capacidad);
    if (origen) {
        strncpy(destino, origen, capacidad - 1);
    }
}

void Formatos::aMayusculas(char* texto) {
    if (!texto) return;
    for (size_t i = 0; texto[i] != '\0'; i++) {
        texto[i] = static_cast<char>(toupper(static_cast<unsigned char>(texto[i])));
    }
}

void Formatos::recortarEspacios(char* texto) {
    if (!texto) return;
    size_t inicio = 0;
    while (texto[inicio] != '\0' && isspace(static_cast<unsigned char>(texto[inicio]))) {
        inicio++;
    }

    size_t fin = strlen(texto);
    while (fin > inicio && isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        fin--;
    }

    size_t largo = fin - inicio;
    memmove(texto, texto + inicio, largo);
    texto[largo] = '\0';
}

bool Formatos::igualesIgnorandoMayusculas(const char* a, const char* b) {
    if (!a || !b) return a == b;
    size_t i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (toupper(static_cast<unsigned char>(a[i])) !=
            toupper(static_cast<unsigned char>(b[i]))) {
            return false;
        }
        i++;
    }
    return a[i] == b[i];
}

bool Formatos::contieneIgnorandoMayusculas(const char* texto, const char* patron) {
    if (!texto || !patron) return false;
    size_t largoPatron = strlen(patron);
    size_t largoTexto = strlen(texto);
    if (largoPatron == 0) return true;
    if (largoPatron > largoTexto) return false;

    for (size_t i = 0; i + largoPatron <= largoTexto; i++) {
        size_t j = 0;
        while (j < largoPatron &&
               toupper(static_cast<unsigned char>(texto[i + j])) ==
               toupper(static_cast<unsigned char>(patron[j]))) {
            j++;
        }
        if (j == largoPatron) return true;
    }
    return false;
}

void Formatos::obtenerFechaActual(char* fecha) {
    if (!fecha) return;
    time_t ahora = time(nullptr);
    tm* local = localtime(&ahora);
    strftime(fecha, 11, "%Y-%m-%d", local);
}

void Formatos::obtenerMarcaTiempoBackup(char* marca, size_t capacidad) {
    if (!marca || capacidad == 0) return;
    time_t ahora = time(nullptr);
    tm* local = localtime(&ahora);
    strftime(marca, capacidad, "%Y-%m-%d_%H-%M", local);
}

void Formatos::formatearFechaHora(time_t fecha, char* destino, size_t capacidad) {
    if (!destino || capacidad == 0) return;
    if (fecha == 0) {
        copiarTexto(destino, capacidad, "N/A");
        return;
    }
    tm* local = localtime(&fecha);
    if (!local) {
        copiarTexto(destino, capacidad, "N/A");
        return;
    }
    strftime(destino, capacidad, "%Y-%m-%d %H:%M", local);
}
