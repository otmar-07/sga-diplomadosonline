# SGA-DO - Implementación en C++

Sistema de Gestión Académica (SGA-DO) desarrollado por consola en C++. Guarda la información en archivos de texto plano (.txt).

## Cómo ejecutar el proyecto

Este proyecto usa múltiples archivos (cabeceras `.h` y lógica `.cpp`), por lo que debe compilarse desde la terminal. 

Abre una terminal en la carpeta `cpp/src` y ejecuta los siguientes comandos en orden:

```bash
g++ *.cpp -o sga
.\sga
```

## Estructura del Proyecto

El código está organizado separando las cabeceras (`.h`) de las implementaciones (`.cpp`):

```text
cpp/
└── src/
    ├── Persona.h / .cpp
    ├── Profesor.h / .cpp
    ├── Alumno.h / .cpp
    ├── ProgramaAcademico.h
    ├── Curso.h / .cpp
    ├── Diplomado.h / .cpp
    ├── Bootcamp.h / .cpp
    ├── GestorArchivos.h / .cpp
    └── Main.cpp
