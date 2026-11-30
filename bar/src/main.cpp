#include <iostream>
#include <memory>

#include "bar/bebida.hpp"
#include "bar/contrato.hpp"
#include "bar/destilado.hpp"
#include "bar/estoque.hpp"
#include "bar/petisco.hpp"

using namespace bar;

namespace {
int vivos_total() { return Bebida::vivos() + Destilado::vivos() + Petisco::vivos(); }
int criados_total() { return Bebida::criados() + Destilado::criados() + Petisco::criados(); }
}  // namespace

int main() {
    {
        Estoque acervo;
        acervo += std::make_unique<Bebida>("Cerveja long neck", 48, 355, 900);
        acervo += std::make_unique<Destilado>("Whisky", 6, 1000, 12000);
        acervo += std::make_unique<Petisco>("Porcao de batata", 10, 1, 2500);

        std::cout << "=== 1. o acervo polimorfico ===\n";
        for (const auto& produto : acervo) {
            std::cout << "  " << produto->rotulo() << '\n';
        }

        std::cout << "\n=== 2. os operadores ===\n";
        std::cout << "  itens antes: " << acervo.size() << '\n';
        acervo += std::make_unique<Petisco>("Coxinha", 20, 4, 800);
        std::cout << "  itens depois de +=: " << acervo.size() << '\n';
        for (const auto& produto : acervo) {
            std::cout << "  " << *produto << '\n';
        }
        std::cout << "  valor total em estoque: R$ " << acervo.valor_total_centavos() / 100 << '\n';

        std::cout << "\n=== 3. os contadores ===\n";
        std::cout << "  dentro do escopo: vivos=" << vivos_total() << " criados=" << criados_total()
                  << '\n';
    }
    std::cout << "  depois do escopo: vivos=" << vivos_total() << " criados=" << criados_total()
              << '\n';
    std::cout << "vivos=" << vivos_total() << '\n';
    return 0;
}
