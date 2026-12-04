// src/registro_captura.cpp
#include "pesca/registro_captura.hpp"

#include "pesca/erros_pesca.hpp"

namespace pesca {

namespace {
constexpr double kPesoMaximoKg = 50.0;
constexpr double kComprimentoMinimoCm = 25.0;
} // namespace

std::variant<RegistroCaptura, MotivoRecusaCaptura> interpretar_captura(
    std::string_view especie,
    double peso_kg,
    double comprimento_cm) {
    if (especie.empty()) {
        return MotivoRecusaCaptura::EspecieVazia;
    }
    if (peso_kg <= 0.0) {
        return MotivoRecusaCaptura::PesoNaoPositivo;
    }
    if (peso_kg > kPesoMaximoKg) {
        return MotivoRecusaCaptura::PesoExcedeLimiteRegulamento;
    }
    if (comprimento_cm < kComprimentoMinimoCm) {
        return MotivoRecusaCaptura::ComprimentoAbaixoMedidaMinima;
    }
    return RegistroCaptura{std::string(especie), peso_kg, comprimento_cm};
}

RegistroCaptura exigir_captura(
    std::string_view especie,
    double peso_kg,
    double comprimento_cm) {
    auto resultado = interpretar_captura(especie, peso_kg, comprimento_cm);
    if (const auto* motivo = std::get_if<MotivoRecusaCaptura>(&resultado)) {
        switch (*motivo) {
            case MotivoRecusaCaptura::EspecieVazia:
                throw ErroRegistroInvalido("Captura recusada: especie vazia", 0.0, 1.0);
            case MotivoRecusaCaptura::PesoNaoPositivo:
                throw ErroRegistroInvalido("Captura recusada: peso nao positivo", peso_kg, 0.01);
            case MotivoRecusaCaptura::PesoExcedeLimiteRegulamento:
                throw ErroRegistroInvalido("Captura recusada: peso acima do regulamento", peso_kg, kPesoMaximoKg);
            case MotivoRecusaCaptura::ComprimentoAbaixoMedidaMinima:
                throw ErroRegistroInvalido("Captura recusada: peixe abaixo da medida minima", comprimento_cm, kComprimentoMinimoCm);
        }
    }
    return std::get<RegistroCaptura>(std::move(resultado));
}

} // namespace pesca