#ifndef REPUESTO_HPP
#define REPUESTO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>

class Repuesto {
private:
    int    id;
    char   codigo[20];
    char   nombre[100];
    char   marca[50];
    float  precio;
    int    stock;
    int    stockMinimo;

    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    Repuesto();
    Repuesto(const char* codigo, const char* nombre, const char* marca,
             float precio, int stock, int stockMinimo);

    int         getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float       getPrecio() const;
    int         getStock() const;
    int         getStockMinimo() const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    bool setNombre(const char* nuevoNombre);
    bool setMarca(const char* nuevaMarca);
    bool setPrecio(float nuevoPrecio);
    bool setStock(int nuevoStock);
    bool setStockMinimo(int nuevoStockMinimo);

    bool agregarStock(int cantidad);
    bool descontarStock(int cantidad);
    bool estaBajoStock() const;

    bool estaCompleto() const;
    static size_t tamano();

    // Interfaz minima para GestorArchivos
    void inicializarParaPersistencia(int nuevoId, time_t ahora);
    void registrarModificacion(time_t ahora);
    void aplicarBajaLogica(time_t ahora);
};

static_assert(sizeof(Repuesto) == 208,
              "Repuesto debe mantener exactamente 208 bytes para compatibilidad con Proyecto 2");
static_assert(std::is_trivially_copyable<Repuesto>::value,
              "Repuesto debe poder escribirse byte a byte");

#endif
