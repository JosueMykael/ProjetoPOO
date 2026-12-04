// src/erros_pesca.cpp
#include "pesca/erros_pesca.hpp"

#include <string>

namespace pesca {

ErroRegistroInvalido::ErroRegistroInvalido(const char* mensagem,
                                           double valor_informado,
                                           double limite_referencia)
    : ErroPesca(std::string(mensagem) + " (informado=" + std::to_string(valor_informado) +
                ", referencia=" + std::to_string(limite_referencia) + ")"),
      valor_informado_(valor_informado),
      limite_referencia_(limite_referencia) {}

ErroItemIndisponivel::ErroItemIndisponivel(std::size_t indice_solicitado, std::size_t total_itens)
    : ErroPesca("Indice indisponivel no compartimento: " + std::to_string(indice_solicitado) +
                " de " + std::to_string(total_itens)),
      indice_solicitado_(indice_solicitado),
      total_itens_(total_itens) {}

} // namespace pesca