# Peticiones de cambio

Cambios en `include/` después de congelar el contrato (E1, 05/11).

## PC-1 · `Cola.h` — 07/12 — Hao Jun
- **Qué cambia:** la parte privada. `NodoCola` gana el puntero `anterior` con `getAnterior`/`setAnterior` y su constructor pasa a recibir `(dato, siguiente, anterior)`. `Cola` sustituye `primero_` y `ultimo_` por un único `centinela_` (lista circular doble con nodo centinela).
- **Por qué no se vio antes:** en E1 solo pensamos en la interfaz pública; la representación con centinela la vimos después en clase, al implementar.
- **A quién afecta:** a nadie fuera de `Cola`: la interfaz pública (`encolar`, `desencolar`, `frente`, `vacia`, `tam`, regla de tres) no cambia. `Centro` y las pruebas siguen compilando sin tocarlos.

## PC-2 · `Pila.h` — 07/12 — Hao Jun
- **Qué cambia:** la parte privada. `NodoPila` gana `siguente` con `getSiguente`/`setSiguente` y su constructor pasa a `(dato, anterior, siguiente)`. `Pila` sustituye `cima_` por `centinela_`; la cima es `centinela_->getAnterior()`.
- **Por qué no se vio antes:** mismo motivo que PC-1; se cambia también para que `Cola` y `Pila` sigan el mismo esquema.
- **A quién afecta:** a nadie fuera de `Pila`: la interfaz pública no cambia.

## PC-3 · `ListaEnlazada.h` — 07/12 — Hao Jun (revisada y aceptada por Pablo el 08/12)
- **Qué cambia:** la parte privada. `NodoRuta` gana `anterior` con `getAnterior`/`setAnterior` (y se corrige `siguente` → `siguiente`); su constructor pasa a `(parada, siguiente, anterior)`. `ListaEnlazada` sustituye `primero_` por `centinela_`.
- **Por qué no se vio antes:** con una lista simple, insertar y borrar en la posición 0 eran un caso especial que no habíamos previsto en E1.
- **A quién afecta:** a Pablo, responsable del módulo (tiene que revisarlo y aceptarlo). La interfaz pública (la de `Ruta`) no cambia, así que `Centro` no se ve afectado.
## PC-4 · `Centro.h` — 08/12 — Hao Jun
- **Qué cambia:** `void furgoneta(int kilos)` pasa a llamarse `void SetfurgonetaCapacidad(int kilos)`. Mismo parámetro y mismo comportamiento.
- **Por qué no se vio antes:** el nombre `furgoneta` coincide con el atributo `furgoneta_` (la `Pila`) y al implementar se confundían; el nuevo nombre dice que solo fija la capacidad.
- **A quién afecta:** a `main` (aún sin implementar). Pablo no lo usa en su parte ni en `test_centro.cpp`.

