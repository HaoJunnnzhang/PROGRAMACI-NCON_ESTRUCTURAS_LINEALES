//Haojunzhang y Pablo
#include "Centro.h"
#include "ListaContigua.h"
#include "ListaEnlazada.h"
#include <iostream>
#include <cassert>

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
void Centro::furgoneta(int){
}

void Centro::recibir(const std::string&, const std::string&, int){
}

void Centro::fijarRuta(const std::string*, int){
}

void Centro::insertar(const std::string&, int){
}

void Centro::anular(const std::string&){
}

void Centro::posicion(const std::string&) const{
}

void Centro::cargar(){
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
