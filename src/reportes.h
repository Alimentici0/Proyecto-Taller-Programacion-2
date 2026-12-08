#ifndef REPORTES_H
#define REPORTES_H

#include "../ordenes/Reportes.hpp"

Resultado totalFacturadoVehiculo(int idVehiculo, float& total);
Resultado reporteRepuestosMasUsados(FilaRepuestoMasUsado top[], int& cantidad);
Resultado reporteFacturacionMecanico(int idMecanico, FilaFacturacionMecanico& fila);

#endif
