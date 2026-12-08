//Pablo
#include "ListaEnlazada.h"
#include "Ruta.h"
#include <cassert>
#include <iostream>
#include <string>

int main() {
    ListaEnlazada l;
    assert(l.vacia());
    assert(l.tam() == 0);
    assert(l.posicion("Centro") == -1);

    l.insertar(0, "B");
    assert(!l.vacia());
    assert(l.tam() == 1);
    assert(l.at(0) == "B");

    l.insertar(1, "D");
    l.insertar(0, "A");
    l.insertar(2, "C");
    l.insertar(4, "E");

    assert(l.tam() == 5);
    assert(l.at(0) == "A");
    assert(l.at(1) == "B");
    assert(l.at(2) == "C");
    assert(l.at(3) == "D");
    assert(l.at(4) == "E");

    assert(l.posicion("A") == 0);
    assert(l.posicion("C") == 2);
    assert(l.posicion("E") == 4);
    assert(l.posicion("NoExiste") == -1);

    l.borrar(2);
    assert(l.tam() == 4);
    assert(l.at(2) == "D");
    assert(l.posicion("C") == -1);

    l.borrar(0);
    assert(l.tam() == 3);
    assert(l.at(0) == "B");

    l.borrar(2);
    assert(l.tam() == 2);
    assert(l.at(1) == "D");

    l.borrar(0);
    l.borrar(0);
    assert(l.vacia());
    assert(l.tam() == 0);

    l.insertar(0, "B");
    l.insertar(1, "D");

    ListaEnlazada copia(l);
    assert(copia.tam() == 2);
    assert(copia.at(0) == "B" && copia.at(1) == "D");

    copia.insertar(1, "X");
    assert(l.tam() == 2);
    assert(l.at(1) == "D");
    assert(copia.tam() == 3 && copia.at(1) == "X");

    ListaEnlazada asignada;
    asignada.insertar(0, "Z");
    asignada = l;
    assert(asignada.tam() == 2);
    assert(asignada.at(0) == "B" && asignada.at(1) == "D");

    asignada.borrar(0);
    assert(l.tam() == 2 && l.at(0) == "B");

    l.intercambio(copia);
    assert(l.tam() == 3 && l.at(1) == "X");
    assert(copia.tam() == 2 && copia.at(1) == "D");

    Ruta* rutaPolimorfica = new ListaEnlazada();
    rutaPolimorfica->insertar(0, "Parada1");
    rutaPolimorfica->insertar(1, "Parada2");
    assert(rutaPolimorfica->tam() == 2);
    assert(rutaPolimorfica->posicion("Parada2") == 1);
    rutaPolimorfica->borrar(0);
    assert(rutaPolimorfica->at(0) == "Parada2");
    delete rutaPolimorfica;

    std::cout << "test_listaenlazada: OK\n";
    return 0;
}
