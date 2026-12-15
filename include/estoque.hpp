#pragma once
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <variant>

#include "colecao.hpp"
#include "erros.hpp"
#include "produto.hpp"

namespace bar {

struct BaixaAprovada {
    int codigo;
    int quantidade;
    int saldo_restante;
};

using ResultadoBaixa = std::variant<BaixaAprovada, MotivoRecusa>;
std::string descrever(const BaixaAprovada& baixa);

// O vector continua sendo uma base privada, agora atraves do template proprio.
class Estoque : private Colecao<Produto> {
    using Base = Colecao<Produto>;

public:
    using Base::const_iterator;
    using Base::empty;
    using Base::size;

    Base::const_iterator begin() const noexcept { return Base::begin(); }
    Base::const_iterator end() const noexcept { return Base::end(); }
    const Colecao<Produto>& itens() const noexcept { return *this; }

    // R12: operador membro. Altera o objeto da esquerda e devolve referencia a ele.
    Estoque& operator+=(std::unique_ptr<Produto> produto);

    int valor_total_centavos() const;
    void fechar_deposito(int numero);
    std::optional<int> quantidade_de(int codigo) const;
    ResultadoBaixa interpretar_baixa(int codigo, int quantidade, int deposito) const;
    BaixaAprovada exigir_baixa(int codigo, int quantidade, int deposito) const;

private:
    const Produto* localizar(int codigo) const;
    std::set<int> depositos_fechados_;
};

}  // namespace bar
