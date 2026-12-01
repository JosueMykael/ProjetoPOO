#ifndef PESCA_EQUIPAMENTO_PESCA_HPP
#define PESCA_EQUIPAMENTO_PESCA_HPP

#include <ostream>
#include <string>

namespace pesca {

class EquipamentoPesca {
public:
    EquipamentoPesca(std::string modelo, double peso_gramas);
    virtual ~EquipamentoPesca() = default;

    EquipamentoPesca(const EquipamentoPesca&) = delete;
    EquipamentoPesca& operator=(const EquipamentoPesca&) = delete;

    [[nodiscard]] const std::string& modelo() const noexcept { return modelo_; }
    [[nodiscard]] double peso_gramas() const noexcept { return peso_gramas_; }

    // Metodo nao-virtual que monta a moldura usando as puramente virtuais (R11)
    [[nodiscard]] std::string etiqueta_tecnica() const;

    // Operacoes puramente virtuais que nao fazem sentido na base abstrata (R5)
    [[nodiscard]] virtual std::string categoria() const = 0;
    [[nodiscard]] virtual std::string detalhes_tecnicos() const = 0;

private:
    std::string modelo_;
    double peso_gramas_;
};

// Operador livre de saida (R12)
std::ostream& operator<<(std::ostream& os, const EquipamentoPesca& equipamento);

} // namespace pesca

#endif // PESCA_EQUIPAMENTO_PESCA_HPP