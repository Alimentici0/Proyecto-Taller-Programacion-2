#ifndef MECANICO_HPP
#define MECANICO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Mecanico {
private:
    int    id;
    char   nombre[100];
    char   cedula[20];
    char   especialidad[20];
    char   fechaIngreso[11];

    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Mecanico();
    Mecanico(const char* nombre, const char* cedula,
             const char* especialidad, const char* fechaIngreso);

    int         getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    bool setNombre(const char* nuevoNombre);
    bool setEspecialidad(const char* nuevaEspecialidad);
    bool setFechaIngreso(const char* nuevaFecha);

    bool estaCompleto() const;
    static size_t tamano();
    static bool especialidadValida(const char* especialidad);

    // Interfaz minima para GestorArchivos
    void inicializarParaPersistencia(int nuevoId, time_t ahora);
    void registrarModificacion(time_t ahora);
    void aplicarBajaLogica(time_t ahora);
};

static_assert(sizeof(Mecanico) == 176,
              "Mecanico debe mantener exactamente 176 bytes para compatibilidad con Proyecto 2");
static_assert(std::is_trivially_copyable<Mecanico>::value,
              "Mecanico debe poder escribirse byte a byte");

#endif
