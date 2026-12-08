#ifndef MANTENIMIENTO_H
#define MANTENIMIENTO_H

#include "../ordenes/Mantenimiento.hpp"

Resultado verificarIntegridad(ReporteIntegridad& reporte);
Resultado crearBackup(char* rutaBackup, size_t capacidad);

#endif
