#pragma once
#include <string>

#include "bar/produto.hpp"

namespace bar {

// R7: concreta e final. Estoque e controlado por garrafa, mas a venda e por dose.
class Destilado final : public Produto {
public:
    static constexpr int kDoseMl = 50;

    Destilado(std::string nome, int quantidade, int volume_ml, int preco_garrafa_centavos);
    ~Destilado() override;

    int preco_venda_centavos() const override;  // preco da dose
    std::string detalhe() const override;

    static int vivos() { return vivos_; }
    static int criados() { return criados_; }

private:
    int volume_ml_;
    int preco_garrafa_centavos_;
    static inline int vivos_ = 0;
    static inline int criados_ = 0;
};

}  // namespace bar
