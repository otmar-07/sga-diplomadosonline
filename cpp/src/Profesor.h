#ifndef PROFESOR_H
#define PROFESOR_H

#include "Persona.h"
#include <string>
using namespace std;

// La clase Profesor hereda de Persona
class Profesor : public Persona {
private:
    string especialidad;
    string materia;

public:
    // Constructor
    Profesor(string cedula, string nombre, string correo, string especialidad, string materia);
    
    // Destructor
    virtual ~Profesor(); 

    // Metodos para obtener los datos
    string getEspecialidad() const;
    string getMateria() const;
};

#endif