#include "erros.hpp"

namespace bar {

std::string_view descrever(MotivoRecusa motivo) noexcept {
    switch (motivo) {
        case MotivoRecusa::quantidade_invalida: return "quantidade invalida";
        case MotivoRecusa::produto_desconhecido: return "produto desconhecido";
        case MotivoRecusa::estoque_insuficiente: return "estoque insuficiente";
        case MotivoRecusa::deposito_fechado: return "deposito fechado";
    }
    return "motivo nao descrito";
}

EntradaInvalida::EntradaInvalida(int codigo, MotivoRecusa motivo)
    : ErroDoBar("entrada invalida para o produto " + std::to_string(codigo) + ": " +
                std::string(descrever(motivo))),
      codigo_(codigo), motivo_(motivo) {}

DepositoIndisponivel::DepositoIndisponivel(int deposito)
    : ErroDoBar("deposito " + std::to_string(deposito) + " indisponivel"), deposito_(deposito) {}

}  // namespace bar
