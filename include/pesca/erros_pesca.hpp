// include/pesca/erros_pesca.hpp
#ifndef PESCA_ERROS_PESCA_HPP
#define PESCA_ERROS_PESCA_HPP

#include <cstddef>
#include <stdexcept>

namespace pesca {

// Raiz das excecoes do dominio derivando de std::runtime_error (E1)
class ErroPesca : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Folha de conteudo: dado existe, mas viola regra de dominio (sem membro std::string) (E1)
class ErroRegistroInvalido : public ErroPesca {
public:
    ErroRegistroInvalido(const char* mensagem, double valor_informado, double limite_referencia);

    [[nodiscard]] double valor_informado() const noexcept { return valor_informado_; }
    [[nodiscard]] double limite_referencia() const noexcept { return limite_referencia_; }

private:
    double valor_informado_;
    double limite_referencia_;
};

// Folha de acesso/indisponibilidade: indice ou item inacessivel (sem membro std::string) (E1)
class ErroItemIndisponivel : public ErroPesca {
public:
    ErroItemIndisponivel(std::size_t indice_solicitado, std::size_t total_itens);

    [[nodiscard]] std::size_t indice_solicitado() const noexcept { return indice_solicitado_; }
    [[nodiscard]] std::size_t total_itens() const noexcept { return total_itens_; }

private:
    std::size_t indice_solicitado_;
    std::size_t total_itens_;
};

} // namespace pesca

#endif // PESCA_ERROS_PESCA_HPP