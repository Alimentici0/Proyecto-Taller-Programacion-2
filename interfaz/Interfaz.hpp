#ifndef INTERFAZ_HPP
#define INTERFAZ_HPP

#include <cstddef>
#include "../persistencia/Resultado.hpp"

class Vehiculo;
class Mecanico;
class Repuesto;
struct VistaOrden;

class Interfaz {
private:
    bool ecoEntrada;
    static const bool MODO_DEPURACION = true;

    // Entrada, salida y mensajes comunes
    bool leerLinea(const char* mensaje, char* destino, size_t capacidad);
    bool leerEntero(const char* mensaje, int& valor);
    bool leerDecimal(const char* mensaje, float& valor);
    void imprimirBordeCaja(char relleno);
    void imprimirLineaCaja(const char* texto);
    const char* mensajeResultado(Resultado r);
    void mostrarError(Resultado r);

    // Submenus
    void menuVehiculos();
    void registrarVehiculoUI();
    void listarVehiculosUI();
    void buscarVehiculoPorIdUI();
    void buscarVehiculoPorPlacaUI();
    void buscarVehiculoPorPropietarioUI();
    void actualizarVehiculoUI();
    void eliminarVehiculoUI();
    void mostrarVehiculo(const Vehiculo& v);
    void mostrarVehiculoEnLinea(const Vehiculo& v);

    void menuMecanicos();
    void registrarMecanicoUI();
    void listarMecanicosUI();
    void buscarMecanicoPorIdUI();
    void darDeBajaMecanicoUI();
    void mostrarMecanico(const Mecanico& m, bool deBaja);

    void menuRepuestos();
    void registrarRepuestoUI();
    void listarRepuestosUI();
    void buscarRepuestoPorIdUI();
    void buscarRepuestoPorCodigoUI();
    void buscarRepuestoPorNombreUI();
    void entradaRepuestoUI();
    void cambiarPrecioRepuestoUI();
    void eliminarRepuestoUI();
    void mostrarRepuestoEnLinea(const Repuesto& r);

    void menuOrdenes();
    void abrirOrdenUI();
    void consultarOrdenPorIdUI();
    void listarOrdenesPorEstadoUI();
    void historialVehiculoUI();
    void mostrarHistorialVehiculo(const char* placa);
    void agregarRepuestoOrdenUI();
    void quitarRepuestoOrdenUI();
    void cerrarOrdenUI();
    void anularOrdenUI();
    void mostrarVistaOrden(const VistaOrden& v);
    void mostrarOrdenEnLinea(const VistaOrden& v);
    bool mostrarOrdenAntesDeOperar(int idOrden, const char* estadoRequerido, const char* requisito);

    void menuReportes();
    void reporteHistorialVehiculoUI();
    void reporteRepuestosMasUsadosUI();
    void reporteFacturacionMecanicosUI();

    void menuMantenimiento();
    void verificarIntegridadUI();
    void crearBackupUI();

public:
    explicit Interfaz(bool eco = false);

    bool pedirYRegistrarTaller();
    void ejecutar(const char* nombreTaller);
};

#endif
