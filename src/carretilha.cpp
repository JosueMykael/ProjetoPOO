// src/carretilha.cpp
#include "pesca/carretilha.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace pesca {

Carretilha::Carretilha(std::string modelo, double peso_gramas, int rolamentos)
    : EquipamentoPesca(std::move(modelo), peso_gramas), rolamentos_(rolamentos) {}

std::string Carretilha::categoria() const {
    return "CARRETILHA";
}

std::string Carretilha::detalhes_tecnicos() const {
    std::ostringstream oss;
    oss << rolamentos_ << " rolamentos, freio "
        << std::fixed << std::setprecision(1) << carga_freio_kg_ << " kg "
        << (calibrado_ ? "[calibrado]" : "[nao calibrado]");
    return oss.str();
}

void Carretilha::calibrar_freio(double carga_kg) {
    carga_freio_kg_ = carga_kg > 0.0 ? carga_kg : 0.0;
    calibrado_ = carga_freio_kg_ > 0.0;
}

double Carretilha::carga_freio_kg() const {
    return carga_freio_kg_;
}

bool Carretilha::calibrado() const {
    return calibrado_;
}

} // namespace pesca