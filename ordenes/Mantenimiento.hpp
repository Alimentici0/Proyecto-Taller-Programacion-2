#ifndef MANTENIMIENTO_HPP
#define MANTENIMIENTO_HPP

#include <cstddef>
#include "../persistencia/Resultado.hpp"

const int MAX_PROBLEMAS_REPORTADOS = 100;
const int LARGO_MENSAJE_PROBLEMA = 160;

struct ReporteIntegridad {
    int vehiculosVerificados;
    int mecanicosVerificados;
    int repuestosVerificados;
    int ordenesVerificadas;

    int  totalProblemas;
    int  mensajesGuardados;
    char mensajes[MAX_PROBLEMAS_REPORTADOS][LARGO_MENSAJE_PROBLEMA];
};

class Mantenimiento {
public:
    Mantenimiento() = delete;

    static Resultado verificarIntegridad(ReporteIntegridad& reporte);
    static Resultado crearBackup(char* rutaBackup, size_t capacidad);
};

#endif
