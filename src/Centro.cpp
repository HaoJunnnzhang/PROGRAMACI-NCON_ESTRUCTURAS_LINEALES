//Haojunzhang y Pablo
#include "Centro.h"
#include "ListaContigua.h"
#include "ListaEnlazada.h"
#include <iostream>
#include <cassert>
#include<print>

Centro::Centro(bool enlazada){
    if(enlazada){
        this->ruta_ = new ListaEnlazada();
    }else{
        this->ruta_ = new ListaContigua();
    }
    this->capacidad_ = 0;
    this->kilos_cargados_ = 0;
    this->entregados_ = 0;
    this->fallados_ = 0;
}

Centro::~Centro(){
    delete this->ruta_;
}

// --- Parte de Hao Jun ---
void Centro::SetfurgonetaCapacidad(int kilos){
   if (kilos <= 0) {
        std::cout << "RECHAZADO: la capacidad tiene que ser mayor que 0"<<std::endl;
        return;
    }
    if (kilos < this->kilos_cargados_) {
        std::cout << "RECHAZADO: ya hay " << this->kilos_cargados_
                  << " kg cargados, no se puede bajar la capacidad a " << kilos <<std::endl;
        return;
    }
    this->capacidad_ = kilos;
    std::cout << "FURGONETA: capacidad " << this->capacidad_ << " kg"<<std::endl;
}

void Centro::recibir(const std::string&id, const std::string&parada, int kilos){
         if (id == "" || parada == "" || kilos <= 0) {
        std::cout<<"RECHAZADO: paquete con datos invalidos"<<std::endl;
        return;
    }
    Paquete nuevo(id,parada,kilos);
    this->cinta_.encolar(nuevo);
    std::cout<<"RECIBIDO: paquete "<<id<<" para "<<parada
     <<" ("<<kilos<<" kg). En cinta: "<<this->cinta_.tam()<<std::endl;
}

void Centro::fijarRuta(const std::string*parada, int n){
   while (!this->ruta_->vacia()) {
        this->ruta_->borrar(0);
    }
    for(int i=0;i<n;i++){
        if(this->ruta_->posicion(parada[i])==-1){
            this->ruta_->insertar(this->ruta_->tam(),parada[i]);
        }else{
            std::cout << "RECHAZADO: parada repetida " << parada[i] << ", se ignora" << std::endl;
        }
    }
    std::cout << "RUTA fijada:";
    for (int i = 0; i < this->ruta_->tam(); i++) {
        std::cout << " " << this->ruta_->at(i);
    }
    std::cout << std::endl;
}

void Centro::insertar(const std::string&parada, int i){
    if (i < 0 || i > this->ruta_->tam()) {
        std::cout << "RECHAZADO: no se puede insertar " << parada << " en la posicion " << i
                  << " (la ruta tiene " << this->ruta_->tam() << " paradas)" << std::endl;
        return;
    }
    if (this->ruta_->posicion(parada) != -1) {
        std::cout << "RECHAZADO: la parada " << parada << " ya esta en la ruta" << std::endl;
        return;
    }

    this->ruta_->insertar(i,parada);
    std::cout << "INSERTADA: " << parada << " en la posicion " << i << std::endl;
    if (!this->furgoneta_.vacia()) {
        std::cout << "AVISO: la furgoneta ya esta cargada; los paquetes de " << parada
                  << " se quedan en el almacen hasta la siguiente carga" << std::endl;
    }
}

void Centro::anular(const std::string& parada){
    int pos = this->ruta_->posicion(parada);
    if(pos==-1){
        std::cout<<"RECHAZADO: la parada "<<parada<<" no esta en la ruta"<<std::endl;
        return;
    }
    this->ruta_->borrar(pos);
    std::cout<<"ANULADA: "<<parada<<" (estaba en la posicion "<<pos<<")"<<std::endl;

}

void Centro::posicion(const std::string&parada) const{
    int pos=this->ruta_->posicion(parada);
    if(pos==-1){
         std::cout<<"RECHAZADO: la parada "<<parada<<" no esta en la ruta"<<std::endl;
        return;
    }
    std::cout<<"POSICION: "<<parada<<" esta en la posicion "<<pos
             <<" de "<<this->ruta_->tam()<<std::endl;

}

void Centro::cargar(){
    if (this->capacidad_ == 0) {
        std::cout << "RECHAZADO: no hay furgoneta (falta FURGONETA)" << std::endl;
        return;
    }
    if (this->ruta_->vacia()) {
        std::cout << "RECHAZADO: no hay ruta (falta RUTA)" << std::endl;
        return;
    }
     if (!this->furgoneta_.vacia()) {
        std::cout << "RECHAZADO: la furgoneta ya esta cargada" << std::endl;
        return;
     }
     // Paso 1: elegir que paquetes suben (primero reentregas, luego cinta)
    Cola elegidos;
    int kilos = 0;
    Cola quedanReentregas;
    while (!this->reentregas_.vacia()) {
        Paquete p = this->reentregas_.frente();
        this->reentregas_.desencolar();
        if (this->ruta_->posicion(p.parada()) != -1 && kilos + p.kilos() <= this->capacidad_) {
            elegidos.encolar(p);
            kilos = kilos + p.kilos();
        } else {
            quedanReentregas.encolar(p);
        }
    }
    Cola quedanCinta;
    while (!this->cinta_.vacia()) {
        Paquete p = this->cinta_.frente();
        this->cinta_.desencolar();
        if (this->ruta_->posicion(p.parada()) != -1 && kilos + p.kilos() <= this->capacidad_) {
            elegidos.encolar(p);
            kilos = kilos + p.kilos();
        } else {
            quedanCinta.encolar(p);
        }
    }
    this->reentregas_.intercambio(quedanReentregas);
    this->cinta_.intercambio(quedanCinta);
    for (int pos = this->ruta_->tam() - 1; pos >= 0; pos = pos - 1) {   
    std::string parada = this->ruta_->at(pos);                    
    int n = elegidos.tam();
    for (int k = 0; k < n; k = k + 1) {                             
        Paquete p = elegidos.frente();
        elegidos.desencolar();                                     
        if (p.parada() == parada) {
            this->furgoneta_.apilar(p);                             
            std::cout << "CARGADO: " << p.id() << " -> " << parada << std::endl;
        } else {
            elegidos.encolar(p);                                   
        }
    }
}
 this->kilos_cargados_ = kilos;
    std::cout << "CARGA terminada: " << this->furgoneta_.tam() << " paquetes, "
              << this->kilos_cargados_ << "/" << this->capacidad_ << " kg. Quedan en almacen: "
              << this->cinta_.tam() + this->reentregas_.tam() << std::endl;


}

// --- Parte de Pablo (entrega, fallos, estado y cierre de dia) ---

void Centro::entregar(){
    if (this->furgoneta_.vacia()) {
        std::cout << "RECHAZADO: no se puede entregar, la furgoneta esta vacia\n";
        return;
    }
    Paquete p = this->furgoneta_.cima();
    this->furgoneta_.desapilar();
    this->kilos_cargados_ = this->kilos_cargados_ - p.kilos();
    this->entregados_ = this->entregados_ + 1;
    std::cout << "ENTREGADO: paquete " << p.id()
              << " en parada " << p.parada()
              << " (" << p.kilos() << " kg)\n";
}

void Centro::fallo(){
    if (this->furgoneta_.vacia()) {
        std::cout << "RECHAZADO: no se puede registrar fallo, la furgoneta esta vacia\n";
        return;
    }
    Paquete p = this->furgoneta_.cima();
    this->furgoneta_.desapilar();
    this->kilos_cargados_ = this->kilos_cargados_ - p.kilos();
    this->fallados_ = this->fallados_ + 1;
    this->reentregas_.encolar(p);
    std::cout << "FALLO: paquete " << p.id()
              << " en parada " << p.parada()
              << " apartado a reentregas\n";
}

void Centro::estado() const{
    std::cout << "=== ESTADO DEL CENTRO ===\n";
    std::cout << "Furgoneta: " << this->furgoneta_.tam() << " paquetes ("
              << this->kilos_cargados_ << "/" << this->capacidad_ << " kg)";
    if (!this->furgoneta_.vacia()) {
        std::cout << " | Siguiente en salir (cima): " << this->furgoneta_.cima().id()
                  << " -> " << this->furgoneta_.cima().parada();
    }
    std::cout << "\n";

    std::cout << "Cinta pendientes: " << this->cinta_.tam() << " paquetes";
    if (!this->cinta_.vacia()) {
        std::cout << " | Primero: " << this->cinta_.frente().id();
    }
    std::cout << "\n";

    std::cout << "Reentregas pendientes: " << this->reentregas_.tam() << " paquetes";
    if (!this->reentregas_.vacia()) {
        std::cout << " | Primero: " << this->reentregas_.frente().id();
    }
    std::cout << "\n";

    std::cout << "Ruta (" << this->ruta_->tam() << " paradas): ";
    if (this->ruta_->vacia()) {
        std::cout << "(sin ruta)";
    } else {
        for (int i = 0; i < this->ruta_->tam(); i = i + 1) {
            std::cout << this->ruta_->at(i);
            if (i + 1 < this->ruta_->tam()) {
                std::cout << " -> ";
            }
        }
    }
    std::cout << "\n";
}

void Centro::cerrarDia(){
    int sinRepartirEnFurgoneta = 0;
    while (!this->furgoneta_.vacia()) {
        Paquete p = this->furgoneta_.cima();
        this->furgoneta_.desapilar();
        this->kilos_cargados_ = this->kilos_cargados_ - p.kilos();
        this->reentregas_.encolar(p);
        this->fallados_ = this->fallados_ + 1;
        sinRepartirEnFurgoneta = sinRepartirEnFurgoneta + 1;
    }
    int sinCargar = this->cinta_.tam() + this->reentregas_.tam() - sinRepartirEnFurgoneta;
    std::cout << "=== CIERRE DE DIA ===\n"
              << "Entregados: " << this->entregados_ << "\n"
              << "Fallados (a reentregas): " << this->fallados_ << "\n"
              << "Sin cargar en almacen: " << sinCargar << "\n";
}

void Centro::nuevoDia(){
    this->entregados_ = 0;
    this->fallados_ = 0;
    this->kilos_cargados_ = 0;
    std::cout << "NUEVO DIA iniciado. Reentregas pendientes: "
              << this->reentregas_.tam()
              << " | Cinta nueva: " << this->cinta_.tam() << "\n";
}
