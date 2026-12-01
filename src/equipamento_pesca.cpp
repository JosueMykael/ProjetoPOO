#include "pesca/equipamento_pesca.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace pesca {

EquipamentoPesca::EquipamentoPesca(std::string modelo, double peso_gramas)
    : modelo_(std::move(modelo)), peso_gramas_(peso_gramas) {}

std::string EquipamentoPesca::etiqueta_tecnica() const {
    std::ostringstream oss;
    oss << '[' << categoria() << "] " << modelo_ << " ("
        << std::fixed << std::setprecision(1) << peso_gramas_ << " g) | "
        << detalhes_tecnicos();
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const EquipamentoPesca& equipamento) {
    return os << equipamento.etiqueta_tecnica();
}

} // namespace pesca