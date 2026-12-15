#include <iostream>
#include <memory>

#include "bebida.hpp"
#include "contrato.hpp"
#include "destilado.hpp"
#include "estoque.hpp"
#include "exemplo.hpp"
#include "historico.hpp"
#include "petisco.hpp"
#include "terminal_bar.hpp"

using namespace bar;

namespace {
int vivos_total() { return Bebida::vivos() + Destilado::vivos() + Petisco::vivos(); }
int criados_total() { return Bebida::criados() + Destilado::criados() + Petisco::criados(); }
}  // namespace

int main() {
    {
        Estoque acervo;
        carregar_exemplo(acervo);
        TerminalBar terminal(std::cout);

        std::cout << "=== 1. o acervo polimorfico ===\n";
        terminal.apresentar(acervo);

        std::cout << "\n=== 2. os operadores ===\n";
        std::cout << "  itens antes: " << acervo.size() << '\n';
        acervo += std::make_unique<Petisco>("Coxinha", 20, 4, 800);
        std::cout << "  itens depois de +=: " << acervo.size() << '\n';
        terminal.apresentar(acervo);
        std::cout << "  valor total em estoque: R$ " << acervo.valor_total_centavos() / 100 << '\n';

        std::cout << "\n=== 3. os contadores ===\n";
        std::cout << "  dentro do escopo: vivos=" << vivos_total() << " criados=" << criados_total()
                  << '\n';

        std::cout << "\n=== 4. os templates ===\n";
        Historico<int> saidas;
        Historico<std::string> diario;
        for (int quantidade : {3, 5, 2}) saidas.registrar(quantidade);
        diario.registrar("abriu o caixa");
        diario.registrar("acabou o gelo");
        std::cout << "  saidas: " << saidas.resumo() << '\n';
        std::cout << "  diario: " << diario.resumo() << '\n';

        std::cout << "\n=== 5. os erros ===\n";
        const auto mostrar = [](const ResultadoBaixa& resultado) {
            if (const auto* motivo = std::get_if<MotivoRecusa>(&resultado)) {
                std::cout << "  recusada: " << descrever(*motivo) << '\n';
            } else {
                std::cout << "  " << descrever(std::get<BaixaAprovada>(resultado)) << '\n';
            }
        };
        mostrar(acervo.interpretar_baixa(1, 3, 1));
        mostrar(acervo.interpretar_baixa(1, 0, 1));
        mostrar(acervo.interpretar_baixa(99, 1, 1));
        mostrar(acervo.interpretar_baixa(1, 500, 1));
        mostrar(acervo.interpretar_baixa(1, 1, 9));
        if (!acervo.quantidade_de(99)) std::cout << "  produto 99: nullopt\n";
        if (!Historico<int>{}.ultimo()) std::cout << "  historico vazio: nullopt\n";
        try {
            acervo.exigir_baixa(99, 1, 1);
        } catch (const EntradaInvalida& erro) {
            std::cout << "  " << erro.what() << " [codigo=" << erro.codigo() << "]\n";
        }
        try {
            acervo.exigir_baixa(1, 1, 9);
        } catch (const ErroDoBar& erro) {
            std::cout << "  " << erro.what() << '\n';
        }
    }
    std::cout << "  depois do escopo: vivos=" << vivos_total() << " criados=" << criados_total()
              << '\n';
    std::cout << "vivos=" << vivos_total() << '\n';
    return 0;
}
