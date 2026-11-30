#include "bar/destilado.hpp"

#include <utility>

namespace bar {

Destilado::Destilado(std::string nome, int quantidade, int volume_ml, int preco_garrafa_centavos)
    : Produto(std::move(nome), quantidade),
      volume_ml_(volume_ml),
      preco_garrafa_centavos_(preco_garrafa_centavos) {
    ++vivos_;
    ++criados_;
}

Destilado::~Destilado() { --vivos_; }

int Destilado::preco_venda_centavos() const {
    return preco_garrafa_centavos_ * kDoseMl / volume_ml_;
}

std::string Destilado::detalhe() const {
    return "garrafa " + std::to_string(volume_ml_) + " ml, dose " + std::to_string(kDoseMl) + " ml";
}

}  // namespace bar
