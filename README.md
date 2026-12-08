# El centro de reparto

Proyecto de *Programación con estructuras lineales* (curso 2026-27).

## Cómo se compila
```
make        # construye ./reparto
make test   # ejecuta todas las baterías de tests/
make san    # pruebas + ficheros de datos/ con AddressSanitizer
./reparto < datos/<fichero>.txt
```

En Windows (MSYS2) AddressSanitizer no está disponible: `make SANFLAGS=` y `make test SANFLAGS=`.

### Con CMake (C++23)
```
cmake -S . -B build-cmake
cmake --build build-cmake
./build-cmake/run_app < datos/<fichero>.txt
```

### Con VS Code
`.vscode/tasks.json` trae tres tareas (Ctrl+Shift+B o *Terminal → Run Task*):
- **C++: compilar el fichero activo**
- **C++: compilar todos los .cpp de la carpeta**
- **C++: compilar el fichero activo CON sanitizers**

## Estado

| Módulo | Implementa | Prueba | Estado |
|---|---|---|---|
| `Paquete` | Hao Jun | Pablo | Hecho |
| `Cola` | Hao Jun | Pablo | Hecho (pruebas unitarias completadas por Pablo) |
| `Pila` | Hao Jun | Pablo | Hecho (pruebas unitarias completadas por Pablo) |
| `ListaContigua` | Hao Jun | Pablo | Hecho (pruebas unitarias completadas por Pablo) |
| `ListaEnlazada` | Hao Jun (revisada por Pablo, PC-3) | Pablo | Hecho (revisada y con pruebas unitarias) |
| `Centro` + `main` | Los dos | Cada uno la parte del otro | En curso (entrega, fallos, estado y cierre de día hechos por Pablo; falta ruta/carga y parser de `main`) |

Documentación en `docs/`: plan (01), contrato (02), decisiones (03), defectos (04), peticiones de cambio (05), integración (07).

## Estructura
- `src/` implementaciones y `main`
- `tests/` una batería por módulo
- `docs/` documentación (`01-plan-de-equipo.md`)
