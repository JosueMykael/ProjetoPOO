#include "pesca/isca_artificial.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace pesca {

IscaArtificial::IscaArtificial(std::string modelo, double peso_gramas, double profundidade_m, std::string trabalho)
    : EquipamentoPesca(std::move(modelo), peso_gramas),
      profundidade_m_(profundidade_m),
      trabalho_(std::move(trabalho)) {
    ++vivos;
    ++criados;
}

IscaArtificial::~IscaArtificial() {
    --vivos;
}

std::string IscaArtificial::categoria() const {
    return "ISCA ARTIFICIAL";
}

std::string IscaArtificial::detalhes_tecnicos() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << profundidade_m_
        << " m, trabalho " << trabalho_;
    return oss.str();
}

} // namespace pesca