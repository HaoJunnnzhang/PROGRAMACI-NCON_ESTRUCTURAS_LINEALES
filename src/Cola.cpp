#include "Cola.h"
#include<assert.h>


NodoCola::NodoCola(const Paquete&d, NodoCola* sig,NodoCola* ante){
    this->dato=d;
    this->siguente=sig;
    this->anterior=ante;
}
Paquete NodoCola::getPaquete(){
    return this->dato;
}
NodoCola* NodoCola::getSiguiente(){
    return this->siguente;
}
NodoCola* NodoCola::getAnterior(){
    return this->anterior;
}
void NodoCola::setAnterior(NodoCola* ante){
    this->anterior=ante;
}
void NodoCola::setSiguiente(NodoCola*sigu){
    this->siguente=sigu;
}


Cola::Cola(){
    centinela_=new NodoCola(Paquete(),nullptr,nullptr);
    this->centinela_->setSiguiente(this->centinela_);
    this->centinela_->setAnterior(this->centinela_);
    this->tam_=0;
}
Cola::Cola(const Cola& original){
    this->centinela_ = new NodoCola(Paquete(), nullptr, nullptr);
    this->centinela_->setSiguiente(this->centinela_);
    this->centinela_->setAnterior(this->centinela_);
    this->tam_ = 0;
   NodoCola* aux=original.centinela_->getSiguiente();
   while (aux!=original.centinela_)
   {
    NodoCola* nuevo=new NodoCola(aux->getPaquete(),nullptr,nullptr);
    NodoCola* ante=this->centinela_->getAnterior();
    ante->setSiguiente(nuevo);
    nuevo->setAnterior(ante);
    nuevo->setSiguiente(this->centinela_);
    this->centinela_->setAnterior(nuevo);
    this->tam_++;
    aux = aux->getSiguiente();
   }
}
void Cola::encolar(const Paquete& p){
    NodoCola* nuevo= new NodoCola(p,nullptr,nullptr);
    NodoCola* ante=this->centinela_->getAnterior();
    ante->setSiguiente(nuevo);
    nuevo->setSiguiente(this->centinela_);
    nuevo->setAnterior(ante);
    this->centinela_->setAnterior(nuevo);
    this->tam_++;
}
void Cola::desencolar(){
    assert(this->tam_!=0&&"Cola esta Vacia");
    NodoCola* actual=this->centinela_->getSiguiente();
    NodoCola* sig= actual->getSiguiente();
    this->centinela_->setSiguiente(sig);
    sig->setAnterior(this->centinela_);
    delete actual;
    this->tam_--;
}
Cola::~Cola(){
    NodoCola* actual=this->centinela_->getSiguiente();
    while (actual!=this->centinela_)
    {
       NodoCola*borrar= actual;
       actual=actual->getSiguiente();
       delete borrar;
    }
    delete this->centinela_;
    this->centinela_=nullptr;
    this->tam_=0;
}
void Cola::intercambio(Cola &c){
    std::swap(this->centinela_,c.centinela_);
    std::swap(this->tam_, c.tam_);
}
Cola& Cola::operator=(Cola originl){
    this->intercambio(originl);
    return *this;
}
Paquete Cola::frente() const{
    assert(this->tam_ != 0 && "Cola esta vacia");
    return this->centinela_->getSiguiente()->getPaquete();
}
bool Cola::vacia() const {
    return tam_ == 0;
}

int Cola::tam() const {
    return tam_;
}