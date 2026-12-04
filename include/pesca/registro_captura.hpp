// include/pesca/registro_captura.hpp
#ifndef PESCA_REGISTRO_CAPTURA_HPP
#define PESCA_REGISTRO_CAPTURA_HPP

#include <string>
#include <string_view>
#include <variant>

namespace pesca {

// Motivos tipados de recusa no dominio (E3)
enum class MotivoRecusaCaptura {
    EspecieVazia,
    PesoNaoPositivo,
    PesoExcedeLimiteRegulamento,
    ComprimentoAbaixoMedidaMinima
};

// Funcao livre com switch cobrindo todos os valores e retornando string_view literal (E3)
[[nodiscard]] constexpr std::string_view descrever(MotivoRecusaCaptura motivo) noexcept {
    switch (motivo) {
        case MotivoRecusaCaptura::EspecieVazia:
            return "Especie do peixe nao foi informada";
        case MotivoRecusaCaptura::PesoNaoPositivo:
            return "Peso da captura deve ser maior que zero";
        case MotivoRecusaCaptura::PesoExcedeLimiteRegulamento:
            return "Peso excede o teto maximo de 50.0 kg do regulamento";
        case MotivoRecusaCaptura::ComprimentoAbaixoMedidaMinima:
            return "Comprimento abaixo da medida minima permitida (25.0 cm)";
    }
    return "Motivo desconhecido";
}

struct RegistroCaptura {
    std::string especie;
    double peso_kg;
    double comprimento_cm;
};

// O par de promessas (E4):
// 1. Promete RESPONDER se a entrada serve ou qual foi o motivo da recusa (E3 + E4)
[[nodiscard]] std::variant<RegistroCaptura, MotivoRecusaCaptura> interpretar_captura(
    std::string_view especie,
    double peso_kg,
    double comprimento_cm);

// 2. Promete DEVOLVER um RegistroCaptura valido ou lancar excecao (E4)
[[nodiscard]] RegistroCaptura exigir_captura(
    std::string_view especie,
    double peso_kg,
    double comprimento_cm);

} // namespace pesca

#endif // PESCA_REGISTRO_CAPTURA_HPP