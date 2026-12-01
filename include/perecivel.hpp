#pragma once

namespace bar {

// R6: interface pura. Contrato: "tem prazo de validade". Nao e um tipo de produto.
class Perecivel {
public:
    virtual ~Perecivel() = default;
    virtual int dias_para_vencer() const = 0;
    virtual bool vencido() const = 0;
};

}  // namespace bar
