#include "Curso.h"

bool Curso::evaluarAprobacion(double n1, double n2, double n3) const {
    double promedio = (n1 + n2 + n3) / 3.0;
    // Regla: promedio mayor o igual a 10
    return promedio >= 10.0;
}
string Curso::getNombre() const { return "Curso"; }