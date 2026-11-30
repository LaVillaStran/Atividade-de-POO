#include "bar/produto.hpp"

#include <ostream>
#include <utility>

namespace bar {

namespace {
std::string formatar_reais(int centavos) {
    const int reais = centavos / 100;
    const int resto = centavos % 100;
    return "R$ " + std::to_string(reais) + "," + (resto < 10 ? "0" : "") + std::to_string(resto);
}
}  // namespace

Produto::Produto(std::string nome, int quantidade)
    : nome_(std::move(nome)), quantidade_(quantidade) {}

std::string Produto::rotulo() const {
    return nome_ + " [" + detalhe() + "] " + formatar_reais(preco_venda_centavos()) +
           " | em estoque: " + std::to_string(quantidade_);
}

std::ostream& operator<<(std::ostream& os, const Produto& produto) {
    return os << produto.rotulo();
}

}  // namespace bar
