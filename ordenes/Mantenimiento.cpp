#include "Mantenimiento.hpp"
#include "OrdenServicio.hpp"
#include "../persistencia/Constantes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../utilidades/Formatos.hpp"

#include <cstdarg>
#include <cstdio>
#include <cstring>

static void registrarProblema(ReporteIntegridad& rep, const char* formato, ...) {
    rep.totalProblemas++;
    if (rep.mensajesGuardados >= MAX_PROBLEMAS_REPORTADOS) return;

    va_list args;
    va_start(args, formato);
    vsnprintf(rep.mensajes[rep.mensajesGuardados], LARGO_MENSAJE_PROBLEMA, formato, args);
    va_end(args);
    rep.mensajesGuardados++;
}

static const char* nombreDeArchivo(const char* ruta) {
    const char* barra = std::strrchr(ruta, '/');
    return barra ? barra + 1 : ruta;
}

template <typename T, typename Verificador>
static void verificarArchivo(ReporteIntegridad& rep, const char* ruta,
                             int& verificados, Verificador verificador) {
    const char* nombre = nombreDeArchivo(ruta);

    ArchivoHeader h;
    if (GestorArchivos::leerHeader(ruta, h) != EXITO) {
        registrarProblema(rep, "ROTO: No se pudo leer el header de %s", nombre);
        return;
    }

    int real = 0;
    long sobrantes = 0;
    if (GestorArchivos::contarRegistrosEnDisco(ruta, T::tamano(), real, &sobrantes) != EXITO) {
        registrarProblema(rep, "ROTO: No se pudo medir el contenido de %s", nombre);
        return;
    }
    verificados = real;

    if (sobrantes != 0) {
        registrarProblema(rep, "ROTO: %s tiene %ld bytes sobrantes que no forman un registro completo",
                          nombre, sobrantes);
    }
    if (h.cantidadRegistros != real) {
        registrarProblema(rep, "ROTO: Header de %s indica %d registros; el archivo contiene %d",
                          nombre, h.cantidadRegistros, real);
    }

    int activosContados = 0;
    for (int i = 0; i < real; i++) {
        T registro;
        if (GestorArchivos::leerRegistroFisico(ruta, T::tamano(), i, &registro) != EXITO) {
            registrarProblema(rep, "ROTO: No se pudo leer el registro fisico %d de %s", i, nombre);
            continue;
        }

        if (registro.getId() != i + 1) {
            registrarProblema(rep, "ROTO: El registro fisico %d de %s tiene ID %d (se esperaba %d)",
                              i, nombre, registro.getId(), i + 1);
        }

        if (!registro.estaEliminado()) activosContados++;
        verificador(rep, registro);
    }

    if (h.registrosActivos != activosContados) {
        registrarProblema(rep, "ROTO: Header de %s indica %d registros activos; el archivo contiene %d",
                          nombre, h.registrosActivos, activosContados);
    }
}

static void verificarOrden(ReporteIntegridad& rep, const OrdenServicio& o) {
    bool abierta = o.estaAbierta();
    if (!abierta && !o.estaCerrada() && !o.estaAnulada()) {
        registrarProblema(rep, "ROTO: Orden #%d tiene un estado desconocido ('%s')",
                          o.getId(), o.getEstado());
    }

    Vehiculo veh;
    Resultado r = GestorArchivos::leerPorID<Vehiculo>(RUTA_VEHICULOS, o.getIdVehiculo(), veh);
    if (r == ERR_NO_EXISTE) {
        registrarProblema(rep, "ROTO: Orden #%d apunta al vehiculo ID %d (no existe en vehiculos.bin)",
                          o.getId(), o.getIdVehiculo());
    } else if (r != EXITO) {
        registrarProblema(rep, "ROTO: No se pudo leer vehiculos.bin al verificar la orden #%d", o.getId());
    } else if (abierta && veh.estaEliminado()) {
        registrarProblema(rep, "ROTO: Orden #%d esta ABIERTA pero su vehiculo ID %d (%s) esta eliminado",
                          o.getId(), o.getIdVehiculo(), veh.getPlaca());
    }

    Mecanico mec;
    r = GestorArchivos::leerPorID<Mecanico>(RUTA_MECANICOS, o.getIdMecanico(), mec);
    if (r == ERR_NO_EXISTE) {
        registrarProblema(rep, "ROTO: Orden #%d apunta al mecanico ID %d (no existe en mecanicos.bin)",
                          o.getId(), o.getIdMecanico());
    } else if (r != EXITO) {
        registrarProblema(rep, "ROTO: No se pudo leer mecanicos.bin al verificar la orden #%d", o.getId());
    } else if (abierta && mec.estaEliminado()) {
        registrarProblema(rep, "ROTO: Orden #%d esta ABIERTA pero su mecanico ID %d (%s) esta dado de baja",
                          o.getId(), o.getIdMecanico(), mec.getNombre());
    }

    if (o.getNumLineas() < 0 || o.getNumLineas() > MAX_LINEAS_ORDEN) {
        registrarProblema(rep, "ROTO: Orden #%d indica %d lineas de detalle (el maximo es %d)",
                          o.getId(), o.getNumLineas(), MAX_LINEAS_ORDEN);
        return;
    }

    for (int i = 0; i < o.getNumLineas(); i++) {
        Repuesto repuesto;
        int idRep = o.getLinea(i).getIdRepuesto();
        r = GestorArchivos::leerPorID<Repuesto>(RUTA_REPUESTOS, idRep, repuesto);
        if (r == ERR_NO_EXISTE) {
            registrarProblema(rep, "ROTO: Orden #%d, linea %d: el repuesto ID %d no existe en repuestos.bin",
                              o.getId(), i + 1, idRep);
        } else if (r != EXITO) {
            registrarProblema(rep, "ROTO: No se pudo leer repuestos.bin al verificar la orden #%d", o.getId());
        }
    }
}

Resultado Mantenimiento::verificarIntegridad(ReporteIntegridad& reporte) {
    std::memset(&reporte, 0, sizeof(ReporteIntegridad));

    verificarArchivo<Vehiculo>(reporte, RUTA_VEHICULOS, reporte.vehiculosVerificados,
                               [](ReporteIntegridad&, const Vehiculo&) {});
    verificarArchivo<Mecanico>(reporte, RUTA_MECANICOS, reporte.mecanicosVerificados,
                               [](ReporteIntegridad&, const Mecanico&) {});
    verificarArchivo<Repuesto>(reporte, RUTA_REPUESTOS, reporte.repuestosVerificados,
                               [](ReporteIntegridad& rep, const Repuesto& r) {
                                   if (r.getStock() < 0) {
                                       registrarProblema(rep, "ROTO: Repuesto ID %d (%s) tiene stock negativo (%d)",
                                                         r.getId(), r.getCodigo(), r.getStock());
                                   }
                               });
    verificarArchivo<OrdenServicio>(reporte, RUTA_ORDENES, reporte.ordenesVerificadas, verificarOrden);
    return EXITO;
}

Resultado Mantenimiento::crearBackup(char* rutaBackup, size_t capacidad) {
    char marca[32];
    Formatos::obtenerMarcaTiempoBackup(marca, sizeof(marca));
    std::snprintf(rutaBackup, capacidad, "backup_%s", marca);

    if (GestorArchivos::crearDirectorio(rutaBackup) != EXITO) return ERR_ARCHIVO;

    for (int i = 0; i < CANTIDAD_ARCHIVOS_BIN; i++) {
        char destino[300];
        std::snprintf(destino, sizeof(destino), "%s/%s", rutaBackup, nombreDeArchivo(ARCHIVOS_BIN[i]));
        if (GestorArchivos::copiarArchivoBinario(ARCHIVOS_BIN[i], destino) != EXITO) return ERR_ARCHIVO;
    }
    return EXITO;
}
