# Registro de decisiones (cuaderno de decisiones)

Una línea por decisión: fecha — quién: qué se decidió y por qué.

- 27/10 — Hao Jun y Pablo: la ruta (se modifica por posición, por el medio) es la estructura que se implementa dos veces: `ListaContigua` y `ListaEnlazada`, las dos detrás de la interfaz abstracta `Ruta`.
- 27/10 — Hao Jun y Pablo: la cinta y las reentregas son `Cola` (FIFO); la furgoneta es `Pila` (LIFO).
- 05/11 — Hao Jun y Pablo: cambia el reparto del plan E0: Hao Jun implementa `Paquete` y `Pila` (estaban a nombre de Pablo). Quien implementa sigue sin probar su módulo.
- 05/11 — Hao Jun y Pablo: las órdenes imposibles del usuario (posición inválida, parada inexistente, furgoneta vacía) se rechazan con un mensaje; `assert` solo para errores de programación dentro de las estructuras.
- 05/11 — Hao Jun y Pablo: `Centro` no se copia (constructor de copia y `operator=` privados y sin definir).
- 07/12 — Hao Jun: `Cola` pasa a lista circular doble con nodo centinela. Así `encolar` y `desencolar` no tienen caso especial para la cola vacía. Coste: un puntero más por nodo y un nodo extra. Descartado: seguir con `primero_`/`ultimo_` y un `if` para la cola vacía.
- 07/12 — Hao Jun: `Pila` pasa a lista circular doble con centinela, por uniformidad con `Cola`. La cima es `centinela_->getAnterior()`: `apilar`, `desapilar` y `cima` trabajan todos por ese extremo.
- 07/12 — Hao Jun: `ListaContigua` empieza con capacidad 2 y duplica al llenarse (`crecer()`); `borrar` no limpia la última casilla, basta con bajar `tam_`.
- 07/12 — Hao Jun: `ListaEnlazada` pasa a lista circular doble con centinela: insertar o borrar en la posición 0 no es un caso especial (el nodo anterior es el centinela). Pendiente de revisión por Pablo, que es quien la tenía asignada.
- 08/12 — Pablo: revisada y aceptada `ListaEnlazada` con lista circular doble y nodo centinela (PC-3).
- 08/12 — Pablo: en `cerrarDia()`, si quedan paquetes sin repartir dentro de `furgoneta_`, se descargan y pasan a `reentregas_` (contando como fallados del día) para no perder mercancía; en `nuevoDia()` se ponen a cero los contadores diarios (`entregados_`, `fallados_`, `kilos_cargados_`) conservando `reentregas_` y `cinta_`.
