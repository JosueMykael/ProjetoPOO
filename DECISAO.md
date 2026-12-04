## Unidade III

### 5. Por que a sua classe virou um template?
Sem o template `Compartimento<T>`, seria necessário duplicar a estrutura encapsulada de armazenamento e controle de acesso para criar `RegistroPesagens` (pesos em `double` dos peixes capturados) ao lado de `CaixaPesca` (`std::unique_ptr<EquipamentoPesca>`). O comportamento de coleção restrita do domínio é o mesmo, mudando apenas o tipo armazenado.

### 6. Qual a razão de domínio de cada restrição?
* **`!std::is_pointer_v<T>`:** Um compartimento da tralha detém a posse de seus registros ou equipamentos; aceitar ponteiros brutos (`EquipamentoPesca*`) permitiria armazenar endereços sem dono claro, causando vazamentos ou ponteiros pendentes durante a expedição.
* **`!std::is_reference_v<T>`:** Cada compartimento guarda seus próprios elementos internamente; armazenar referências (`T&`) vincularia o ciclo de vida da caixa a variáveis externas que podem deixar de existir antes do fim da pescaria.

### 7. Por que cada operação de erro tem a forma que tem?
* **`std::optional<std::size_t>` (`buscar_indice_por_modelo`):** Procurar um equipamento pelo modelo na caixa e não encontrá-lo é um resultado normal da consulta, e quem chama segue o fluxo normalmente sem precisar tratar falha.
* **`std::variant<RegistroCaptura, MotivoRecusaCaptura>` (`interpretar_captura`):** Ao registrar uma pesca na triagem, o sistema precisa saber exatamente qual regra ambiental ou de medição foi violada (espécie vazia, peso inválido, teto excedido ou tamanho abaixo do mínimo) para orientar o pescador.
* **Exceção (`ErroRegistroInvalido` em `exigir_captura` e `ErroItemIndisponivel` em `operator[]`):** Quando o chamador exige um registro já validado ou acessa um índice fora dos limites do compartimento, não há valor válido a devolver nem caminho alternativo local, exigindo o desenrolar da pilha até um tratador.

### 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?
`ContadorInstancias<T>` não é uma abstração polimórfica do domínio para ser manipulada por ponteiro base (`ContadorInstancias<T>*`), portanto não precisa pagar o custo de tabela virtual (`vptr`) nem destrutor virtual. Os construtores e o destrutor são `protected` para impedir que código externo instancie um contador solto fora de uma classe concreta do domínio (`Carretilha`, `VaraPesca` ou `IscaArtificial`).

## O que o compilador disse

### Quebra 1 — Instanciar `Compartimento<T>` com `T` proibido (`pesca::Compartimento<pesca::EquipamentoPesca*>`)
* **Regra violada:** Primeiro `static_assert` (`!std::is_pointer_v<T>`).
* **Saída real do terminal:**
```text
[COLE AQUI A MENSAGEM REAL DO G++ AO INSTANCIAR Compartimento<EquipamentoPesca*>]