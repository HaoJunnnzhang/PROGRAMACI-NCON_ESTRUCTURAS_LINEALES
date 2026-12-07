//Haojunzhang y Pablo
#pragma once
#include <string>
#include "Ruta.h"

// Un nodo de la ruta: una parada y punteros al anterior y al siguiente.
class NodoRuta
{
private:
    std::string parada;
    NodoRuta* siguiente;
    NodoRuta* anterior;
public:
    NodoRuta(const std::string& p, NodoRuta* sig, NodoRuta* ant);
    std::string getParada();
    NodoRuta* getSiguiente();
    NodoRuta* getAnterior();
    void setSiguiente(NodoRuta* sig);
    void setAnterior(NodoRuta* ant);
};

// Ruta guardada en una lista circular doblemente enlazada con nodo centinela.
// centinela_->getSiguiente() es la parada 0; centinela_->getAnterior() es la última.
// Lista vacía: los dos punteros del centinela apuntan al propio centinela.
class ListaEnlazada : public Ruta
{
private:
    NodoRuta* centinela_;
    int tam_;
public:
    ListaEnlazada();
    ~ListaEnlazada();
    ListaEnlazada(const ListaEnlazada& original);
    ListaEnlazada& operator=(ListaEnlazada original);
    void intercambio(ListaEnlazada& l);

    int tam() const;
    bool vacia() const;
    // Pre: 0 <= i < tam()
    std::string at(int i) const;
    // Pre: 0 <= i <= tam()
    void insertar(int i, const std::string& parada);
    // Pre: 0 <= i < tam()
    void borrar(int i);
    // Devuelve -1 si no está
    int posicion(const std::string& parada) const;
};