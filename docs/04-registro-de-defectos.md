# Registro de defectos

| # | Fecha | Módulo | Qué pasaba | Cómo se detectó | Arreglo |
|---|---|---|---|---|---|
| D1 | 07/12 | `Cola` | Faltaban `desencolar()` y `frente()`; las pruebas pasaban igual porque solo probaban la cola vacía | Revisión del código frente al contrato | Implementadas en la rama `modulo/cola` |
| D2 | 07/12 | `Cola` | Constructor de copia sin `aux = aux->getSiguiente()`: bucle infinito que pide memoria sin parar | Revisión del código antes de compilar | Añadido el avance del puntero |
| D3 | 07/12 | `Cola` | El destructor ponía `centinela_ = nullptr` antes de `delete centinela_`: fuga del centinela | Revisión del código | Primero `delete`, después `nullptr` |
| D4 | 07/12 | `Cola` | `desencolar()` desenganchaba el primer nodo pero no hacía `delete`: fuga de un nodo por llamada | Revisión del código | Añadido `delete actual` |
| D5 | 07/12 | `Cola` | `frente()` sin `assert`: con la cola vacía devolvía en silencio el `Paquete()` vacío del centinela | Revisión frente a la Pre del contrato | Añadido `assert(tam_ != 0)` |
| D6 | 07/12 | `Pila` | Constructor de copia comparaba con `this->centinela_` en vez de `original.centinela_`: bucle infinito | Revisión del código | Comparar con el centinela del original |
| D7 | 07/12 | `Cola`, `Pila` | Commit `5a49f20` no compilaba: `Cola.h` seguía con `centinela` (sin `_`), a `desapilar` le faltaba `;` y `cima()` usaba el antiguo `cima_`. Los ficheros estaban cambiados en el editor pero sin guardar | Compilación desde un clon limpio de la rama | Commit `40bc36a` |
| D8 | 07/12 | `ListaContigua` | `crecer()` hacía `delete[]` del bloque antes de copiar las paradas al nuevo: se perdían todas | Revisión del código | Orden: pedir bloque nuevo, copiar, liberar el viejo |
| D9 | 07/12 | `ListaContigua` | `crecer()` no actualizaba `cap_`: más adelante se escribía fuera del bloque | Revisión del código | `cap_ = cap_ * 2` |
| D10 | 07/12 | `ListaContigua` | `at(i)` recorría con un bucle y devolvía la posición `i-1`; además la Pre usaba `<=` | Revisión del código (traza a mano con 3 paradas) | Acceso directo `datos_[i]` (O(1)) y Pre `0 <= i < tam_` |
| D11 | 07/12 | `ListaContigua` | `insertar` desplazaba de delante hacia atrás y machacaba las paradas; la Pre usaba `<` y no dejaba insertar en una lista vacía | Traza a mano con `[A, B, C]` | Desplazar de atrás hacia delante; Pre `0 <= i <= tam_` |
| D12 | 07/12 | `ListaContigua` | `borrar` usaba `pos` en vez de `i` dentro del bucle y leía `datos_[tam_]` (fuera del bloque si estaba lleno) | Revisión del código | Bucle `i < tam_ - 1` con `datos_[i] = datos_[i + 1]` |
| D13 | 07/12 | `ListaContigua` | `posicion` no devolvía `-1` si no encontraba la parada (comportamiento indefinido) y `pos+1;` no hacía nada | Revisión del código / aviso del compilador | `return i` dentro del bucle y `return -1` al final |
| D14 | 07/12 | `tests/` | `tests/test_Listacontigua` y `tests/test_centro` no tenían extensión `.cpp`: el `Makefile` no los compilaba ni ejecutaba | Revisión de la salida de `make test` durante la integración | Renombrados a `test_listacontigua.cpp` y `test_centro.cpp` |
| D15 | 08/12 | `Centro` | `cerrarDia` contaba como «sin cargar» los paquetes que fallaron ese día (restaba solo los descargados de la furgoneta, no los de `FALLO`) | Ejecutando `datos/dia_normal.txt`: día 2 con un FALLO mostraba «Sin cargar: 1» en vez de 0 | `sinCargar = cinta + reentregas - fallados_` (revisado por Pablo) |
