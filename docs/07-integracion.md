# Informe de integración

## Primera integración (E2) — 07/12

**Fuera de plazo.** La E2 era el 26/11 y la integración real se hizo el 07/12 (PR #2, rama `modulo/cola` → `main`, commit `822da05`). Entre el 12/11 y el 07/12 no hubo commits: el trabajo en paralelo de esas semanas no se hizo, y es lo primero que hay que reconocer.

### Qué se juntó
- `Cola` y `Pila` reescritas con lista circular doble y centinela (PC-1, PC-2).
- `ListaContigua` implementada entera (estaba vacía).
- `ListaEnlazada` implementada con centinela (PC-3). Estaba asignada a Pablo y seguía vacía; la escribió Hao Jun para poder integrar. Esto rompe la regla «nadie toca los módulos del otro» y queda pendiente de que Pablo la revise.

### Qué falló al juntar lo que por separado «pasaba»
1. **Las pruebas no probaban nada.** Todas las baterías de E1 solo comprobaban el objeto recién creado (`vacia()`, `tam() == 0`). Por eso `make test` pasaba aunque `Cola` no tuviera `desencolar` ni `frente` (D1): una función declarada y no definida no da error de enlace si nadie la llama. Lección: una prueba que solo mira el estado inicial no detecta nada.
2. **Dos baterías no se ejecutaban.** `test_Listacontigua` y `test_centro` no tenían `.cpp`, y el `Makefile` busca `tests/test_*.cpp` (D14). Nadie lo notó porque `make test` decía «Todas las pruebas pasan».
3. **La rama compiló en el portátil pero no en un clon limpio** (D7): había cambios sin guardar en el editor. El commit `5a49f20` dejó la rama sin compilar hasta `40bc36a`. Desde entonces se compila desde un clon limpio antes de fusionar.
4. **Un commit fue a `main` en local** en vez de a la rama (no llegó a subirse). Se movió a `modulo/cola` antes del push. Lección: crear la rama antes de empezar a trabajar.
5. **Windows (MSYS2):** no hay `make` (se usa `mingw32-make`), no hay AddressSanitizer (`-lasan` no existe, hay que compilar con `SANFLAGS=`) y el bucle de `make test` usa sintaxis de `sh`, que `cmd` no entiende («t was unexpected at this time»). En Windows las pruebas se lanzan a mano; `make san` se pasa en Linux.

### Estado tras la integración
- `make`, `make test` y `make san` terminan limpios desde un clon limpio de `main` (Linux, con AddressSanitizer).
- Además de las baterías del repositorio se probaron a mano `Cola`, `Pila`, `ListaContigua` y `ListaEnlazada` con: inserciones al principio, en medio y al final, borrados, copia, asignación (también `a = a`), 1000 inserciones seguidas (varios `crecer()`), y `delete` a través de `Ruta*`. Sin errores de memoria.

### Pendiente para la E3 (17/12)
- Baterías de verdad, escritas por quien no implementó: Pablo para `Cola`, `Pila`, `ListaContigua`; Hao Jun para `Paquete`; y `ListaEnlazada` la tiene que probar Pablo, porque ahora la implementó Hao Jun.
- `Centro` y `main` siguen vacíos.
- Ficheros de órdenes en `datos/`.
