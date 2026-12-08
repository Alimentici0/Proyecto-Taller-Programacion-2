#include "Interfaz.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../ordenes/Reportes.hpp"
#include "../persistencia/Constantes.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Formatos.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../vehiculos/Vehiculo.hpp"

#include <cstring>
#include <iomanip>
#include <iostream>

using namespace std;

static void imprimirDinero(float valor) {
    cout << "$" << fixed << setprecision(2) << valor;
}

void Interfaz::mostrarVistaOrden(const VistaOrden& v) {
    const OrdenServicio& o = v.orden;
    cout << "  ORDEN #" << o.getId() << " [" << o.getEstado() << "]\n"
         << "  Apertura: " << o.getFechaApertura();
    if (!o.estaAbierta() && o.getFechaCierre()[0] != '\0') {
        cout << " | Cierre: " << o.getFechaCierre();
    }
    cout << "\n  Vehiculo: " << v.placa << " - " << v.descripcionVehiculo
         << " | Propietario: " << v.propietario
         << "\n  Mecanico: " << v.nombreMecanico << (v.mecanicoDeBaja ? " [dado de baja]" : "")
         << "\n  Falla: " << o.getDescripcionFalla()
         << "\n  Km de ingreso: " << o.getKilometrajeIngreso() << "\n";

    cout << "  Detalle de repuestos:\n";
    if (o.getNumLineas() == 0) cout << "    (sin repuestos)\n";
    for (int i = 0; i < o.getNumLineas(); i++) {
        const LineaDetalle& l = o.getLinea(i);
        Repuesto rep;
        Resultado r = OperacionesRepuestos::obtenerPorID(l.getIdRepuesto(), rep);
        const char* codigo = (r == EXITO || r == ERR_ELIMINADO) ? rep.getCodigo() : "?";
        const char* nombre = (r == EXITO || r == ERR_ELIMINADO) ? rep.getNombre() : "(repuesto no encontrado)";
        cout << "    " << (i + 1) << ". " << codigo << " " << nombre
             << "  x" << l.getCantidad() << " a ";
        imprimirDinero(l.getPrecioUnitario());
        cout << " = ";
        imprimirDinero(l.getSubtotal());
        cout << "\n";
    }
    cout << "  Repuestos: "; imprimirDinero(v.totalRepuestos);
    cout << " | Mano de obra: "; imprimirDinero(o.getManoObra());
    cout << " | TOTAL: "; imprimirDinero(v.total);
    cout << "\n";
}

void Interfaz::mostrarOrdenEnLinea(const VistaOrden& v) {
    cout << "Orden #" << v.orden.getId() << " | " << v.orden.getFechaApertura()
         << " | " << v.orden.getEstado()
         << " | " << v.placa << " " << v.descripcionVehiculo
         << " | Mec: " << v.nombreMecanico << " | Total: ";
    imprimirDinero(v.total);
    cout << "\n";
}

bool Interfaz::mostrarOrdenAntesDeOperar(int idOrden, const char* /*estadoRequerido*/, const char* requisito) {
    OrdenServicio o;
    if (OperacionesOrdenes::obtenerPorID(idOrden, o) == EXITO) {
        cout << "ERROR: la orden #" << idOrden << " esta " << o.getEstado() << "; " << requisito << ".\n";
        return true;
    }
    return false;
}

void Interfaz::abrirOrdenUI() {
    int idVehiculo, idMecanico, km;
    char descripcion[200];
    cout << "\n--- ABRIR ORDEN DE SERVICIO ---\n";
    if (!leerEntero("ID del vehiculo: ", idVehiculo)) return;

    Vehiculo veh;
    Resultado r = OperacionesVehiculos::obtenerPorID(idVehiculo, veh);
    if (r == EXITO) {
        cout << "  -> " << veh.getPlaca() << " " << veh.getMarca() << " " << veh.getModelo()
             << " (km actual: " << veh.getKilometraje() << ")\n";
    }

    if (!leerEntero("ID del mecanico: ", idMecanico)) return;
    Mecanico mec;
    r = OperacionesMecanicos::obtenerPorID(idMecanico, mec);
    if (r == EXITO) {
        cout << "  -> " << mec.getNombre() << " (" << mec.getEspecialidad() << ")\n";
    }

    if (!leerEntero("Kilometraje de ingreso: ", km)) return;
    if (!leerLinea("Descripcion de la falla: ", descripcion, sizeof(descripcion))) return;

    int idOrden;
    r = OperacionesOrdenes::abrir(idVehiculo, idMecanico, km, descripcion, idOrden);
    if (r == EXITO) {
        VistaOrden v;
        OperacionesOrdenes::obtenerVista(idOrden, v);
        cout << "Exito! Orden #" << idOrden << " abierta para " << v.placa << " - " << v.descripcionVehiculo
             << " con el mecanico " << v.nombreMecanico << ".\n";
    } else if (r == ERR_KILOMETRAJE_INVALIDO) {
        cout << "ERROR: el kilometraje de ingreso (" << km << ") no puede ser menor al registrado del vehiculo ("
             << veh.getKilometraje() << ").\n";
    } else if (r == ERR_VEHICULO_CON_ORDEN_ABIERTA) {
        cout << "ERROR: el vehiculo " << veh.getPlaca() << " ya tiene una orden ABIERTA.\n";
    } else if (r == ERR_MECANICO_LIMITE_ORDENES) {
        cout << "ERROR: " << mec.getNombre() << " ya tiene " << MAX_ORDENES_ABIERTAS_MECANICO
             << " ordenes ABIERTAS (limite).\n";
    } else {
        mostrarError(r);
    }
}

void Interfaz::consultarOrdenPorIdUI() {
    int id;
    cout << "\n--- VER ORDEN ---\n";
    if (!leerEntero("ID de la orden: ", id)) return;

    VistaOrden v;
    Resultado r = OperacionesOrdenes::obtenerVista(id, v);
    if (r == EXITO) mostrarVistaOrden(v);
    else if (r == ERR_ORDEN_NO_EXISTE) cout << "No existe ninguna orden con el ID " << id << ".\n";
    else mostrarError(r);
}

void Interfaz::listarOrdenesPorEstadoUI() {
    char estado[12];
    cout << "\n--- LISTAR ORDENES POR ESTADO ---\n";
    if (!leerLinea("Estado (ABIERTA/CERRADA/ANULADA): ", estado, sizeof(estado))) return;
    Formatos::aMayusculas(estado);
    if (strcmp(estado, ESTADO_ABIERTA) != 0 && strcmp(estado, ESTADO_CERRADA) != 0 &&
        strcmp(estado, ESTADO_ANULADA) != 0) {
        cout << "Estado invalido. Use ABIERTA, CERRADA o ANULADA.\n";
        return;
    }

    int total;
    Resultado r = OperacionesOrdenes::cantidadRegistradas(total);
    if (r != EXITO) { mostrarError(r); return; }

    int mostradas = 0;
    for (int id = 1; id <= total; id++) {
        VistaOrden v;
        r = OperacionesOrdenes::obtenerVista(id, v);
        if (r != EXITO) { mostrarError(r); return; }
        if (strcmp(v.orden.getEstado(), estado) != 0) continue;
        mostrarOrdenEnLinea(v);
        mostradas++;
    }
    if (mostradas == 0) cout << "No hay ordenes en estado " << estado << ".\n";
    else cout << mostradas << " orden(es) " << estado << ".\n";
}

void Interfaz::mostrarHistorialVehiculo(const char* placa) {
    Vehiculo veh;
    Resultado r = OperacionesVehiculos::obtenerPorPlaca(placa, veh);
    if (r == ERR_NO_EXISTE) { cout << "No hay ningun vehiculo activo con la placa " << placa << ".\n"; return; }
    if (r != EXITO) { mostrarError(r); return; }

    cout << "\nVehiculo: " << veh.getPlaca() << " - " << veh.getMarca() << " " << veh.getModelo()
         << " (" << veh.getAnio() << ") | Propietario: " << veh.getNombrePropietario() << "\n";

    int ids[MAX_HISTORIAL_VEHICULO];
    int cantidad;
    bool hayMas;
    r = OperacionesOrdenes::buscarPorVehiculo(veh.getId(), ids, MAX_HISTORIAL_VEHICULO, cantidad, hayMas);
    if (r != EXITO) { mostrarError(r); return; }

    if (cantidad == 0) { cout << "Este vehiculo no tiene ordenes de servicio.\n"; return; }
    for (int i = 0; i < cantidad; i++) {
        VistaOrden v;
        if (OperacionesOrdenes::obtenerVista(ids[i], v) != EXITO) continue;
        cout << "-----\n";
        mostrarVistaOrden(v);
    }
    cout << "-----\n" << cantidad << " orden(es).";
    if (hayMas) cout << " (hay mas ordenes; se muestran las primeras " << MAX_HISTORIAL_VEHICULO << ")";
    cout << "\n";

    float facturado;
    if (Reportes::totalFacturadoVehiculo(veh.getId(), facturado) == EXITO) {
        cout << "Total facturado (solo ordenes CERRADAS): ";
        imprimirDinero(facturado);
        cout << "\n";
    }
}

void Interfaz::historialVehiculoUI() {
    char placa[10];
    cout << "\n--- HISTORIAL DE UN VEHICULO ---\n";
    if (!leerLinea("Placa: ", placa, sizeof(placa))) return;
    mostrarHistorialVehiculo(placa);
}

void Interfaz::agregarRepuestoOrdenUI() {
    int idOrden, idRepuesto, cantidad;
    cout << "\n--- AGREGAR REPUESTO A UNA ORDEN ---\n";
    if (!leerEntero("ID de la orden: ", idOrden)) return;
    if (!leerEntero("ID del repuesto: ", idRepuesto)) return;

    Repuesto rep;
    Resultado r = OperacionesRepuestos::obtenerPorID(idRepuesto, rep);
    if (r == EXITO) {
        cout << "  -> " << rep.getCodigo() << " " << rep.getNombre()
             << " | Stock disponible: " << rep.getStock() << " | Precio: ";
        imprimirDinero(rep.getPrecio());
        cout << "\n";
    }
    if (!leerEntero("Cantidad: ", cantidad)) return;

    r = OperacionesOrdenes::agregarRepuesto(idOrden, idRepuesto, cantidad);
    if (r == EXITO) {
        Repuesto despues;
        OperacionesRepuestos::obtenerPorID(idRepuesto, despues);
        cout << "Agregado: " << cantidad << " x " << despues.getNombre() << " a la orden #" << idOrden
             << ". Stock restante: " << despues.getStock() << ".\n";
    } else if (r == ERR_STOCK_INSUFICIENTE) {
        cout << "ERROR: stock insuficiente de " << rep.getNombre() << ": hay " << rep.getStock()
             << " y se pidieron " << cantidad << ".\n";
    } else if (r == ERR_LIMITE_LINEAS) {
        cout << "ERROR: la orden #" << idOrden << " ya tiene el maximo de " << MAX_LINEAS_ORDEN
             << " lineas de detalle; el repuesto NO se agrego.\n";
    } else if (r != ERR_ESTADO_INCORRECTO ||
               !mostrarOrdenAntesDeOperar(idOrden, ESTADO_ABIERTA, "solo se pueden agregar repuestos a ordenes ABIERTAS")) {
        mostrarError(r);
    }
}

void Interfaz::quitarRepuestoOrdenUI() {
    int idOrden, idRepuesto;
    cout << "\n--- QUITAR REPUESTO DE UNA ORDEN ---\n";
    if (!leerEntero("ID de la orden: ", idOrden)) return;
    if (!leerEntero("ID del repuesto a quitar: ", idRepuesto)) return;

    Repuesto antes;
    bool conocido = (OperacionesRepuestos::obtenerPorID(idRepuesto, antes) != ERR_NO_EXISTE);
    Resultado r = OperacionesOrdenes::quitarRepuesto(idOrden, idRepuesto);
    if (r == EXITO) {
        Repuesto despues;
        OperacionesRepuestos::obtenerPorID(idRepuesto, despues);
        cout << "Linea eliminada de la orden #" << idOrden << ". Las unidades volvieron al inventario";
        if (conocido) cout << " (" << despues.getNombre() << ": stock " << despues.getStock() << ")";
        cout << ".\n";
    } else if (r != ERR_ESTADO_INCORRECTO ||
               !mostrarOrdenAntesDeOperar(idOrden, ESTADO_ABIERTA, "solo se pueden quitar repuestos de ordenes ABIERTAS")) {
        mostrarError(r);
    }
}

void Interfaz::cerrarOrdenUI() {
    int idOrden;
    float manoObra;
    cout << "\n--- CERRAR ORDEN ---\n";
    if (!leerEntero("ID de la orden: ", idOrden)) return;
    if (!leerDecimal("Mano de obra ($): ", manoObra)) return;

    Resultado r = OperacionesOrdenes::cerrar(idOrden, manoObra);
    if (r == EXITO) {
        VistaOrden v;
        OperacionesOrdenes::obtenerVista(idOrden, v);
        cout << "Orden #" << idOrden << " CERRADA el " << v.orden.getFechaCierre() << ". Total a cobrar: ";
        imprimirDinero(v.total);
        cout << "\n";
    } else if (r != ERR_ESTADO_INCORRECTO ||
               !mostrarOrdenAntesDeOperar(idOrden, ESTADO_ABIERTA, "solo se pueden cerrar ordenes ABIERTAS")) {
        mostrarError(r);
    }
}

void Interfaz::anularOrdenUI() {
    int idOrden;
    cout << "\n--- ANULAR ORDEN ---\n";
    if (!leerEntero("ID de la orden: ", idOrden)) return;

    Resultado r = OperacionesOrdenes::anular(idOrden);
    if (r == EXITO) {
        cout << "Orden #" << idOrden << " ANULADA. Los repuestos de todas sus lineas volvieron al inventario.\n";
    } else if (r != ERR_ESTADO_INCORRECTO ||
               !mostrarOrdenAntesDeOperar(idOrden, ESTADO_ABIERTA, "solo se pueden anular ordenes ABIERTAS o CERRADAS")) {
        mostrarError(r);
    }
}

void Interfaz::menuOrdenes() {
    int opcion = -1;
    do {
        cout << "\n--- ORDENES DE SERVICIO ---\n"
             << "1. Abrir orden\n"
             << "2. Ver orden por ID\n"
             << "3. Listar ordenes por estado\n"
             << "4. Historial de un vehiculo\n"
             << "5. Agregar repuesto a una orden\n"
             << "6. Quitar repuesto de una orden\n"
             << "7. Cerrar orden\n"
             << "8. Anular orden\n"
             << "0. Volver\n";
        if (!leerEntero("Seleccione una opcion: ", opcion)) return;

        switch (opcion) {
            case 1: abrirOrdenUI(); break;
            case 2: consultarOrdenPorIdUI(); break;
            case 3: listarOrdenesPorEstadoUI(); break;
            case 4: historialVehiculoUI(); break;
            case 5: agregarRepuestoOrdenUI(); break;
            case 6: quitarRepuestoOrdenUI(); break;
            case 7: cerrarOrdenUI(); break;
            case 8: anularOrdenUI(); break;
            case 0: break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);
}
