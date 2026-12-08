//Pablo
#include "Cola.h"
#include <cassert>
#include <iostream>

int main() {
    Cola c;
    assert(c.vacia());
    assert(c.tam() == 0);

    Paquete p1("P1", "Centro", 5);
    Paquete p2("P2", "Norte", 10);
    Paquete p3("P3", "Sur", 3);

    c.encolar(p1);
    assert(!c.vacia());
    assert(c.tam() == 1);
    assert(c.frente().id() == "P1");
    assert(c.frente().parada() == "Centro");
    assert(c.frente().kilos() == 5);

    c.encolar(p2);
    c.encolar(p3);
    assert(c.tam() == 3);
    assert(c.frente().id() == "P1");

    c.desencolar();
    assert(c.tam() == 2);
    assert(c.frente().id() == "P2");

    c.desencolar();
    assert(c.tam() == 1);
    assert(c.frente().id() == "P3");

    c.desencolar();
    assert(c.vacia());
    assert(c.tam() == 0);

    c.encolar(Paquete("P4", "Este", 7));
    c.encolar(Paquete("P5", "Oeste", 2));
    assert(c.tam() == 2);
    assert(c.frente().id() == "P4");

    Cola copia(c);
    assert(copia.tam() == 2);
    assert(copia.frente().id() == "P4");

    copia.desencolar();
    copia.encolar(Paquete("P6", "Norte", 8));
    assert(c.tam() == 2);
    assert(c.frente().id() == "P4");
    assert(copia.frente().id() == "P5");

    Cola asignada;
    asignada.encolar(Paquete("X1", "Antigua", 1));
    asignada = c;
    assert(asignada.tam() == 2);
    assert(asignada.frente().id() == "P4");

    asignada.desencolar();
    assert(c.tam() == 2);
    assert(asignada.frente().id() == "P5");

    Cola vacia;
    Cola copiaVacia(vacia);
    assert(copiaVacia.vacia());
    assert(copiaVacia.tam() == 0);
    asignada = vacia;
    assert(asignada.vacia());

    Cola a, b;
    a.encolar(Paquete("A1", "S1", 2));
    b.encolar(Paquete("B1", "S2", 4));
    b.encolar(Paquete("B2", "S3", 6));
    a.intercambio(b);
    assert(a.tam() == 2 && a.frente().id() == "B1");
    assert(b.tam() == 1 && b.frente().id() == "A1");

    std::cout << "test_cola: OK\n";
    return 0;
}
