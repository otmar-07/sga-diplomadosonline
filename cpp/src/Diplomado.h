#ifndef DIPLOMADO_H
#define DIPLOMADO_H
#include "ProgramaAcademico.h"

class Diplomado : public ProgramaAcademico {
public:
    bool evaluarAprobacion(double n1, double n2, double n3) const override;
    string getNombre() const override;
};
#endif