#pragma once
#include <memory>
#include <vector>

#include "bar/produto.hpp"

namespace bar {

// R9: o estoque e FEITO COM um vector, nao E um vector (heranca privada).
// Reexposto: empty, size, const_iterator, begin/end somente-leitura.
// NAO reexposto: push_back, insert, erase, clear, operator[] nao-const...
class Estoque : private std::vector<std::unique_ptr<Produto>> {
    using Base = std::vector<std::unique_ptr<Produto>>;

public:
    using Base::const_iterator;
    using Base::empty;
    using Base::size;

    Base::const_iterator begin() const noexcept { return Base::cbegin(); }
    Base::const_iterator end() const noexcept { return Base::cend(); }

    // R12: operador membro. Altera o objeto da esquerda e devolve referencia a ele.
    Estoque& operator+=(std::unique_ptr<Produto> produto);

    int valor_total_centavos() const;
};

}  // namespace bar
