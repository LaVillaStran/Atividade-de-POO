#pragma once
// R14: somente static_assert. Se alguma afirmacao falhar, o projeto nao compila.
#include <memory>
#include <type_traits>
#include <vector>

#include "bar/estoque.hpp"
#include "bar/perecivel.hpp"
#include "bar/petisco.hpp"
#include "bar/produto.hpp"

namespace bar {

using Conteiner = std::vector<std::unique_ptr<Produto>>;

// (a) R5
static_assert(std::is_abstract_v<Produto>,
              "Produto deve ser abstrata (funcoes puramente virtuais)");
// (b) R5
static_assert(std::has_virtual_destructor_v<Produto>,
              "Produto deve ter destrutor virtual");
// (c) R5
static_assert(!std::is_copy_constructible_v<Produto> && !std::is_copy_assignable_v<Produto>,
              "Produto nao pode ser copiada por valor (copia e atribuicao deletadas)");
// (d) R6
static_assert(std::is_abstract_v<Perecivel> && sizeof(Perecivel) == sizeof(void*),
              "Perecivel deve ser interface pura: so o ponteiro da vtable, nenhum dado");
// (e) R7
static_assert(!std::is_abstract_v<Petisco> && std::is_final_v<Petisco>,
              "Petisco deve ser concreta (nao abstrata) e final");
// (f) R7
static_assert(std::is_convertible_v<Petisco*, Produto*>,
              "Petisco deve converter para Produto: heranca publica");
// (g) R8 - uma afirmacao por base
static_assert(std::is_base_of_v<Produto, Petisco>,
              "Petisco deve derivar de Produto");
static_assert(std::is_base_of_v<Perecivel, Petisco>,
              "Petisco deve derivar de Perecivel");
// (h) R9 - sinais opostos: deriva, mas nao converte
static_assert(std::is_base_of_v<Conteiner, Estoque>,
              "Estoque deve derivar do vector (derivacao)");
static_assert(!std::is_convertible_v<Estoque*, Conteiner*>,
              "Estoque NAO deve converter para o vector: heranca privada, nao substituicao");

}  // namespace bar
