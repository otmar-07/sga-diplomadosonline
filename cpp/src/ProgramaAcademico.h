#ifndef PROGRAMAACADEMICO_H
#define PROGRAMAACADEMICO_H
#include <string>
using namespace std;

// Clase base abstracta para los programas
class ProgramaAcademico {
public:
    virtual ~ProgramaAcademico() {}
    // Metodo que las clases hijas implementaran con sus propias reglas
    virtual bool evaluarAprobacion(double n1, double n2, double n3) const = 0;
    virtual string getNombre() const = 0;
};
#endif