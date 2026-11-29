#include "GestorArchivos.h"
#include "Curso.h"
#include "Diplomado.h"
#include "Bootcamp.h"
#include <fstream>
#include <sstream>
#include <iostream>

// Guarda un alumno nuevo al final del archivo
void GestorArchivos::guardarAlumno(Alumno* alumno) {
    ofstream archivo("alumnos.txt", ios::app); // ios::app para agregar sin borrar
    if (archivo.is_open()) {
        archivo << alumno->getCedula() << "," << alumno->getNombre() << "," 
                << alumno->getCorreo() << "," << alumno->getNombrePrograma() << ","
                << alumno->getNota1() << "," << alumno->getNota2() << "," << alumno->getNota3() << "\n";
        archivo.close();
    }
}

// Guarda un profesor nuevo al final del archivo
void GestorArchivos::guardarProfesor(Profesor* profesor) {
    ofstream archivo("profesores.txt", ios::app);
    if (archivo.is_open()) {
        archivo << profesor->getCedula() << "," << profesor->getNombre() << "," 
                << profesor->getCorreo() << "," << profesor->getEspecialidad() << "," 
                << profesor->getMateria() << "\n";
        archivo.close();
    }
}

// Lee todos los alumnos del archivo
vector<Alumno*> GestorArchivos::leerAlumnos() {
    vector<Alumno*> lista;
    ifstream archivo("alumnos.txt");
    string linea;
    
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string cedula, nombre, correo, tipo, n1, n2, n3;
        
        // Separamos los datos por comas
        getline(ss, cedula, ',');
        getline(ss, nombre, ',');
        getline(ss, correo, ',');
        getline(ss, tipo, ',');
        getline(ss, n1, ',');
        getline(ss, n2, ',');
        getline(ss, n3, ',');

        // Creamos el programa segun el tipo
        ProgramaAcademico* prog;
        if (tipo == "Curso") prog = new Curso();
        else if (tipo == "Diplomado") prog = new Diplomado();
        else prog = new Bootcamp();

        Alumno* a = new Alumno(cedula, nombre, correo, prog);
        a->setNota1(stod(n1));
        a->setNota2(stod(n2));
        a->setNota3(stod(n3));
        lista.push_back(a);
    }
    archivo.close();
    return lista;
}

// Lee todos los profesores del archivo
vector<Profesor*> GestorArchivos::leerProfesores() {
    vector<Profesor*> lista;
    ifstream archivo("profesores.txt");
    string linea;
    
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string cedula, nombre, correo, esp, materia;
        
        getline(ss, cedula, ',');
        getline(ss, nombre, ',');
        getline(ss, correo, ',');
        getline(ss, esp, ',');
        getline(ss, materia, ',');

        lista.push_back(new Profesor(cedula, nombre, correo, esp, materia));
    }
    archivo.close();
    return lista;
}

// Actualiza el archivo de alumnos 
void GestorArchivos::sobrescribirAlumnos(const vector<Alumno*>& alumnos) {
    ofstream archivo("alumnos.txt"); // Sin ios::app para borrar y escribir de nuevo
    if (archivo.is_open()) {
        for (Alumno* a : alumnos) {
            archivo << a->getCedula() << "," << a->getNombre() << "," 
                    << a->getCorreo() << "," << a->getNombrePrograma() << ","
                    << a->getNota1() << "," << a->getNota2() << "," << a->getNota3() << "\n";
        }
        archivo.close();
    }
}
