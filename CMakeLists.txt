cmake_minimum_required(VERSION 3.25)
project(gestionDeComponestes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# compile_commands.json en build/: es el mapa que clangd (el servidor
# de lenguaje que usa Kate) necesita para autocompletar y navegar
# sabiendo que es C++23 y donde estan los encabezados.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Cobertura apagada por omision: se enciende solo en una carpeta de
# compilacion aparte (ver README), para no mezclarla con el ciclo
# diario. gcovr lee los datos que deja --coverage al correr pruebas.
option(COBERTURA "Instrumentar para medir cobertura con gcovr" OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()
if(COBERTURA)
  add_compile_options(--coverage)
  add_link_options(--coverage)
endif()

add_library(nucleo src/saludo/saludo.cpp)
target_include_directories(nucleo PUBLIC src)

# Aplicacion QML para Qt Creator: hola mundo en qml/Main.qml.
find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick)
qt_standard_project_setup(REQUIRES 6.5)
qt_add_executable(gestionDeComponestes src/main.cpp)
qt_add_qml_module(gestionDeComponestes URI gestionDeComponestesModulo VERSION 1.0 QML_FILES qml/Main.qml)
target_link_libraries(gestionDeComponestes PRIVATE nucleo Qt6::Quick)

enable_testing()
add_executable(pruebas src/saludo/saludo_test.cpp src/main_pruebas.cpp)
# Catch2 3, el marco estable, del paquete de Arch.
find_package(Catch2 3 REQUIRED)
target_link_libraries(pruebas PRIVATE nucleo Catch2::Catch2WithMain)
include(CTest)
add_test(NAME pruebas COMMAND pruebas)
