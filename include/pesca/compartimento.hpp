#ifndef PESCA_COMPARTIMENTO_HPP
#define PESCA_COMPARTIMENTO_HPP

#include <cstddef>
#include <memory>
#include <optional>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "pesca/equipamento_pesca.hpp"
#include "pesca/erros_pesca.hpp"

namespace pesca {

// Template de classe do dominio com heranca privada (T1)
template <typename T>
class Compartimento : private std::vector<T> {
    // Restricoes na definicao do template com razao de dominio (T2)
    static_assert(!std::is_pointer_v<T>,
                  "T2: Compartimento nao aceita ponteiros brutos (T*); use valores ou std::unique_ptr para posse segura");
    static_assert(!std::is_reference_v<T>,
                  "T2: Compartimento nao pode armazenar referencias (T&), pois precisa deter seus proprios elementos");

private:
    using BaseVec = std::vector<T>;

public:
    Compartimento() = default;

    using BaseVec::begin;
    using BaseVec::cbegin;
    using BaseVec::cend;
    using BaseVec::empty;
    using BaseVec::end;
    using BaseVec::size;

    Compartimento& operator+=(T item) {
        if (std::is_same_v<T, std::unique_ptr<EquipamentoPesca>>) {
            if (item) {
                this->push_back(std::move(item));
            }
        } else {
            this->push_back(std::move(item));
        }
        return *this;
    }

    [[nodiscard]] decltype(auto) operator[](std::size_t indice) const {
        if (indice >= this->size()) {
            throw ErroItemIndisponivel(indice, this->size());
        }
        if (std::is_same_v<T, std::unique_ptr<EquipamentoPesca>>) {
            return *BaseVec::operator[](indice);
        } else {
            return BaseVec::operator[](indice);
        }
    }

    // Decisao em tempo de compilacao conforme T: um ramo nao compila para o outro T (T3)
    [[nodiscard]] double peso_total() const noexcept {
        double total = 0.0;
        for (const auto& item : *this) {
            if (std::is_same_v<T, std::unique_ptr<EquipamentoPesca>>) {
                total += item->peso_gramas();
            } else {
                total += item;
            }
        }
        return total;
    }

    // Busca que pode nao encontrar: ausencia e resposta via std::optional (E2)
    [[nodiscard]] std::optional<std::size_t> buscar_indice_por_modelo(
        [[maybe_unused]] std::string_view modelo) const noexcept {
        if (std::is_same_v<T, std::unique_ptr<EquipamentoPesca>>) {
            for (std::size_t i = 0; i < this->size(); ++i) {
                if (BaseVec::operator[](i)->modelo() == modelo) {
                    return i;
                }
            }
        }
        return std::nullopt;
    }
};

// Apelidos do dominio mantendo os casos comuns curtos (T1)
using CaixaPesca = Compartimento<std::unique_ptr<EquipamentoPesca>>;
using RegistroPesagens = Compartimento<double>;

} // namespace pesca

#endif // PESCA_COMPARTIMENTO_HPP