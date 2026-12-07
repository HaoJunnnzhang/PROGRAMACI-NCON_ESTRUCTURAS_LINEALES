#pragma once
#include "Paquete.h"

class NodoCola
{
private:
    Paquete dato;
    NodoCola* siguente;
    NodoCola* anterior;
public:
    NodoCola(const Paquete& d, NodoCola* sig,NodoCola* ante);
    Paquete getPaquete();
    NodoCola* getSiguiente();
    NodoCola* getAnterior();
    void setAnterior(NodoCola* ante);
    void setSiguiente(NodoCola* sig); 
};
class Cola
{
private:
    NodoCola* centinela_;   
    int tam_;
public:
    Cola();
    ~Cola();
    Cola(const Cola& otra);                
    void encolar(const Paquete& p);
    void desencolar();
    Paquete frente() const;
    bool vacia() const;
    int tam() const;
    Cola& operator=(Cola c);
    void intercambio( Cola&c1);
};