#include "mantenimiento.h"

Resultado verificarIntegridad(ReporteIntegridad& reporte) {
    return Mantenimiento::verificarIntegridad(reporte);
}

Resultado crearBackup(char* rutaBackup, size_t capacidad) {
    return Mantenimiento::crearBackup(rutaBackup, capacidad);
}
