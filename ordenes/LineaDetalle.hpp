#ifndef LINEA_DETALLE_HPP
#define LINEA_DETALLE_HPP

#include <cstddef>
#include <type_traits>

class LineaDetalle {
private:
    int   idRepuesto;
    int   cantidad;
    float precioUnitario;

public:
    LineaDetalle();
    LineaDetalle(int idRepuesto, int cantidad, float precioUnitario);

    int   getIdRepuesto() const;
    int   getCantidad() const;
    float getPrecioUnitario() const;
    float getSubtotal() const;

    bool setCantidad(int nuevaCantidad);
    bool agregarUnidades(int extra);
    bool setPrecioUnitario(float nuevoPrecio);

    bool estaCompleto() const;
    static size_t tamano();
};

static_assert(sizeof(LineaDetalle) == 12,
              "LineaDetalle debe mantener exactamente 12 bytes para compatibilidad con Proyecto 2");
static_assert(std::is_trivially_copyable<LineaDetalle>::value,
              "LineaDetalle debe poder escribirse byte a byte");

#endif
