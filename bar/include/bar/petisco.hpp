#pragma once
#include <string>

#include "bar/perecivel.hpp"
#include "bar/produto.hpp"

namespace bar {

// R7 + R8: concreta, final, e cumpre o contrato Perecivel.
class Petisco final : public Produto, public Perecivel {
public:
    Petisco(std::string nome, int quantidade, int dias_restantes, int preco_centavos);
    ~Petisco() override;

    int preco_venda_centavos() const override;  // 20% off perto de vencer; 0 se vencido
    std::string detalhe() const override;
    int dias_para_vencer() const override;
    bool vencido() const override;

    static int vivos() { return vivos_; }
    static int criados() { return criados_; }

private:
    int dias_restantes_;
    int preco_centavos_;
    static inline int vivos_ = 0;
    static inline int criados_ = 0;
};

}  // namespace bar
