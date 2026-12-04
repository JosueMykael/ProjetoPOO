#### `README.md` (atualizado para `v2.0`)
```markdown
# Sistema de Gestão de Equipamentos de Pesca (`pesca`) — v2.0

Este projeto modela o gerenciamento da tralha, das pesagens e dos registros de captura de uma expedição de pesca esportiva em C++17. Na Unidade II, o sistema estabeleceu a hierarquia polimórfica de equipamentos (`Carretilha`, `VaraPesca` e `IscaArtificial`), posse exclusiva via `std::unique_ptr` e contratos estáticos de herança.

Na Unidade III (`v2.0`), a coleção foi generalizada no template de classe `Compartimento<T>` com restrições de domínio (`static_assert`), despacho em tempo de compilação (`if constexpr`) e contadores de instâncias via CRTP (`ContadorInstancias<T>`). O tratamento de erros passou a declarar falhas diretamente nos tipos por meio de exceções semânticas (`ErroPesca`), `std::optional` para buscas e `std::variant<RegistroCaptura, MotivoRecusaCaptura>` no par de promessas.

## Como compilar e executar

```bash
# Compilar o projeto
make

# Compilar e executar a demonstração
make roda

# Executar o portão de verificação (-Werror + conferência de vivos=0)
make verifica

# Limpar arquivos de compilação
make limpa

---

### 3. Como produzir as 3 quebras (V1) e fazer o Commit Único (`v2.0`)

Para preencher os 3 blocos da seção `## O que o compilador disse` no `DECISAO.md`[cite: 12] antes de commitar:

1. **Quebra 1:** Adicione temporariamente `pesca::Compartimento<pesca::EquipamentoPesca*> teste_quebra;` no `src/main.cpp`, rode `make`, copie a saída do erro para o `DECISAO.md` e remova a linha[cite: 12, 13].
2. **Quebra 2:** Em `include/pesca/compartimento.hpp`, troque temporariamente `if constexpr` por `if` em `peso_total()`, rode `make`, copie os erros para o `DECISAO.md` e volte para `if constexpr`[cite: 12, 13].
3. **Quebra 3:** Em `include/pesca/registro_captura.hpp`, adicione temporariamente `, LocalProibido` no `enum class MotivoRecusaCaptura` sem adicionar `case` no `switch` de `descrever()`, rode `make`, copie o aviso `[-Wswitch]` para o `DECISAO.md` e remova `, LocalProibido`[cite: 12, 13].

Por fim, rode o portão limpo e registre o **único commit** com a tag `v2.0`[cite: 8, 13, 15]:

```bash
make limpa && make verifica
git add .
git commit -m "Implementa templates, CRTP e tratamento tipado de erros da Unidade III"
git tag v2.0
git push origin main --tags