#include "bar/estoque.hpp"

#include <utility>

namespace bar {

Estoque& Estoque::operator+=(std::unique_ptr<Produto> produto) {
    if (produto) {
        push_back(std::move(produto));
    }
    return *this;
}

int Estoque::valor_total_centavos() const {
    int total = 0;
    for (const auto& produto : *this) {
        total += produto->preco_venda_centavos() * produto->quantidade();
    }
    return total;
}

}  // namespace bar
