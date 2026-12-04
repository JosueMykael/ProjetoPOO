// include/pesca/vara_pesca.hpp
#ifndef PESCA_VARA_PESCA_HPP
#define PESCA_VARA_PESCA_HPP

#include <string>

#include "pesca/contador_instancias.hpp"
#include "pesca/equipamento_pesca.hpp"

namespace pesca {

class VaraPesca final : public EquipamentoPesca,
                        public ContadorInstancias<VaraPesca> {
public:
    VaraPesca(std::string modelo, double peso_gramas, double comprimento_m, std::string acao);
    ~VaraPesca() override = default;

    [[nodiscard]] std::string categoria() const override;
    [[nodiscard]] std::string detalhes_tecnicos() const override;

private:
    double comprimento_m_;
    std::string acao_;
};

} // namespace pesca

#endif // PESCA_VARA_PESCA_HPP