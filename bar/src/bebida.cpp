#include "bar/bebida.hpp"

#include <utility>

namespace bar {

Bebida::Bebida(std::string nome, int quantidade, int volume_ml, int preco_centavos)
    : Produto(std::move(nome), quantidade), volume_ml_(volume_ml), preco_centavos_(preco_centavos) {
    ++vivos_;
    ++criados_;
}

Bebida::~Bebida() { --vivos_; }

int Bebida::preco_venda_centavos() const { return preco_centavos_; }

std::string Bebida::detalhe() const { return std::to_string(volume_ml_) + " ml"; }

}  // namespace bar
