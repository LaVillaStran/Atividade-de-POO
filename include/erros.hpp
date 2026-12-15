#pragma once
#include <stdexcept>
#include <string>
#include <string_view>

namespace bar {

enum class MotivoRecusa {
    quantidade_invalida,
    produto_desconhecido,
    estoque_insuficiente,
    deposito_fechado,
};

std::string_view descrever(MotivoRecusa motivo) noexcept;

class ErroDoBar : public std::runtime_error {
public:
    explicit ErroDoBar(const std::string& mensagem) : std::runtime_error(mensagem) {}
};

class EntradaInvalida final : public ErroDoBar {
public:
    EntradaInvalida(int codigo, MotivoRecusa motivo);
    int codigo() const noexcept { return codigo_; }
    MotivoRecusa motivo() const noexcept { return motivo_; }

private:
    int codigo_;
    MotivoRecusa motivo_;
};

class DepositoIndisponivel final : public ErroDoBar {
public:
    explicit DepositoIndisponivel(int deposito);
    int deposito() const noexcept { return deposito_; }

private:
    int deposito_;
};

}  // namespace bar
