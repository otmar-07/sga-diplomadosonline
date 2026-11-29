#include "Diplomado.h"

bool Diplomado::evaluarAprobacion(double n1, double n2, double n3) const {
    double promedio = (n1 + n2 + n3) / 3.0;
    // Regla: promedio mayor o igual a 14
    return promedio >= 14.0;
}
string Diplomado::getNombre() const { return "Diplomado"; }