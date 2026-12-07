//Haojunzhang y Pablo
#include "ListaEnlazada.h"
#include <cassert>
#include <utility>

// --- NodoRuta ---

NodoRuta::NodoRuta(const std::string& p, NodoRuta* sig, NodoRuta* ant){
    this->parada = p;
    this->siguiente = sig;
    this->anterior = ant;
}

std::string NodoRuta::getParada(){
    return this->parada;
}

NodoRuta* NodoRuta::getSiguiente(){
    return this->siguiente;
}

NodoRuta* NodoRuta::getAnterior(){
    return this->anterior;
}

void NodoRuta::setSiguiente(NodoRuta* sig){
    this->siguiente = sig;
}

void NodoRuta::setAnterior(NodoRuta* ant){
    this->anterior = ant;
}

// --- ListaEnlazada ---

ListaEnlazada::ListaEnlazada(){
    this->centinela_ = new NodoRuta("", nullptr, nullptr);
    this->centinela_->setSiguiente(this->centinela_);
    this->centinela_->setAnterior(this->centinela_);
    this->tam_ = 0;
}

ListaEnlazada::~ListaEnlazada(){
    NodoRuta* actual = this->centinela_->getSiguiente();
    while (actual != this->centinela_){
        NodoRuta* borrar = actual;
        actual = actual->getSiguiente();
        delete borrar;
    }
    delete this->centinela_;
}

ListaEnlazada::ListaEnlazada(const ListaEnlazada& original){
    this->centinela_ = new NodoRuta("", nullptr, nullptr);
    this->centinela_->setSiguiente(this->centinela_);
    this->centinela_->setAnterior(this->centinela_);
    this->tam_ = 0;
    NodoRuta* actual = original.centinela_->getSiguiente();
    while (actual != original.centinela_){
        NodoRuta* ultimo = this->centinela_->getAnterior();
        NodoRuta* nuevo = new NodoRuta(actual->getParada(), nullptr, nullptr);
        ultimo->setSiguiente(nuevo);
        nuevo->setAnterior(ultimo);
        nuevo->setSiguiente(this->centinela_);
        this->centinela_->setAnterior(nuevo);
        this->tam_ = this->tam_ + 1;
        actual = actual->getSiguiente();
    }
}

ListaEnlazada& ListaEnlazada::operator=(ListaEnlazada original){
    this->intercambio(original);
    return *this;
}

void ListaEnlazada::intercambio(ListaEnlazada& l){
    std::swap(this->centinela_, l.centinela_);
    std::swap(this->tam_, l.tam_);
}

int ListaEnlazada::tam() const{
    return this->tam_;
}

bool ListaEnlazada::vacia() const{
    return this->tam_ == 0;
}

std::string ListaEnlazada::at(int i) const{
    assert(0 <= i && i < this->tam_ && "Pos invalido");
    NodoRuta* actual = this->centinela_->getSiguiente();
    for (int k = 0; k < i; k = k + 1){
        actual = actual->getSiguiente();
    }
    return actual->getParada();
}

void ListaEnlazada::insertar(int i, const std::string& parada){
    assert(0 <= i && i <= this->tam_ && "Pos invalido");
    // ante: el nodo que quedará justo antes del nuevo (el centinela si i == 0)
    NodoRuta* ante = this->centinela_;
    for (int k = 0; k < i; k = k + 1){
        ante = ante->getSiguiente();
    }
    NodoRuta* sig = ante->getSiguiente();
    NodoRuta* nuevo = new NodoRuta(parada, nullptr, nullptr);
    ante->setSiguiente(nuevo);
    nuevo->setAnterior(ante);
    nuevo->setSiguiente(sig);
    sig->setAnterior(nuevo);
    this->tam_ = this->tam_ + 1;
}

void ListaEnlazada::borrar(int i){
    assert(0 <= i && i < this->tam_ && "Pos invalido");
    NodoRuta* actual = this->centinela_->getSiguiente();
    for (int k = 0; k < i; k = k + 1){
        actual = actual->getSiguiente();
    }
    NodoRuta* ante = actual->getAnterior();
    NodoRuta* sig = actual->getSiguiente();
    ante->setSiguiente(sig);
    sig->setAnterior(ante);
    delete actual;
    this->tam_ = this->tam_ - 1;
}

int ListaEnlazada::posicion(const std::string& parada) const{
    NodoRuta* actual = this->centinela_->getSiguiente();
    int pos = 0;
    while (actual != this->centinela_){
        if (actual->getParada() == parada){
            return pos;
        }
        actual = actual->getSiguiente();
        pos = pos + 1;
    }
    return -1;
}