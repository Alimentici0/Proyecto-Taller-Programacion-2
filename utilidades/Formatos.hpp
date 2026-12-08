#ifndef FORMATOS_HPP
#define FORMATOS_HPP

#include <cstddef>
#include <ctime>

class Formatos {
public:
    Formatos() = delete;

    // Copia 'origen' en 'destino' sin desbordarlo, rellenando el resto con '\0'
    // para que los bytes escritos en disco sean deterministas.
    static void copiarTexto(char* destino, size_t capacidad, const char* origen);

    static void aMayusculas(char* texto);
    static void recortarEspacios(char* texto);

    static bool igualesIgnorandoMayusculas(const char* a, const char* b);
    static bool contieneIgnorandoMayusculas(const char* texto, const char* patron);

    // Fechas y marcas de tiempo
    static void obtenerFechaActual(char* fecha); // >= 11 bytes (YYYY-MM-DD)
    static void obtenerMarcaTiempoBackup(char* marca, size_t capacidad);
    static void formatearFechaHora(time_t fecha, char* destino, size_t capacidad);
};

#endif
