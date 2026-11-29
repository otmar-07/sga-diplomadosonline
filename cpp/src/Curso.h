#ifndef CURSO_H
#define CURSO_H
#include "ProgramaAcademico.h"

class Curso : public ProgramaAcademico {
public:
    bool evaluarAprobacion(double n1, double n2, double n3) const override;
    string getNombre() const override;
};
#endif