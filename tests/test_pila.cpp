//Pablo
#include "Pila.h"
#include <cassert>
#include <iostream>

int main() {
    Pila p;
    assert(p.vacia());
    assert(p.tam() == 0);

    Paquete p1("P1", "Centro", 5);
    Paquete p2("P2", "Norte", 10);
    Paquete p3("P3", "Sur", 3);

    p.apilar(p1);
    assert(!p.vacia());
    assert(p.tam() == 1);
    assert(p.cima().id() == "P1");
    assert(p.cima().parada() == "Centro");
    assert(p.cima().kilos() == 5);

    p.apilar(p2);
    assert(p.tam() == 2);
    assert(p.cima().id() == "P2");

    p.apilar(p3);
    assert(p.tam() == 3);
    assert(p.cima().id() == "P3");

    p.desapilar();
    assert(p.tam() == 2);
    assert(p.cima().id() == "P2");

    p.desapilar();
    assert(p.tam() == 1);
    assert(p.cima().id() == "P1");

    p.desapilar();
    assert(p.vacia());
    assert(p.tam() == 0);

    p.apilar(Paquete("P4", "Este", 7));
    p.apilar(Paquete("P5", "Oeste", 2));
    assert(p.tam() == 2);
    assert(p.cima().id() == "P5");

    Pila copia(p);
    assert(copia.tam() == 2);
    assert(copia.cima().id() == "P5");

    copia.desapilar();
    assert(copia.cima().id() == "P4");
    assert(p.tam() == 2);
    assert(p.cima().id() == "P5");

    Pila asignada;
    asignada.apilar(Paquete("X1", "Antigua", 1));
    asignada = p;
    assert(asignada.tam() == 2);
    assert(asignada.cima().id() == "P5");

    asignada.desapilar();
    assert(p.tam() == 2);
    assert(asignada.cima().id() == "P4");

    Pila vacia;
    Pila copiaVacia(vacia);
    assert(copiaVacia.vacia());
    asignada = vacia;
    assert(asignada.vacia());

    Pila a, b;
    a.apilar(Paquete("A1", "S1", 2));
    b.apilar(Paquete("B1", "S2", 4));
    b.apilar(Paquete("B2", "S3", 6));
    a.intercambio(b);
    assert(a.tam() == 2 && a.cima().id() == "B2");
    assert(b.tam() == 1 && b.cima().id() == "A1");

    std::cout << "test_pila: OK\n";
    return 0;
}
