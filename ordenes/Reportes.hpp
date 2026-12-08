#ifndef REPORTES_HPP
#define REPORTES_HPP

#include "../persistencia/Resultado.hpp"

const int TOP_REPUESTOS = 10;

struct FilaRepuestoMasUsado {
    int  idRepuesto;
    char codigo[20];
    char nombre[100];
    int  unidades;
};

struct FilaFacturacionMecanico {
    int   idMecanico;
    char  nombre[100];
    bool  deBaja;
    int   ordenesCerradas;
    float totalManoObra;
    float totalRepuestos;
};

class Reportes {
public:
    Reportes() = delete;

    static Resultado totalFacturadoVehiculo(int idVehiculo, float& total);
    static Resultado repuestosMasUsados(FilaRepuestoMasUsado top[], int& cantidad);
    static Resultado facturacionMecanico(int idMecanico, FilaFacturacionMecanico& fila);
};

#endif
