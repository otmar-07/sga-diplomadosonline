#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H

#include "Alumno.h"
#include "Profesor.h"
#include <vector>
#include <string>

using namespace std;

// Clase encargada de guardar y leer en los archivos .txt
class GestorArchivos {
public:
    static void guardarAlumno(Alumno* alumno);
    static void guardarProfesor(Profesor* profesor);
    static vector<Alumno*> leerAlumnos();
    static vector<Profesor*> leerProfesores();
    static void sobrescribirAlumnos(const vector<Alumno*>& alumnos);
};

#endif
