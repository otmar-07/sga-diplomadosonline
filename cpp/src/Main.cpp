#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <fstream>
#include <limits>
#include "Persona.h"
#include "Alumno.h"
#include "Profesor.h"
#include "GestorArchivos.h"
#include "Curso.h"
#include "Diplomado.h"
#include "Bootcamp.h"

using namespace std;

// Listas en memoria
vector<Alumno*> alumnos;
vector<Profesor*> profesores;

// Estructuras para deshacer y certificados
stack<string> pilaDeshacer;
queue<Alumno*> colaCertificados;

// Opcion 1
void registrarAlumno() {
    string cedula, nombre, correo;
    int tipo;
    
    cout << "Cedula: "; cin >> cedula;
    cout << "Nombre Completo: "; cin >> ws; getline(cin, nombre);
    cout << "Correo: "; cin >> correo;
    cout << "Tipo de Programa (1. Curso, 2. Diplomado, 3. Bootcamp): "; cin >> tipo;

    ProgramaAcademico* prog;
    if (tipo == 1) prog = new Curso();
    else if (tipo == 2) prog = new Diplomado();
    else prog = new Bootcamp();

    Alumno* nuevo = new Alumno(cedula, nombre, correo, prog);
    alumnos.push_back(nuevo);
    GestorArchivos::guardarAlumno(nuevo);
    cout << "Alumno registrado y guardado.\n";
}

// Opcion 2
void registrarProfesor() {
    string cedula, nombre, correo, esp, materia;
    
    cout << "Cedula: "; cin >> cedula;
    cout << "Nombre Completo: "; cin >> ws; getline(cin, nombre);
    cout << "Correo: "; cin >> correo;
    cout << "Especialidad: "; cin >> ws; getline(cin, esp);
    cout << "Materia: "; cin >> ws; getline(cin, materia);

    Profesor* nuevo = new Profesor(cedula, nombre, correo, esp, materia);
    profesores.push_back(nuevo);
    GestorArchivos::guardarProfesor(nuevo);
    cout << "Profesor registrado y guardado.\n";
}

// Opcion 3
void registrarNota() {
    string cedula;
    cout << "Ingrese cedula del alumno: "; cin >> cedula;
    
    Alumno* encontrado = nullptr;
    for (Alumno* a : alumnos) {
        if (a->getCedula() == cedula) { encontrado = a; break; }
    }

    if (!encontrado) { cout << "Alumno no encontrado.\n"; return; }

    double nota;
    cout << "Ingrese nota (1-20): "; cin >> nota;

    string estadoAnterior = "";
    // Buscamos cual nota esta vacia y guardamos el estado en la pila
    if (encontrado->getNota1() == 0.0) {
        estadoAnterior = cedula + ",1," + to_string(encontrado->getNota1());
        encontrado->setNota1(nota);
    } else if (encontrado->getNota2() == 0.0) {
        estadoAnterior = cedula + ",2," + to_string(encontrado->getNota2());
        encontrado->setNota2(nota);
    } else if (encontrado->getNota3() == 0.0) {
        estadoAnterior = cedula + ",3," + to_string(encontrado->getNota3());
        encontrado->setNota3(nota);
    } else {
        cout << "Ya tiene 3 notas registradas.\n"; return;
    }

    pilaDeshacer.push(estadoAnterior);
    GestorArchivos::sobrescribirAlumnos(alumnos);
    cout << "Nota registrada.\n";
}

// Opcion 4 (Pila LIFO)
void deshacerNota() {
    if (pilaDeshacer.empty()) { cout << "Nada que deshacer.\n"; return; }

    string ultimaAccion = pilaDeshacer.top();
    pilaDeshacer.pop();

    // Separamos los datos guardados en la pila
    size_t pos1 = ultimaAccion.find(',');
    size_t pos2 = ultimaAccion.find(',', pos1 + 1);
    
    string cedula = ultimaAccion.substr(0, pos1);
    int numNota = stoi(ultimaAccion.substr(pos1 + 1, pos2 - pos1 - 1));
    double valorAnterior = stod(ultimaAccion.substr(pos2 + 1));

    for (Alumno* a : alumnos) {
        if (a->getCedula() == cedula) {
            if (numNota == 1) a->setNota1(valorAnterior);
            else if (numNota == 2) a->setNota2(valorAnterior);
            else if (numNota == 3) a->setNota3(valorAnterior);
            break;
        }
    }
    GestorArchivos::sobrescribirAlumnos(alumnos);
    cout << "Nota deshecha.\n";
}

// Opcion 5 (Cola FIFO)
void generarCertificados() {
    while (!colaCertificados.empty()) colaCertificados.pop();

    for (Alumno* a : alumnos) {
        if (a->estaAprobado()) colaCertificados.push(a);
    }

    if (colaCertificados.empty()) { cout << "No hay aprobados.\n"; return; }

    ofstream archivo("certificados_pendientes.txt");
    archivo << "==========================================\n";
    archivo << "REPORTE DE CERTIFICADOS PENDIENTES\n";
    archivo << "==========================================\n";
    archivo << "Total de graduandos en cola: " << colaCertificados.size() << "\n\n";

    int contador = 1;
    while (!colaCertificados.empty()) {
        Alumno* a = colaCertificados.front();
        colaCertificados.pop();
        double promedio = (a->getNota1() + a->getNota2() + a->getNota3()) / 3.0;
        
        archivo << contador << ". [" << a->getCedula() << "] " << a->getNombre() << "\n";
        archivo << "- Programa: " << a->getNombrePrograma() << "\n";
        archivo << "- Promedio Final: " << promedio << "\n";
        archivo << "- Estatus: APROBADO\n\n";
        contador++;
    }
    archivo.close();
    cout << "Certificados generados en 'certificados_pendientes.txt'.\n";
}

// Opcion 6
void mostrarReporte() {
    cout << "\n--- PROFESORES ---\n";
    for (Profesor* p : profesores) {
        cout << "[" << p->getCedula() << "] " << p->getNombre() << " | " << p->getEspecialidad() << "\n";
    }

    cout << "\n--- ALUMNOS ---\n";
    for (Alumno* a : alumnos) {
        double promedio = (a->getNota1() + a->getNota2() + a->getNota3()) / 3.0;
        cout << "[" << a->getCedula() << "] " << a->getNombre() << " | " << a->getNombrePrograma() 
             << " | Prom: " << promedio << " | " << (a->estaAprobado() ? "APROBADO" : "REPROBADO") << "\n";
    }
}

int main() {
    // Cargamos los datos al iniciar
    alumnos = GestorArchivos::leerAlumnos();
    profesores = GestorArchivos::leerProfesores();

    int opcion = 0;
    do {
        cout << "\n==========================================================\n";
        cout << "SGA-DO: SISTEMA DIPLOMADOSONLINE\n";
        cout << "==========================================================\n";
        cout << "1. Registrar Alumno\n";
        cout << "2. Registrar Profesor\n";
        cout << "3. Registrar Notas\n";
        cout << "4. Deshacer Nota\n";
        cout << "5. Generar Certificados\n";
        cout << "6. Reporte General\n";
        cout << "7. Salir\n";
        cout << "==========================================================\n";
        cout << "Seleccione una opcion: ";

        // Validacion para evitar que se rompa si escriben letras 
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: Ingrese un valor numerico valido.\n";
            continue;
        }

        switch (opcion) {
            case 1: registrarAlumno(); break;
            case 2: registrarProfesor(); break;
            case 3: registrarNota(); break;
            case 4: deshacerNota(); break;
            case 5: generarCertificados(); break;
            case 6: mostrarReporte(); break;
            case 7: cout << "Saliendo...\n"; break;
            default: cout << "Opcion invalida.\n";
        }
    } while (opcion != 7);

    // Liberar memoria dinamica antes de salir
    for (Alumno* a : alumnos) delete a;
    for (Profesor* p : profesores) delete p;

    return 0;
}
