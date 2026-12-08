#ifndef ARCHIVO_HEADER_HPP
#define ARCHIVO_HEADER_HPP

#include <type_traits>

struct ArchivoHeader {
    int cantidadRegistros;   // Total historico (incluye eliminados logicamente)
    int proximoID;           // Siguiente ID a asignar
    int registrosActivos;    // Registros con eliminado == false
    int version;             // Version del formato del archivo (inicia en 1)
};

static_assert(sizeof(ArchivoHeader) == 16,
              "ArchivoHeader debe mantener exactamente 16 bytes");
static_assert(std::is_trivially_copyable<ArchivoHeader>::value,
              "ArchivoHeader debe poder escribirse byte a byte");

#endif
