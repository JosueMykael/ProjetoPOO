#include "pesca/vara_pesca.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace pesca {

VaraPesca::VaraPesca(std::string modelo, double peso_gramas, double comprimento_m, std::string acao)
    : EquipamentoPesca(std::move(modelo), peso_gramas),
      comprimento_m_(comprimento_m),
      acao_(std::move(acao)) {
    ++vivos;
    ++criados;
}

VaraPesca::~VaraPesca() {
    --vivos;
}

std::string VaraPesca::categoria() const {
    return "VARA";
}

std::string VaraPesca::detalhes_tecnicos() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << comprimento_m_
        << " m, acao " << acao_;
    return oss.str();
}

} // namespace pesca