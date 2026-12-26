# gestionDeComponestes

Proyecto C++23 con TDD (Catch2), CMake + Ninja y sanitizers en Debug.

## Que es cada cosa
- **C++23**: la version del lenguaje. Se declara en CMakeLists.txt y
  el compilador la exige; no depende del editor que uses.
- **CMake**: describe el proyecto (que se compila y como) en
  CMakeLists.txt. Es la fuente de verdad: si compila por consola,
  compila en cualquier maquina y con cualquier editor.
- **Ninja**: el ejecutor que CMake genera; compila rapido y solo
  recompila lo que cambio. En TDD el ciclo debe ser corto.
- **Catch2**: la libreria de pruebas. Cada prueba vive junto al modulo que prueba, en su misma carpeta, y
  declara el comportamiento esperado antes de escribir el codigo.
- **Sanitizers** (AddressSanitizer y UndefinedBehaviorSanitizer):
  vigilan la memoria y el comportamiento indefinido mientras corren
  las pruebas en Debug. Cazan errores que ninguna asercion ve.
- **clangd**: el servidor de lenguaje que Kate usa para autocompletar
  y navegar. Lee build/compile_commands.json, que CMake genera
  porque el proyecto lo pide; sin ese archivo clangd adivina.
  clang-format y clang-tidy vienen en el mismo paquete clang de
  Arch y usan ese mismo mapa.
- **gcovr**: mide que lineas tocaron las pruebas. Necesita una
  compilacion instrumentada aparte, ver Cobertura abajo.
- **build/**: carpeta de compilacion, separada de las fuentes y
  fuera de Git (.gitignore). Borrarla no pierde nada: se regenera.

## Primera vez (configurar)
Esto se hace una sola vez, o cuando cambie CMakeLists.txt:
```sh
cmake -S . -B build -G Ninja
```
- `-S .` : las fuentes estan aqui.
- `-B build` : compila dentro de build/, sin ensuciar las fuentes.
- `-G Ninja` : genera archivos para Ninja.

## Ciclo TDD diario
Ya configurado, el ciclo de cada dia es compilar y probar:
```sh
cmake --build build
ctest --test-dir build --output-on-failure
./build/gestionDeComponestes
```
- `cmake --build build` compila solo lo que cambio.
- `ctest` corre las pruebas; `--output-on-failure` muestra el
  detalle solo cuando una prueba falla.
- El ultimo comando ejecuta el programa.

El mismo ciclo diario en un solo comando (compila y, solo si compila
bien, corre las pruebas):
```sh
cmake --build build && ctest --test-dir build --output-on-failure
```

## Cobertura (cuando quieras medirla)
En una carpeta aparte, para no mezclarla con el ciclo diario:
```sh
cmake -S . -B build-cobertura -G Ninja -DCOBERTURA=ON
cmake --build build-cobertura
ctest --test-dir build-cobertura
gcovr --root . build-cobertura
```
- `-DCOBERTURA=ON` instrumenta el codigo al compilar.
- Las pruebas dejan los datos de que lineas se ejecutaron.
- `gcovr` resume esos datos: que porcentaje cubren tus pruebas.

## El ritmo TDD
1. Escribe una prueba que falle (rojo): declara lo que debe pasar.
2. Escribe el codigo minimo para que pase (verde).
3. Refactoriza con las pruebas en verde como red de seguridad.
