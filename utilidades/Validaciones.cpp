#include "Validaciones.hpp"

#include <cstring>
#include <cctype>

using namespace std;

bool Validaciones::textoVacio(const char* texto) {
    if (!texto) return true;
    for (size_t i = 0; texto[i] != '\0'; i++) {
        if (!isspace(static_cast<unsigned char>(texto[i]))) return false;
    }
    return true;
}

bool Validaciones::fechaValida(const char* fecha) {
    if (!fecha || strlen(fecha) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (fecha[i] != '-') return false;
        } else if (!isdigit(static_cast<unsigned char>(fecha[i]))) {
            return false;
        }
    }
    int anio = (fecha[0] - '0') * 1000 + (fecha[1] - '0') * 100 +
               (fecha[2] - '0') * 10 + (fecha[3] - '0');
    int mes  = (fecha[5] - '0') * 10 + (fecha[6] - '0');
    int dia  = (fecha[8] - '0') * 10 + (fecha[9] - '0');
    if (anio < 1900 || mes < 1 || mes > 12 || dia < 1) return false;

    int diasPorMes[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    bool bisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
    int maximo = diasPorMes[mes - 1] + ((mes == 2 && bisiesto) ? 1 : 0);
    return dia <= maximo;
}

bool Validaciones::enRango(int valor, int minimo, int maximo) {
    return valor >= minimo && valor <= maximo;
}

bool Validaciones::esPositivo(int valor) {
    return valor > 0;
}

bool Validaciones::esNoNegativo(int valor) {
    return valor >= 0;
}

bool Validaciones::esPrecioValido(float precio) {
    return precio > 0.0f;
}

bool Validaciones::esMontoNoNegativo(float monto) {
    return monto >= 0.0f;
}
