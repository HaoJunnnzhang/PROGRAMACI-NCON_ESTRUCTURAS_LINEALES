
#include "ListaContigua.h"
#include <cassert>
#include <utility>

ListaContigua::ListaContigua(){
    this->cap_=2;
    this->tam_=0;
    this->datos_=new std::string[this->cap_];
}

ListaContigua::~ListaContigua(){
    delete[] this->datos_;
}

ListaContigua::ListaContigua(const ListaContigua&origin){
    this->cap_=origin.cap_;
    this->tam_=origin.tam_;
    this->datos_=new std::string[this->cap_];
    for(int i=0;i<origin.tam_;i++){
        this->datos_[i]=origin.datos_[i];
    }
}

ListaContigua& ListaContigua::operator=(ListaContigua origin){
    intercambio(origin);
    return *this;
}

void ListaContigua::intercambio(ListaContigua&origin){
    std::swap(this->cap_,origin.cap_);
    std::swap(this->datos_,origin.datos_);
    std::swap(this->tam_,origin.tam_);
}
void ListaContigua::crecer(){
    if (this->tam_==this->cap_)
    {
       std::string* antiguo=new std::string[this->cap_*2];
       for(int i=0;i<this->cap_;i++){
            antiguo[i]=this->datos_[i];
    }
       delete [] this->datos_;
     this->datos_=antiguo;
     this->cap_*=2;
    }
}

int ListaContigua::tam() const{
    return this->tam_;
}

bool ListaContigua::vacia() const{
    return this->tam_==0;
}

std::string ListaContigua::at(int pos) const{
    assert(0 <= pos && pos < this->tam_ && "Pos invalido");
   return this->datos_[pos];
}

void ListaContigua::insertar(int pos , const std::string& s){
     assert(0 <= pos && pos <= this->tam_ && "POs invalido"); 
     this->crecer();
     for (int i = this->tam_; i > pos; i = i - 1) {
    this->datos_[i] = this->datos_[i - 1];
    }
     datos_[pos]= s;
     this->tam_++;
}

void ListaContigua::borrar(int pos){
     assert(0 <= pos && pos < this->tam_ && "Pos invalido");
    for (int i = pos; i < this->tam_ - 1; i = i + 1) {
        this->datos_[i] = this->datos_[i + 1];
    }
    this->tam_ = this->tam_ - 1;
}

int ListaContigua::posicion(const std::string& s) const{
    for (int i = 0; i < this->tam_; i = i + 1) {
        if (this->datos_[i] == s) {
            return i;
        }
    }
    return -1;
}