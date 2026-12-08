// Hao Jun Zhang
// Lee las órdenes de la entrada estándar, una por línea, y se las pasa al Centro.
// Uso: ./reparto [contigua|enlazada]   (por defecto, contigua)
#include "Centro.h"
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char* argv[]) {
    bool enlazada = false;
    if (argc > 1) {
        std::string opcion = argv[1];
        if (opcion == "enlazada") {
            enlazada = true;
        }
    }
    if (enlazada) {
        std::cout << "Ruta implementada con ListaEnlazada" << std::endl;
    } else {
        std::cout << "Ruta implementada con ListaContigua" << std::endl;
    }
    Centro centro(enlazada);

    std::string linea;
    while (std::getline(std::cin, linea)) {
        std::istringstream entrada(linea);
        std::string orden;
        entrada >> orden;
        if (orden == "") {
            continue;
        }
        std::cout << "> " << linea << std::endl;

        if (orden == "FIN") {
            break;
        } else if (orden == "FURGONETA") {
            int kilos = 0;
            entrada >> kilos;
            if (entrada.fail()) {
                std::cout << "RECHAZADO: uso FURGONETA <kilos>" << std::endl;
            } else {
                centro.SetfurgonetaCapacidad(kilos);
            }
        } else if (orden == "RECIBIR") {
            std::string id;
            std::string parada;
            int kilos = 0;
            entrada >> id;
            entrada >> parada;
            entrada >> kilos;
            if (entrada.fail()) {
                std::cout << "RECHAZADO: uso RECIBIR <id> <parada> <kilos>" << std::endl;
            } else {
                centro.recibir(id, parada, kilos);
            }
        } else if (orden == "RUTA") {
            std::istringstream contar(linea);
            std::string palabra;
            contar >> palabra;
            int n = 0;
            while (contar >> palabra) {
                n = n + 1;
            }
            std::string* paradas = new std::string[n];
            for (int i = 0; i < n; i = i + 1) {
                entrada >> paradas[i];
            }
            centro.fijarRuta(paradas, n);
            delete[] paradas;
        } else if (orden == "INSERTAR") {
            std::string parada;
            int posicion = 0;
            entrada >> parada;
            entrada >> posicion;
            if (entrada.fail()) {
                std::cout << "RECHAZADO: uso INSERTAR <parada> <posicion>" << std::endl;
            } else {
                centro.insertar(parada, posicion);
            }
        } else if (orden == "ANULAR") {
            std::string parada;
            entrada >> parada;
            if (entrada.fail()) {
                std::cout << "RECHAZADO: uso ANULAR <parada>" << std::endl;
            } else {
                centro.anular(parada);
            }
        } else if (orden == "POSICION") {
            std::string parada;
            entrada >> parada;
            if (entrada.fail()) {
                std::cout << "RECHAZADO: uso POSICION <parada>" << std::endl;
            } else {
                centro.posicion(parada);
            }
        } else if (orden == "CARGAR") {
            centro.cargar();
        } else if (orden == "ENTREGAR") {
            centro.entregar();
        } else if (orden == "FALLO") {
            centro.fallo();
        } else if (orden == "ESTADO") {
            centro.estado();
        } else if (orden == "CERRAR_DIA") {
            centro.cerrarDia();
        } else if (orden == "NUEVO_DIA") {
            centro.nuevoDia();
        } else {
            std::cout << "RECHAZADO: orden desconocida " << orden << std::endl;
        }
    }
    return 0;
}