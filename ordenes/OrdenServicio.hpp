#ifndef ORDEN_SERVICIO_HPP
#define ORDEN_SERVICIO_HPP

#include <cstddef>
#include <ctime>
#include <type_traits>
#include "LineaDetalle.hpp"
#include "../persistencia/Constantes.hpp"
#include "../persistencia/Resultado.hpp"

class OrdenServicio {
private:
    int    id;
    int    idVehiculo;
    int    idMecanico;
    char   fechaApertura[11];
    char   fechaCierre[11];
    char   estado[12];
    char   descripcionFalla[200];
    int    kilometrajeIngreso;
    float  manoObra;

    int          numLineas;
    LineaDetalle lineas[MAX_LINEAS_ORDEN];

    bool   eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;

public:
    OrdenServicio();
    OrdenServicio(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                  const char* descripcionFalla);

    // Getters
    int         getId() const;
    int         getIdVehiculo() const;
    int         getIdMecanico() const;
    const char* getFechaApertura() const;
    const char* getFechaCierre() const;
    const char* getEstado() const;
    const char* getDescripcionFalla() const;
    int         getKilometrajeIngreso() const;
    float       getManoObra() const;
    int         getNumLineas() const;
    const LineaDetalle& getLinea(int indice) const;
    bool        estaEliminado() const;
    time_t      getFechaCreacion() const;
    time_t      getFechaUltimaModificacion() const;

    bool estaAbierta() const;
    bool estaCerrada() const;
    bool estaAnulada() const;

    // Setters con validacion
    bool setDescripcionFalla(const char* nuevaDescripcion);
    bool setKilometrajeIngreso(int nuevoKilometraje);
    bool setManoObra(float nuevaManoObra);

    // Reglas sobre las lineas de detalle (seccion 3.3)
    int       buscarIndiceLinea(int idRepuesto) const;
    bool      contieneRepuesto(int idRepuesto) const;
    Resultado agregarLinea(int idRepuesto, int cantidad, float precioUnitario);
    Resultado quitarLinea(int idRepuesto, int& cantidadLiberada);
    float     calcularTotalRepuestos() const;
    float     calcularTotal() const;

    // Transiciones de estado propias del registro
    Resultado cerrar(float montoManoObra);
    Resultado anular();

    bool estaCompleto() const;
    static size_t tamano();

    // Interfaz minima para GestorArchivos
    void inicializarParaPersistencia(int nuevoId, time_t ahora);
    void registrarModificacion(time_t ahora);
    void aplicarBajaLogica(time_t ahora);
};

static_assert(sizeof(OrdenServicio) == 520,
              "OrdenServicio debe mantener exactamente 520 bytes para compatibilidad con Proyecto 2");
static_assert(std::is_trivially_copyable<OrdenServicio>::value,
              "OrdenServicio debe poder escribirse byte a byte");

#endif
