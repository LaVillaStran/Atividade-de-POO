#include "bar/petisco.hpp"

#include <utility>

namespace bar {

Petisco::Petisco(std::string nome, int quantidade, int dias_restantes, int preco_centavos)
    : Produto(std::move(nome), quantidade),
      dias_restantes_(dias_restantes),
      preco_centavos_(preco_centavos) {
    ++vivos_;
    ++criados_;
}

Petisco::~Petisco() { --vivos_; }

int Petisco::preco_venda_centavos() const {
    if (vencido()) return 0;
    if (dias_restantes_ <= 2) return preco_centavos_ - preco_centavos_ / 5;
    return preco_centavos_;
}

std::string Petisco::detalhe() const {
    if (vencido()) return "VENCIDO";
    return "vence em " + std::to_string(dias_restantes_) + " dia(s)";
}

int Petisco::dias_para_vencer() const { return dias_restantes_; }

bool Petisco::vencido() const { return dias_restantes_ < 0; }

}  // namespace bar
