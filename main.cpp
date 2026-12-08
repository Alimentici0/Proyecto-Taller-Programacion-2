#include <cstring>
#include <iostream>

#include "interfaz/Interfaz.hpp"
#include "persistencia/Constantes.hpp"
#include "persistencia/GestorArchivos.hpp"
#include "taller/OperacionesTaller.hpp"
#include "taller/Taller.hpp"

int main(int argc, char* argv[]) {
    bool eco = false;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--eco") == 0) eco = true;
    }

    const char* rutaConProblema = nullptr;
    if (GestorArchivos::inicializarTodosLosArchivos(rutaConProblema) != EXITO) {
        std::cout << "ERROR: no se pudo preparar el archivo '" << rutaConProblema
                  << "'. El programa no puede continuar.\n";
        return 1;
    }

    Interfaz ui(eco);

    if (!OperacionesTaller::estaRegistrado()) {
        if (!ui.pedirYRegistrarTaller()) {
            std::cout << "No se registro el taller. Saliendo.\n";
            return 1;
        }
    }

    Taller taller;
    if (OperacionesTaller::cargar(taller) != EXITO) {
        std::cout << "ERROR: no se pudo leer '" << RUTA_TALLER << "'.\n";
        return 1;
    }

    ui.ejecutar(taller.getNombre());
    return 0;
}
