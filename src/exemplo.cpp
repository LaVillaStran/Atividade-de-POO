#include "exemplo.hpp"

#include <memory>

#include "bebida.hpp"
#include "destilado.hpp"
#include "petisco.hpp"

namespace bar {

void carregar_exemplo(Estoque& estoque) {
    estoque += std::make_unique<Bebida>("Cerveja long neck", 48, 355, 900);
    estoque += std::make_unique<Destilado>("Whisky", 6, 1000, 12000);
    estoque += std::make_unique<Petisco>("Porcao de batata", 10, 1, 2500);
    estoque.fechar_deposito(9);
}

}  // namespace bar
