#pragma once
#include <string>

#include "bar/produto.hpp"

namespace bar {

// R7: concreta e final. Bebida vendida pronta (long neck, refrigerante, lata).
class Bebida final : public Produto {
public:
    Bebida(std::string nome, int quantidade, int volume_ml, int preco_centavos);
    ~Bebida() override;

    int preco_venda_centavos() const override;
    std::string detalhe() const override;

    static int vivos() { return vivos_; }
    static int criados() { return criados_; }

private:
    int volume_ml_;
    int preco_centavos_;
    static inline int vivos_ = 0;
    static inline int criados_ = 0;
};

}  // namespace bar
