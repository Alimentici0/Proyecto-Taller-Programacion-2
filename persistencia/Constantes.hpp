#ifndef CONSTANTES_HPP
#define CONSTANTES_HPP

const int MAX_LINEAS_ORDEN = 20;
const int MAX_RESULTADOS_BUSQUEDA = 20;
const int MAX_ORDENES_ABIERTAS_MECANICO = 3;
const int ANIO_MINIMO = 1950;
const int ANIO_MAXIMO = 2027;

const char* const ESTADO_ABIERTA = "ABIERTA";
const char* const ESTADO_CERRADA = "CERRADA";
const char* const ESTADO_ANULADA = "ANULADA";

const char* const CARPETA_DATOS  = "datos";
const char* const RUTA_TALLER    = "datos/taller.bin";
const char* const RUTA_VEHICULOS = "datos/vehiculos.bin";
const char* const RUTA_MECANICOS = "datos/mecanicos.bin";
const char* const RUTA_REPUESTOS = "datos/repuestos.bin";
const char* const RUTA_ORDENES   = "datos/ordenes.bin";

const int CANTIDAD_ARCHIVOS_BIN = 5;
const char* const ARCHIVOS_BIN[CANTIDAD_ARCHIVOS_BIN] = {
    RUTA_TALLER, RUTA_VEHICULOS, RUTA_MECANICOS, RUTA_REPUESTOS, RUTA_ORDENES
};

#endif
