//Haojunzhang
#pragma once
#include "Paquete.h"

// Un nodo de la pila: un paquete y punteros al anterior y al siguiente.
class NodoPila
{
private:
    Paquete dato;
    NodoPila* anterior;
    NodoPila* siguente;
public:
    NodoPila(const Paquete& d, NodoPila* ant,NodoPila* sig);
    Paquete getPaquete();
    NodoPila* getAnterior();
    void setSiguente(NodoPila* sig);
    NodoPila* getSiguente();
    void setAnterior(NodoPila* ant);
};

// Pila de paquetes: el último que entra es el primero que sale (LIFO).
// Es la furgoneta: se carga y se descarga por la puerta de atrás.
class Pila
{
private:
    NodoPila* centinela_;   
    int tam_;
public:
    Pila();
    ~Pila();
    Pila(const Pila& original);
    Pila& operator=(Pila original);
    void intercambio(Pila& p);
    void apilar(const Paquete& p);
    void desapilar();
    Paquete cima() const;
    bool vacia() const;
    int tam() const;
};