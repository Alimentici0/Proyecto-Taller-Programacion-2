#include "reportes.h"

Resultado totalFacturadoVehiculo(int idVehiculo, float& total) {
    return Reportes::totalFacturadoVehiculo(idVehiculo, total);
}

Resultado reporteRepuestosMasUsados(FilaRepuestoMasUsado top[], int& cantidad) {
    return Reportes::repuestosMasUsados(top, cantidad);
}

Resultado reporteFacturacionMecanico(int idMecanico, FilaFacturacionMecanico& fila) {
    return Reportes::facturacionMecanico(idMecanico, fila);
}
