#include "GestorArchivos.hpp"

#include <filesystem>
#include <fstream>

using namespace std;

bool GestorArchivos::existeArchivo(const char* ruta) {
    ifstream f(ruta, ios::binary);
    return f.good();
}

Resultado GestorArchivos::crearDirectorio(const char* ruta) {
    error_code ec;
    filesystem::create_directories(ruta, ec);
    return ec ? ERR_ARCHIVO : EXITO;
}

Resultado GestorArchivos::copiarArchivoBinario(const char* origen, const char* destino) {
    ifstream in(origen, ios::binary);
    if (!in) return ERR_ARCHIVO;
    ofstream out(destino, ios::binary | ios::trunc);
    if (!out) return ERR_ARCHIVO;

    char bloque[4096];
    while (in.read(bloque, sizeof(bloque)) || in.gcount() > 0) {
        out.write(bloque, in.gcount());
        if (!out) return ERR_ARCHIVO;
    }
    out.flush();
    return out ? EXITO : ERR_ARCHIVO;
}

Resultado GestorArchivos::leerHeader(const char* ruta, ArchivoHeader& header) {
    ifstream f(ruta, ios::binary);
    if (!f) return ERR_ARCHIVO;

    f.seekg(0);
    f.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    if (!f) return ERR_ARCHIVO;
    return EXITO;
}

Resultado GestorArchivos::actualizarHeader(const char* ruta, const ArchivoHeader& header) {
    fstream f(ruta, ios::in | ios::out | ios::binary);
    if (!f) return ERR_ARCHIVO;

    f.seekp(0);
    f.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    f.flush();
    return f ? EXITO : ERR_ARCHIVO;
}

Resultado GestorArchivos::inicializarArchivo(const char* ruta) {
    if (!existeArchivo(ruta)) {
        ofstream out(ruta, ios::binary);
        if (!out) return ERR_ARCHIVO;

        ArchivoHeader inicial;
        inicial.cantidadRegistros = 0;
        inicial.proximoID = 1;
        inicial.registrosActivos = 0;
        inicial.version = 1;

        out.write(reinterpret_cast<const char*>(&inicial), sizeof(ArchivoHeader));
        out.flush();
        if (!out) return ERR_ARCHIVO;
    }

    ArchivoHeader comprobacion;
    return leerHeader(ruta, comprobacion);
}

Resultado GestorArchivos::inicializarTodosLosArchivos(const char*& rutaConProblema) {
    rutaConProblema = CARPETA_DATOS;
    if (crearDirectorio(CARPETA_DATOS) != EXITO) return ERR_ARCHIVO;

    const char* entidades[] = { RUTA_VEHICULOS, RUTA_MECANICOS, RUTA_REPUESTOS, RUTA_ORDENES };
    for (const char* ruta : entidades) {
        rutaConProblema = ruta;
        if (inicializarArchivo(ruta) != EXITO) return ERR_ARCHIVO;
    }
    rutaConProblema = nullptr;
    return EXITO;
}

long GestorArchivos::posicionRegistro(int indiceFisico, size_t tamRegistro) {
    return static_cast<long>(sizeof(ArchivoHeader))
         + static_cast<long>(indiceFisico) * static_cast<long>(tamRegistro);
}

long GestorArchivos::posicionPorID(int id, size_t tamRegistro) {
    return posicionRegistro(id - 1, tamRegistro);
}

Resultado GestorArchivos::contarRegistrosEnDisco(const char* ruta, size_t tamRegistro,
                                                 int& cantidad, long* bytesSobrantes) {
    ifstream f(ruta, ios::binary | ios::ate);
    if (!f) return ERR_ARCHIVO;

    long tamanoTotal = static_cast<long>(f.tellg());
    long tamanoHeader = static_cast<long>(sizeof(ArchivoHeader));
    if (tamanoTotal < tamanoHeader) return ERR_ARCHIVO;

    long bytesDeRegistros = tamanoTotal - tamanoHeader;
    cantidad = static_cast<int>(bytesDeRegistros / static_cast<long>(tamRegistro));
    if (bytesSobrantes) *bytesSobrantes = bytesDeRegistros % static_cast<long>(tamRegistro);
    return EXITO;
}

Resultado GestorArchivos::leerRegistroFisico(const char* ruta, size_t tamRegistro,
                                             int indiceFisico, void* destino) {
    ifstream f(ruta, ios::binary);
    if (!f) return ERR_ARCHIVO;

    f.seekg(posicionRegistro(indiceFisico, tamRegistro));
    f.read(static_cast<char*>(destino), static_cast<streamsize>(tamRegistro));
    return f ? EXITO : ERR_ARCHIVO;
}
