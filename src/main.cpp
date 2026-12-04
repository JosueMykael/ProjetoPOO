#include <iostream>
#include <memory>
#include <variant>

#include "pesca/carretilha.hpp"
#include "pesca/compartimento.hpp"
#include "pesca/contrato.hpp"
#include "pesca/erros_pesca.hpp"
#include "pesca/isca_artificial.hpp"
#include "pesca/registro_captura.hpp"
#include "pesca/vara_pesca.hpp"

int main() {
    {
        pesca::CaixaPesca caixa;
        
        auto carretilha = std::make_unique<pesca::Carretilha>("Shimano Curado DC", 220.0, 7);
        carretilha->calibrar_freio(5.5);

        caixa += std::move(carretilha);
        caixa += std::make_unique<pesca::VaraPesca>("Marine Sports Lubina", 135.0, 1.98, "Rapida");
        caixa += std::make_unique<pesca::IscaArtificial>("Rapala X-Rap 10", 13.0, 1.8, "Meia-agua");

        std::cout << "=== 1. o acervo polimorfico ===\n";
        for (const auto& item : caixa) {
            std::cout << item->etiqueta_tecnica() << '\n';
        }

        std::cout << "=== 2. os operadores ===\n";
        caixa += std::make_unique<pesca::IscaArtificial>("Zara Spook", 18.5, 0.0, "Superficie");
        std::cout << "Itens na caixa apos +=: " << caixa.size()
                  << " (peso total: " << caixa.peso_total() << " g)\n";
        std::cout << "Ultimo item via operator<<: " << caixa[caixa.size() - 1] << '\n';

        const int total_vivos = pesca::Carretilha::vivos +
                                pesca::VaraPesca::vivos +
                                pesca::IscaArtificial::vivos;
        const int total_criados = pesca::Carretilha::criados +
                                  pesca::VaraPesca::criados +
                                  pesca::IscaArtificial::criados;

        std::cout << "=== 3. os contadores ===\n";
        std::cout << "dentro do escopo:\n";
        std::cout << "vivos=" << total_vivos << " criados=" << total_criados << '\n';

        std::cout << "=== 4. os templates ===\n";
        // Segunda instanciacao distinta de Compartimento<T> (T = double) (T1 + T3)
        pesca::RegistroPesagens pesagens_peixes;
        pesagens_peixes += 2.4;
        pesagens_peixes += 4.1;
        pesagens_peixes += 1.8;

        std::cout << "Compartimento<unique_ptr<EquipamentoPesca>>: " << caixa.size()
                  << " itens, peso=" << caixa.peso_total() << " g\n";
        std::cout << "Compartimento<double>: " << pesagens_peixes.size()
                  << " capturas, peso=" << pesagens_peixes.peso_total() << " kg\n";
        std::cout << "Contadores CRTP separados -> "
                  << "Carretilha(vivos=" << pesca::Carretilha::vivos << ", criados=" << pesca::Carretilha::criados << "), "
                  << "VaraPesca(vivos=" << pesca::VaraPesca::vivos << ", criados=" << pesca::VaraPesca::criados << "), "
                  << "IscaArtificial(vivos=" << pesca::IscaArtificial::vivos << ", criados=" << pesca::IscaArtificial::criados << ")\n";

        std::cout << "=== 5. os erros ===\n";
        // E3: variant com 1 entrada valida e 3 recusadas
        const auto valida = pesca::interpretar_captura("Robalo Flecha", 3.6, 52.0);
        if (const auto* cap = std::get_if<pesca::RegistroCaptura>(&valida)) {
            std::cout << "Entrada boa: " << cap->especie << " (" << cap->peso_kg << " kg, "
                      << cap->comprimento_cm << " cm)\n";
        }

        const auto recusa1 = pesca::interpretar_captura("", 2.0, 35.0);
        if (const auto* m = std::get_if<pesca::MotivoRecusaCaptura>(&recusa1)) {
            std::cout << "Recusa 1: " << pesca::descrever(*m) << '\n';
        }

        const auto recusa2 = pesca::interpretar_captura("Dourado", -1.5, 40.0);
        if (const auto* m = std::get_if<pesca::MotivoRecusaCaptura>(&recusa2)) {
            std::cout << "Recusa 2: " << pesca::descrever(*m) << '\n';
        }

        const auto recusa3 = pesca::interpretar_captura("Pirarucu", 62.0, 140.0);
        if (const auto* m = std::get_if<pesca::MotivoRecusaCaptura>(&recusa3)) {
            std::cout << "Recusa 3: " << pesca::descrever(*m) << '\n';
        }

        // E2: optional retornando nullopt quando nao encontra
        const auto busca = caixa.buscar_indice_por_modelo("Molinete Inexistente");
        std::cout << "Busca optional ('Molinete Inexistente'): "
                  << (busca.has_value() ? "encontrado" : "nullopt (nao encontrado)") << '\n';

        // E4: par de promessas com a MESMA entrada ruim (abaixo da medida minima)
        std::cout << "Par de promessas para ('Tucunare', 1.2 kg, 18.0 cm):\n";
        const auto resposta_variant = pesca::interpretar_captura("Tucunare", 1.2, 18.0);
        if (const auto* m = std::get_if<pesca::MotivoRecusaCaptura>(&resposta_variant)) {
            std::cout << "  interpretar_captura -> respondeu motivo: " << pesca::descrever(*m) << '\n';
        }

        try {
            const auto captura_exigida = pesca::exigir_captura("Tucunare", 1.2, 18.0);
            std::cout << captura_exigida.especie << '\n';
        } catch (const pesca::ErroRegistroInvalido& e) {
            std::cout << "  exigir_captura -> lancou excecao: " << e.what()
                      << " [informado=" << e.valor_informado()
                      << ", referencia=" << e.limite_referencia() << "]\n";
        }
    }

    const int vivos_finais = pesca::Carretilha::vivos +
                             pesca::VaraPesca::vivos +
                             pesca::IscaArtificial::vivos;

    std::cout << "depois do escopo:\n";
    std::cout << "vivos=" << vivos_finais << '\n';

    return 0;
}