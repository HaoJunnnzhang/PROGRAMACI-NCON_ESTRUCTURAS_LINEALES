//Haojunzhang
#include "Pila.h"
#include <cassert>
#include <utility>

// --- NodoPila ---

NodoPila::NodoPila(const Paquete& d, NodoPila* ant, NodoPila* sig) {
    this->dato = d;
    this->anterior = ant;
    this->siguente = sig;
}

Paquete NodoPila::getPaquete() {
    return this->dato;
}

NodoPila* NodoPila::getAnterior() {
    return this->anterior;
}

NodoPila* NodoPila::getSiguente() {
    return this->siguente;
}

void NodoPila::setAnterior(NodoPila* ant) {
    this->anterior = ant;
}

void NodoPila::setSiguente(NodoPila* sig) {
    this->siguente = sig;
}
// --- Pila ---

Pila::Pila() {
    this->centinela_=new NodoPila(Paquete(),nullptr,nullptr);
    this->centinela_->setAnterior(this->centinela_);
    this->centinela_->setSiguente(this->centinela_);
    this->tam_ = 0;
}

Pila::~Pila() {
  NodoPila* acutal=this->centinela_->getSiguente();
  while (acutal!=this->centinela_)
  {
   NodoPila* borrar=acutal;
   acutal=acutal->getSiguente();
   delete borrar;
  }
  delete this->centinela_;
  this->centinela_=nullptr;
  this->tam_=0;
  
}

Pila::Pila(const Pila& original) {
    NodoPila* acutal=original.centinela_->getSiguente();
    this->centinela_=new NodoPila(Paquete(),nullptr,nullptr);
    this->centinela_->setAnterior(this->centinela_);
    this->centinela_->setSiguente(this->centinela_);
    this->tam_=0;
    while (acutal!=original.centinela_)
    {
        NodoPila*nuevo= new NodoPila(acutal->getPaquete(),nullptr,nullptr);
        NodoPila* utimo=this->centinela_->getAnterior();
        utimo->setSiguente(nuevo);
        nuevo->setAnterior(utimo);
        nuevo->setSiguente(this->centinela_);
        this->centinela_->setAnterior(nuevo);
        this->tam_++;
        acutal=acutal->getSiguente();   
    }
    
}

Pila& Pila::operator=(Pila original) {
    this->intercambio(original);
    return *this;
}

void Pila::intercambio(Pila& p) {
    std::swap(this->centinela_,p.centinela_);
    std::swap(this->tam_, p.tam_);
}
//nuevo anadir final
void Pila::apilar(const Paquete& p) {
    NodoPila* nuevo=new NodoPila(p,nullptr,nullptr);
    NodoPila* utimo=this->centinela_->getAnterior();
    utimo->setSiguente(nuevo);
    nuevo->setAnterior(utimo);
    nuevo->setSiguente(this->centinela_);
    this->centinela_->setAnterior(nuevo);
    this->tam_++;
}
//Lifo sacar utimo
void Pila::desapilar() {
    assert(this->vacia() == false && "Pila esta vacia");
    NodoPila* utimo=this->centinela_->getAnterior();
    NodoPila* ante=utimo->getAnterior();
    ante->setSiguente(this->centinela_);
    this->centinela_->setAnterior(ante);
    delete utimo;
    this->tam_--;
}

Paquete Pila::cima() const {
    assert(this->vacia() == false && "Pila esta vacia");
    return this->centinela_->getAnterior()->getPaquete();  
}

bool Pila::vacia() const {
    return tam_ == 0;
}

int Pila::tam() const {
    return tam_;
}