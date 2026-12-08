//Pablo
#include "Centro.h"
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

void probarCentroBase(bool usarEnlazada) {
    std::ostringstream captura;
    std::streambuf* coutOriginal = std::cout.rdbuf(captura.rdbuf());

    Centro c(usarEnlazada);

    c.entregar();
    assert(captura.str().find("RECHAZADO") != std::string::npos);
    captura.str("");

    c.fallo();
    assert(captura.str().find("RECHAZADO") != std::string::npos);
    captura.str("");

    c.estado();
    assert(captura.str().find("Furgoneta: 0 paquetes") != std::string::npos);
    assert(captura.str().find("(sin ruta)") != std::string::npos);
    captura.str("");

    c.cerrarDia();
    assert(captura.str().find("Entregados: 0") != std::string::npos);
    assert(captura.str().find("Fallados (a reentregas): 0") != std::string::npos);
    captura.str("");

    c.nuevoDia();
    assert(captura.str().find("NUEVO DIA iniciado") != std::string::npos);
    captura.str("");

    std::cout.rdbuf(coutOriginal);
}

int main() {
    probarCentroBase(false);
    probarCentroBase(true);
    std::cout << "test_centro: OK\n";
    return 0;
}
