// include/pesca/carretilha.hpp
#ifndef PESCA_CARRETILHA_HPP
#define PESCA_CARRETILHA_HPP

#include <string>

#include "pesca/calibravel.hpp"
#include "pesca/contador_instancias.hpp"
#include "pesca/equipamento_pesca.hpp"

namespace pesca {

class Carretilha final : public EquipamentoPesca,
                         public Calibravel,
                         public ContadorInstancias<Carretilha> {
public:
    Carretilha(std::string modelo, double peso_gramas, int rolamentos);
    ~Carretilha() override = default;

    [[nodiscard]] std::string categoria() const override;
    [[nodiscard]] std::string detalhes_tecnicos() const override;

    void calibrar_freio(double carga_kg) override;
    [[nodiscard]] double carga_freio_kg() const override;
    [[nodiscard]] bool calibrado() const override;

private:
    int rolamentos_;
    double carga_freio_kg_ = 0.0;
    bool calibrado_ = false;
};

} // namespace pesca

#endif // PESCA_CARRETILHA_HPP