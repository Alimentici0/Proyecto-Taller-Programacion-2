#include "Reportes.hpp"
#include "OrdenServicio.hpp"
#include "../persistencia/Constantes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Formatos.hpp"

#include <cstring>

Resultado Reportes::totalFacturadoVehiculo(int idVehiculo, float& total) {
    total = 0.0f;
    return GestorArchivos::recorrer<OrdenServicio>(
        RUTA_ORDENES,
        [&](const OrdenServicio& orden) {
            if (orden.getIdVehiculo() == idVehiculo && orden.estaCerrada()) {
                total += orden.calcularTotal();
            }
            return true;
        }
    );
}

static Resultado unidadesConsumidas(int idRepuesto, int& unidades) {
    unidades = 0;
    return GestorArchivos::recorrer<OrdenServicio>(
        RUTA_ORDENES,
        [&](const OrdenServicio& orden) {
            if (!orden.estaCerrada()) return true;
            for (int i = 0; i < orden.getNumLineas(); i++) {
                const LineaDetalle& l = orden.getLinea(i);
                if (l.getIdRepuesto() == idRepuesto) {
                    unidades += l.getCantidad();
                }
            }
            return true;
        }
    );
}

Resultado Reportes::repuestosMasUsados(FilaRepuestoMasUsado top[], int& cantidad) {
    cantidad = 0;
    return GestorArchivos::recorrer<Repuesto>(
        RUTA_REPUESTOS,
        [&](const Repuesto& rep) {
            int unidades = 0;
            Resultado r = unidadesConsumidas(rep.getId(), unidades);
            if (r != EXITO) return false;
            if (unidades <= 0) return true;

            int pos = 0;
            while (pos < cantidad && top[pos].unidades >= unidades) pos++;
            if (pos >= TOP_REPUESTOS) return true;

            int ultimo = (cantidad < TOP_REPUESTOS) ? cantidad : TOP_REPUESTOS - 1;
            for (int i = ultimo; i > pos; i--) top[i] = top[i - 1];

            top[pos].idRepuesto = rep.getId();
            Formatos::copiarTexto(top[pos].codigo, sizeof(top[pos].codigo), rep.getCodigo());
            Formatos::copiarTexto(top[pos].nombre, sizeof(top[pos].nombre), rep.getNombre());
            top[pos].unidades = unidades;
            if (cantidad < TOP_REPUESTOS) cantidad++;
            return true;
        }
    );
}

Resultado Reportes::facturacionMecanico(int idMecanico, FilaFacturacionMecanico& fila) {
    std::memset(&fila, 0, sizeof(FilaFacturacionMecanico));

    Mecanico mec;
    Resultado r = GestorArchivos::leerPorID<Mecanico>(RUTA_MECANICOS, idMecanico, mec);
    if (r != EXITO) return r;

    fila.idMecanico = idMecanico;
    Formatos::copiarTexto(fila.nombre, sizeof(fila.nombre), mec.getNombre());
    fila.deBaja = mec.estaEliminado();

    return GestorArchivos::recorrer<OrdenServicio>(
        RUTA_ORDENES,
        [&](const OrdenServicio& orden) {
            if (orden.getIdMecanico() == idMecanico && orden.estaCerrada()) {
                fila.ordenesCerradas++;
                fila.totalManoObra += orden.getManoObra();
                fila.totalRepuestos += orden.calcularTotalRepuestos();
            }
            return true;
        }
    );
}
