#ifndef VEHICULO_HPP
#define VEHICULO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Vehiculo {
private:
    int    id;
    char   placa[10];
    char   marca[50];
    char   modelo[50];
    int    anio;
    int    kilometraje;
    char   nombrePropietario[100];
    char   cedulaPropietario[20];
    char   telefonoPropietario[20];

    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Vehiculo();
    Vehiculo(const char* placa, const char* marca, const char* modelo,
             int anio, int kilometraje, const char* nombrePropietario,
             const char* cedulaPropietario, const char* telefonoPropietario);

    // Getters
    int         getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int         getAnio() const;
    int         getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    // Setters con validacion (si falla, conserva el valor anterior)
    bool setMarca(const char* nuevaMarca);
    bool setModelo(const char* nuevoModelo);
    bool setAnio(int nuevoAnio);
    bool setKilometraje(int nuevoKilometraje);
    bool setNombrePropietario(const char* nuevoNombre);
    bool setCedulaPropietario(const char* nuevaCedula);
    bool setTelefonoPropietario(const char* nuevoTelefono);

    // Verificacion de completitud y tamano
    bool estaCompleto() const;
    static size_t tamano();

    // Interfaz minima para GestorArchivos
    void inicializarParaPersistencia(int nuevoId, time_t ahora);
    void registrarModificacion(time_t ahora);
    void aplicarBajaLogica(time_t ahora);
};

static_assert(sizeof(Vehiculo) == 288,
              "Vehiculo debe mantener exactamente 288 bytes para compatibilidad con Proyecto 2");
static_assert(std::is_trivially_copyable<Vehiculo>::value,
              "Vehiculo debe poder escribirse byte a byte");

#endif
