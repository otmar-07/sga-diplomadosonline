#ifndef BOOTCAMP_H
#define BOOTCAMP_H
#include "ProgramaAcademico.h"

class Bootcamp : public ProgramaAcademico {
public:
    bool evaluarAprobacion(double n1, double n2, double n3) const override;
    string getNombre() const override;
};
#endif