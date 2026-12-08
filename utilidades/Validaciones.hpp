#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

class Validaciones {
public:
    Validaciones() = delete;

    static bool textoVacio(const char* texto);
    static bool fechaValida(const char* fecha);
    static bool enRango(int valor, int minimo, int maximo);
    static bool esPositivo(int valor);
    static bool esNoNegativo(int valor);
    static bool esPrecioValido(float precio);
    static bool esMontoNoNegativo(float monto);
};

#endif
