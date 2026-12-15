#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <variant>

#include "bebida.hpp"
#include "contrato.hpp"
#include "destilado.hpp"
#include "estoque.hpp"
#include "exemplo.hpp"
#include "historico.hpp"
#include "petisco.hpp"

namespace {

void conferir(bool condicao, const char* mensagem) {
    if (!condicao) {
        std::cerr << mensagem << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void conferir_recusa(const bar::ResultadoBaixa& resultado, bar::MotivoRecusa esperado) {
    const auto* motivo = std::get_if<bar::MotivoRecusa>(&resultado);
    conferir(motivo != nullptr && *motivo == esperado, "Motivo de recusa incorreto");
}

}  // namespace

int main() {
    {
        bar::Estoque estoque;
        bar::carregar_exemplo(estoque);
        conferir(estoque.size() == 3, "O exemplo deveria ter tres produtos");
        conferir(estoque.itens().size() == estoque.size(), "A colecao deve refletir o estoque");
        conferir(estoque.quantidade_de(1) == 48, "Quantidade inicial incorreta");
        conferir(!estoque.quantidade_de(0) && !estoque.quantidade_de(99), "Ausencia deve ser nullopt");
        conferir_recusa(estoque.interpretar_baixa(1, 0, 1), bar::MotivoRecusa::quantidade_invalida);
        conferir_recusa(estoque.interpretar_baixa(99, 1, 1), bar::MotivoRecusa::produto_desconhecido);
        conferir_recusa(estoque.interpretar_baixa(1, 49, 1), bar::MotivoRecusa::estoque_insuficiente);
        conferir_recusa(estoque.interpretar_baixa(1, 1, 9), bar::MotivoRecusa::deposito_fechado);
        const auto baixa = estoque.exigir_baixa(1, 3, 1);
        conferir(baixa.saldo_restante == 45 && estoque.quantidade_de(1) == 48,
                 "A consulta deve simular, sem alterar a quantidade");

        bool entrada_capturada = false;
        try {
            estoque.exigir_baixa(99, 1, 1);
        } catch (const bar::EntradaInvalida& erro) {
            entrada_capturada = erro.codigo() == 99 &&
                erro.motivo() == bar::MotivoRecusa::produto_desconhecido &&
                std::string(erro.what()).find("99") != std::string::npos;
        }
        conferir(entrada_capturada, "A excecao deve manter codigo e motivo");

        bool deposito_capturado = false;
        try {
            estoque.exigir_baixa(1, 1, 9);
        } catch (const bar::DepositoIndisponivel& erro) {
            deposito_capturado = erro.deposito() == 9;
        }
        conferir(deposito_capturado, "A excecao deve manter o deposito");

        estoque += std::make_unique<bar::Petisco>("Coxinha", 20, 4, 800);
        conferir(estoque.itens().size() == 4 && estoque.quantidade_de(4) == 20,
                 "A insercao precisa aparecer na mesma colecao");
        conferir(estoque.valor_total_centavos() == 82800, "O calculo anterior deve ser preservado");

        bar::Historico<int> saidas;
        conferir(!saidas.ultimo(), "Historico vazio deve devolver nullopt");
        saidas.registrar(3);
        saidas.registrar(5);
        conferir(saidas.resumo() == "soma=8" && saidas.ultimo() == 5, "Historico numerico incorreto");
        bar::Historico<std::string> diario;
        diario.registrar("abriu");
        conferir(diario.resumo() == "1 registros, 5 caracteres", "Historico textual incorreto");
    }
    conferir(bar::Bebida::vivos() + bar::Destilado::vivos() + bar::Petisco::vivos() == 0,
             "Os produtos devem ser destruidos com o estoque");
    std::cout << "nucleo: OK\n";
}
