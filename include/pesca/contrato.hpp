#ifndef PESCA_CONTRATO_HPP
#define PESCA_CONTRATO_HPP

#include <memory>
#include <type_traits>
#include <vector>

#include "pesca/calibravel.hpp"
#include "pesca/carretilha.hpp"
#include "pesca/compartimento.hpp"
#include "pesca/equipamento_pesca.hpp"
#include "pesca/isca_artificial.hpp"
#include "pesca/vara_pesca.hpp"

// (a) A base e abstrata (R5)
static_assert(std::is_abstract_v<pesca::EquipamentoPesca>,
              "R5: EquipamentoPesca deve ser uma classe base abstrata");

// (b) A base tem destrutor virtual (R5)
static_assert(std::has_virtual_destructor_v<pesca::EquipamentoPesca>,
              "R5: EquipamentoPesca deve ter destrutor virtual");

// (c) A base nao e copiavel (R5)
static_assert(!std::is_copy_constructible_v<pesca::EquipamentoPesca>,
              "R5: EquipamentoPesca nao pode ter construtor de copia");
static_assert(!std::is_copy_assignable_v<pesca::EquipamentoPesca>,
              "R5: EquipamentoPesca nao pode ter operador de atribuicao por copia");

// (d) A interface pura nao tem dado algum (R6)
static_assert(std::is_abstract_v<pesca::Calibravel> &&
                  std::has_virtual_destructor_v<pesca::Calibravel>,
              "R6: Calibravel deve ser abstrata com destrutor virtual");
static_assert(sizeof(pesca::Calibravel) == sizeof(void*),
              "R6: Interface pura Calibravel nao pode conter dados alem do vptr");

// (e) As concretas nao sao abstratas e sao final (R7)
static_assert(!std::is_abstract_v<pesca::Carretilha> && std::is_final_v<pesca::Carretilha>,
              "R7: Carretilha deve ser concreta e final");
static_assert(!std::is_abstract_v<pesca::VaraPesca> && std::is_final_v<pesca::VaraPesca>,
              "R7: VaraPesca deve ser concreta e final");
static_assert(!std::is_abstract_v<pesca::IscaArtificial> && std::is_final_v<pesca::IscaArtificial>,
              "R7: IscaArtificial deve ser concreta e final");

// (f) As concretas convertem para a base (heranca publica) (R7)
static_assert(std::is_convertible_v<pesca::Carretilha*, pesca::EquipamentoPesca*>,
              "R7: Carretilha deve converter para EquipamentoPesca*");
static_assert(std::is_convertible_v<pesca::VaraPesca*, pesca::EquipamentoPesca*>,
              "R7: VaraPesca deve converter para EquipamentoPesca*");
static_assert(std::is_convertible_v<pesca::IscaArtificial*, pesca::EquipamentoPesca*>,
              "R7: IscaArtificial deve converter para EquipamentoPesca*");

// (g) A classe de heranca multipla deriva das duas bases (R8)
static_assert(std::is_base_of_v<pesca::EquipamentoPesca, pesca::Carretilha>,
              "R8: Carretilha deve derivar de EquipamentoPesca");
static_assert(std::is_base_of_v<pesca::Calibravel, pesca::Carretilha>,
              "R8: Carretilha deve derivar de Calibravel");

// (h) A classe de R9 deriva do conteiner, mas nao converte para ele (R9)
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<pesca::EquipamentoPesca>>, pesca::CaixaPesca>,
              "R9: CaixaPesca deve derivar do conteiner std::vector");
static_assert(!std::is_convertible_v<pesca::CaixaPesca*, std::vector<std::unique_ptr<pesca::EquipamentoPesca>>*>,
              "R9: CaixaPesca usa heranca privada e nao pode converter para o conteiner base");

// (i) Duas instanciacoes do template Compartimento<T> sao tipos distintos sem parentesco (T1)
static_assert(!std::is_same_v<pesca::CaixaPesca, pesca::RegistroPesagens>,
              "T1: CaixaPesca e RegistroPesagens devem ser tipos distintos");
static_assert(!std::is_convertible_v<pesca::CaixaPesca*, pesca::RegistroPesagens*>,
              "T1: Instanciacoes distintas de Compartimento<T> nao convertem entre si");

#endif // PESCA_CONTRATO_HPP