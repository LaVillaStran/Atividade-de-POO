#include "estoque.hpp"

#include <utility>

namespace bar {

Estoque& Estoque::operator+=(std::unique_ptr<Produto> produto) {
    if (produto) {
        inserir(std::move(produto));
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

void Estoque::fechar_deposito(int numero) { depositos_fechados_.insert(numero); }

const Produto* Estoque::localizar(int codigo) const {
    if (codigo <= 0 || static_cast<std::size_t>(codigo) > size()) return nullptr;
    auto item = begin();
    for (int atual = 1; atual < codigo; ++atual) ++item;
    return item->get();
}

std::optional<int> Estoque::quantidade_de(int codigo) const {
    const Produto* produto = localizar(codigo);
    if (produto == nullptr) return std::nullopt;
    return produto->quantidade();
}

ResultadoBaixa Estoque::interpretar_baixa(int codigo, int quantidade, int deposito) const {
    if (quantidade <= 0) return MotivoRecusa::quantidade_invalida;
    if (depositos_fechados_.count(deposito) != 0) return MotivoRecusa::deposito_fechado;
    const Produto* produto = localizar(codigo);
    if (produto == nullptr) return MotivoRecusa::produto_desconhecido;
    if (produto->quantidade() < quantidade) return MotivoRecusa::estoque_insuficiente;
    return BaixaAprovada{codigo, quantidade, produto->quantidade() - quantidade};
}

BaixaAprovada Estoque::exigir_baixa(int codigo, int quantidade, int deposito) const {
    const ResultadoBaixa resultado = interpretar_baixa(codigo, quantidade, deposito);
    if (const auto* motivo = std::get_if<MotivoRecusa>(&resultado)) {
        if (*motivo == MotivoRecusa::deposito_fechado) throw DepositoIndisponivel(deposito);
        throw EntradaInvalida(codigo, *motivo);
    }
    return std::get<BaixaAprovada>(resultado);
}

std::string descrever(const BaixaAprovada& baixa) {
    return "aprovada: produto " + std::to_string(baixa.codigo) + ", saem " +
           std::to_string(baixa.quantidade) + ", sobram " + std::to_string(baixa.saldo_restante);
}

}  // namespace bar
