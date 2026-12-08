#include "LineaDetalle.hpp"
#include "../utilidades/Validaciones.hpp"

LineaDetalle::LineaDetalle() : idRepuesto(0), cantidad(0), precioUnitario(0.0f) {}

LineaDetalle::LineaDetalle(int idRepuesto_, int cantidad_, float precioUnitario_)
    : LineaDetalle() {
    if (Validaciones::esPositivo(idRepuesto_)) {
        idRepuesto = idRepuesto_;
    }
    setCantidad(cantidad_);
    setPrecioUnitario(precioUnitario_);
}

int LineaDetalle::getIdRepuesto() const { return idRepuesto; }
int LineaDetalle::getCantidad() const { return cantidad; }
float LineaDetalle::getPrecioUnitario() const { return precioUnitario; }
float LineaDetalle::getSubtotal() const { return static_cast<float>(cantidad) * precioUnitario; }

bool LineaDetalle::setCantidad(int nuevaCantidad) {
    if (!Validaciones::esPositivo(nuevaCantidad)) return false;
    cantidad = nuevaCantidad;
    return true;
}

bool LineaDetalle::agregarUnidades(int extra) {
    if (!Validaciones::esPositivo(extra)) return false;
    cantidad += extra;
    return true;
}

bool LineaDetalle::setPrecioUnitario(float nuevoPrecio) {
    if (!Validaciones::esPrecioValido(nuevoPrecio)) return false;
    precioUnitario = nuevoPrecio;
    return true;
}

bool LineaDetalle::estaCompleto() const {
    return Validaciones::esPositivo(idRepuesto) &&
           Validaciones::esPositivo(cantidad) &&
           Validaciones::esPrecioValido(precioUnitario);
}

size_t LineaDetalle::tamano() {
    return sizeof(LineaDetalle);
}
