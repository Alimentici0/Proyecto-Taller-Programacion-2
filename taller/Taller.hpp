#ifndef TALLER_HPP
#define TALLER_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Taller {
private:
    char   nombre[100];
    char   rif[20];
    char   direccion[200];
    char   telefono[20];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Taller();
    Taller(const char* nombre, const char* rif,
           const char* direccion, const char* telefono);

    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    bool setNombre(const char* nuevoNombre);
    bool setRif(const char* nuevoRif);
    bool setDireccion(const char* nuevaDireccion);
    bool setTelefono(const char* nuevoTelefono);

    bool estaCompleto() const;
    static size_t tamano();

    void inicializarParaPersistencia(time_t ahora);
};

static_assert(sizeof(Taller) == 360,
              "Taller debe mantener exactamente 360 bytes para compatibilidad con Proyecto 2");
static_assert(std::is_trivially_copyable<Taller>::value,
              "Taller debe poder escribirse byte a byte");

#endif
