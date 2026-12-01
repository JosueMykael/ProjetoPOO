#ifndef PESCA_ISCA_ARTIFICIAL_HPP
#define PESCA_ISCA_ARTIFICIAL_HPP

#include <string>

#include "pesca/equipamento_pesca.hpp"

namespace pesca {

class IscaArtificial final : public EquipamentoPesca {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

    IscaArtificial(std::string modelo, double peso_gramas, double profundidade_m, std::string trabalho);
    ~IscaArtificial() override;

    [[nodiscard]] std::string categoria() const override;
    [[nodiscard]] std::string detalhes_tecnicos() const override;

private:
    double profundidade_m_;
    std::string trabalho_;
};

} // namespace pesca

#endif // PESCA_ISCA_ARTIFICIAL_HPP