# Contrato de interfaces (E1)

Autores: Hao Jun Zhang y Pablo

Este documento congela las cabeceras de `include/`. A partir de la etiqueta `E1`,
cualquier cambio en `include/` necesita una petición de cambio escrita y aceptada por los dos.

Reglas comunes a todos los módulos:
- Las precondiciones (Pre) se comprueban con `assert`.
- Toda clase que posee memoria tiene regla de tres: destructor, constructor de copia y `operator=`.
- `operator=` recibe el parámetro por valor y usa `intercambio` (copia e intercambio, sin `std::move`).
- Sin contenedores de la biblioteca estándar ni punteros inteligentes.

> Cambio respecto al plan de E0: Hao Jun implementa `Paquete` y `Pila` (en el plan estaban a nombre de Pablo). Las pruebas siguen la regla: quien implementa no prueba.

---

## Paquete
Implementa: Hao Jun · Prueba: Pablo
Datos de un paquete: identificador, parada y kilos. No posee memoria dinámica (no necesita regla de tres).

| Función | Qué hace | Pre |
|---|---|---|
| `Paquete()` | Paquete vacío | — |
| `Paquete(id, parada, kilos)` | Crea un paquete | `id` y `parada` no vacíos, `kilos > 0` |
| `std::string id() const` | Devuelve el identificador | — |
| `std::string parada() const` | Devuelve la parada | — |
| `int kilos() const` | Devuelve el peso | — |

## Cola (FIFO)
Implementa: Hao Jun · Prueba: Pablo
Se usa para la cinta (paquetes nuevos) y para las reentregas. Lista circular doblemente enlazada de `NodoCola` con nodo centinela (desde el 07/12, ver PC-1 en `05-peticiones-de-cambio.md`): el primero es `centinela_->getSiguiente()` y el último `centinela_->getAnterior()`.

| Función | Qué hace | Pre |
|---|---|---|
| `Cola()` | Cola vacía | — |
| `~Cola()`, `Cola(const Cola&)`, `operator=(Cola)` | Regla de tres (copia profunda) | — |
| `void intercambio(Cola& c)` | Intercambia el contenido de las dos colas | — |
| `void encolar(const Paquete& p)` | Añade al final | — |
| `void desencolar()` | Quita el primero | `!vacia()` |
| `Paquete frente() const` | Devuelve el primero | `!vacia()` |
| `bool vacia() const` | ¿Está vacía? | — |
| `int tam() const` | Número de paquetes | — |

## Pila (LIFO)
Implementa: Hao Jun · Prueba: Pablo
Es la furgoneta: solo se accede a lo último cargado. Lista circular doblemente enlazada de `NodoPila` con nodo centinela (desde el 07/12, ver PC-2): la cima es `centinela_->getAnterior()`.

| Función | Qué hace | Pre |
|---|---|---|
| `Pila()` | Pila vacía | — |
| `~Pila()`, `Pila(const Pila&)`, `operator=(Pila)` | Regla de tres (copia profunda, mismo orden) | — |
| `void intercambio(Pila& p)` | Intercambia el contenido | — |
| `void apilar(const Paquete& p)` | Pone encima | — |
| `void desapilar()` | Quita el de encima | `!vacia()` |
| `Paquete cima() const` | Devuelve el de encima | `!vacia()` |
| `bool vacia() const` | ¿Está vacía? | — |
| `int tam() const` | Número de paquetes | — |

## Ruta (interfaz abstracta)
La ruta del día: secuencia de paradas que se modifica por el medio. Clase abstracta con destructor virtual; el resto del programa solo usa `Ruta*`.

| Función | Qué hace | Pre |
|---|---|---|
| `int tam() const` | Número de paradas | — |
| `bool vacia() const` | ¿No hay paradas? | — |
| `std::string at(int i) const` | Parada en la posición `i` | `0 <= i < tam()` |
| `void insertar(int i, const std::string& parada)` | Inserta en la posición `i` | `0 <= i <= tam()` |
| `void borrar(int i)` | Quita la parada de la posición `i` | `0 <= i < tam()` |
| `int posicion(const std::string& parada) const` | Posición de la parada, o `-1` si no está | — |

## ListaContigua : Ruta
Implementa: Hao Jun · Prueba: Pablo
Bloque contiguo `std::string*` que crece al doble (`crecer()`, privada). Capacidad inicial 2.
Regla de tres + `intercambio(ListaContigua&)`. Mismas funciones y Pre que `Ruta`.

## ListaEnlazada : Ruta
Implementa: Pablo · Prueba: Hao Jun
Lista circular doblemente enlazada de `NodoRuta` con nodo centinela (desde el 07/12, ver PC-3): la parada 0 es `centinela_->getSiguiente()`.
Regla de tres + `intercambio(ListaEnlazada&)`. Mismas funciones y Pre que `Ruta`.

## Centro
Implementa: los dos (Hao Jun: ruta y carga; Pablo: entrega, fallos y cierre de día) · Prueba: cada uno la parte del otro
Contiene `Cola cinta_`, `Cola reentregas_`, `Pila furgoneta_`, `Ruta* ruta_`. Posee `ruta_` (lo crea con `new` y lo borra en el destructor). No se copia: constructor de copia y `operator=` privados y sin definir.

| Función | Orden | Pre |
|---|---|---|
| `Centro(bool enlazada)` | elige `ListaEnlazada` (true) o `ListaContigua` (false) | — |
| `void SetfurgonetaCapacidad(int kilos)` | `FURGONETA` | `kilos > 0` |
| `void recibir(id, parada, kilos)` | `RECIBIR` | `kilos > 0` |
| `void fijarRuta(const std::string* paradas, int n)` | `RUTA` | `n >= 0` |
| `void insertar(parada, posicion)` | `INSERTAR` | posición inválida → se rechaza con mensaje |
| `void anular(parada)` | `ANULAR` | parada inexistente → se rechaza con mensaje |
| `void posicion(parada) const` | `POSICION` | — |
| `void cargar()` | `CARGAR` | — (no supera la capacidad) |
| `void entregar()` | `ENTREGAR` | furgoneta vacía → se rechaza con mensaje |
| `void fallo()` | `FALLO` | furgoneta vacía → se rechaza con mensaje |
| `void estado() const` | `ESTADO` | — |
| `void cerrarDia()` | `CERRAR_DIA` | — |
| `void nuevoDia()` | `NUEVO_DIA` | — |

Las órdenes que vienen del usuario no se comprueban con `assert` (el programa no debe abortar por una orden imposible): se rechazan con un mensaje. `assert` se reserva para errores de programación dentro de las estructuras.
