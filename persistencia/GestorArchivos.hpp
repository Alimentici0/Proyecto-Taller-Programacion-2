#ifndef GESTOR_ARCHIVOS_HPP
#define GESTOR_ARCHIVOS_HPP

#include <cstddef>
#include <ctime>
#include <fstream>
#include "ArchivoHeader.hpp"
#include "Constantes.hpp"
#include "Resultado.hpp"

class GestorArchivos {
public:
    GestorArchivos() = delete;

    // ----------------------------------------------------------------
    // Utilidades de archivos y directorios
    // ----------------------------------------------------------------
    static bool      existeArchivo(const char* ruta);
    static Resultado crearDirectorio(const char* ruta);
    static Resultado copiarArchivoBinario(const char* origen, const char* destino);

    // ----------------------------------------------------------------
    // Operaciones sobre el header
    // ----------------------------------------------------------------
    static Resultado inicializarArchivo(const char* ruta);
    static Resultado leerHeader(const char* ruta, ArchivoHeader& header);
    static Resultado actualizarHeader(const char* ruta, const ArchivoHeader& header);
    static Resultado inicializarTodosLosArchivos(const char*& rutaConProblema);

    // ----------------------------------------------------------------
    // Calculo de posiciones (acceso directo por ID)
    // ----------------------------------------------------------------
    static long posicionRegistro(int indiceFisico, size_t tamRegistro);
    static long posicionPorID(int id, size_t tamRegistro);

    // ----------------------------------------------------------------
    // Bajo nivel para mantenimiento
    // ----------------------------------------------------------------
    static Resultado contarRegistrosEnDisco(const char* ruta, size_t tamRegistro,
                                            int& cantidad, long* bytesSobrantes = nullptr);
    static Resultado leerRegistroFisico(const char* ruta, size_t tamRegistro,
                                        int indiceFisico, void* destino);

    // ----------------------------------------------------------------
    // Operaciones genericas de registro (templates en .hpp)
    // Interfaz minima requerida en T:
    //   - int  getId() const
    //   - bool estaEliminado() const
    //   - void inicializarParaPersistencia(int nuevoId, time_t ahora)
    //   - void registrarModificacion(time_t ahora)
    //   - void aplicarBajaLogica(time_t ahora)
    //   - static size_t tamano()
    // ----------------------------------------------------------------
    template <typename T>
    static Resultado guardar(const char* ruta, const T& nuevo, int& idAsignado);

    template <typename T>
    static Resultado leerPorID(const char* ruta, int id, T& destino, long* posicionLeida = nullptr);

    template <typename T>
    static Resultado sobrescribir(const char* ruta, T& registro);

    template <typename T>
    static Resultado marcarEliminado(const char* ruta, int id);

    template <typename T>
    static Resultado contarActivos(const char* ruta, int& cantidad);

    // Recorrido generico: 'accion(const T&)' retorna true para continuar, false para detener.
    template <typename T, typename Accion>
    static Resultado recorrer(const char* ruta, Accion accion, bool soloActivos = false);

    // Registro unico sin header (ej. taller.bin)
    template <typename T>
    static Resultado guardarRegistroUnico(const char* ruta, const T& registro);

    template <typename T>
    static Resultado leerRegistroUnico(const char* ruta, T& destino);
};

// ====================================================================
// Implementaciones template (deben residir en el .hpp)
// ====================================================================

template <typename T>
Resultado GestorArchivos::guardar(const char* ruta, const T& nuevo, int& idAsignado) {
    ArchivoHeader h;
    Resultado r = leerHeader(ruta, h);
    if (r != EXITO) return r;

    T copia = nuevo;
    copia.inicializarParaPersistencia(h.proximoID, std::time(nullptr));

    std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!f) return ERR_ARCHIVO;

    f.seekp(posicionRegistro(h.cantidadRegistros, T::tamano()));
    f.write(reinterpret_cast<const char*>(&copia), static_cast<std::streamsize>(T::tamano()));
    f.flush();
    if (!f) return ERR_ARCHIVO;
    f.close();

    h.cantidadRegistros++;
    h.registrosActivos++;
    h.proximoID++;
    r = actualizarHeader(ruta, h);
    if (r != EXITO) return r;

    idAsignado = copia.getId();
    return EXITO;
}

template <typename T>
Resultado GestorArchivos::leerPorID(const char* ruta, int id, T& destino, long* posicionLeida) {
    ArchivoHeader h;
    Resultado r = leerHeader(ruta, h);
    if (r != EXITO) return r;

    if (id < 1 || id > h.cantidadRegistros) return ERR_NO_EXISTE;

    std::ifstream f(ruta, std::ios::binary);
    if (!f) return ERR_ARCHIVO;

    long posicion = posicionPorID(id, T::tamano());
    f.seekg(posicion);
    f.read(reinterpret_cast<char*>(&destino), static_cast<std::streamsize>(T::tamano()));
    if (!f) return ERR_ARCHIVO;

    if (posicionLeida) *posicionLeida = posicion;
    return EXITO;
}

template <typename T>
Resultado GestorArchivos::sobrescribir(const char* ruta, T& registro) {
    ArchivoHeader h;
    Resultado r = leerHeader(ruta, h);
    if (r != EXITO) return r;

    if (registro.getId() < 1 || registro.getId() > h.cantidadRegistros) {
        return ERR_NO_EXISTE;
    }

    registro.registrarModificacion(std::time(nullptr));

    std::fstream f(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!f) return ERR_ARCHIVO;

    f.seekp(posicionPorID(registro.getId(), T::tamano()));
    f.write(reinterpret_cast<const char*>(&registro), static_cast<std::streamsize>(T::tamano()));
    f.flush();
    return f ? EXITO : ERR_ARCHIVO;
}

template <typename T>
Resultado GestorArchivos::marcarEliminado(const char* ruta, int id) {
    T registro;
    Resultado r = leerPorID(ruta, id, registro);
    if (r != EXITO) return r;
    if (registro.estaEliminado()) return ERR_ELIMINADO;

    registro.aplicarBajaLogica(std::time(nullptr));
    r = sobrescribir(ruta, registro);
    if (r != EXITO) return r;

    ArchivoHeader h;
    r = leerHeader(ruta, h);
    if (r != EXITO) return r;
    h.registrosActivos--;
    return actualizarHeader(ruta, h);
}

template <typename T>
Resultado GestorArchivos::contarActivos(const char* ruta, int& cantidad) {
    ArchivoHeader h;
    Resultado r = leerHeader(ruta, h);
    if (r != EXITO) return r;
    cantidad = h.registrosActivos;
    return EXITO;
}

template <typename T, typename Accion>
Resultado GestorArchivos::recorrer(const char* ruta, Accion accion, bool soloActivos) {
    ArchivoHeader h;
    Resultado r = leerHeader(ruta, h);
    if (r != EXITO) return r;

    std::ifstream f(ruta, std::ios::binary);
    if (!f) return ERR_ARCHIVO;

    f.seekg(posicionRegistro(0, T::tamano()));
    for (int i = 0; i < h.cantidadRegistros; i++) {
        T actual;
        f.read(reinterpret_cast<char*>(&actual), static_cast<std::streamsize>(T::tamano()));
        if (!f) return ERR_ARCHIVO;
        if (soloActivos && actual.estaEliminado()) continue;
        if (!accion(actual)) break;
    }
    return EXITO;
}

template <typename T>
Resultado GestorArchivos::guardarRegistroUnico(const char* ruta, const T& registro) {
    std::ofstream f(ruta, std::ios::binary | std::ios::trunc);
    if (!f) return ERR_ARCHIVO;
    f.write(reinterpret_cast<const char*>(&registro), static_cast<std::streamsize>(T::tamano()));
    f.flush();
    return f ? EXITO : ERR_ARCHIVO;
}

template <typename T>
Resultado GestorArchivos::leerRegistroUnico(const char* ruta, T& destino) {
    std::ifstream f(ruta, std::ios::binary);
    if (!f) return ERR_ARCHIVO;
    f.read(reinterpret_cast<char*>(&destino), static_cast<std::streamsize>(T::tamano()));
    return f ? EXITO : ERR_ARCHIVO;
}

#endif
