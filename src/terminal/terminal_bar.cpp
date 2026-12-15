#include "terminal_bar.hpp"

#include "estoque.hpp"
#include "saida.hpp"

namespace bar {

void TerminalBar::apresentar(const Estoque& estoque) {
    for (const auto& produto : estoque.itens()) saida_ << "  " << *produto << '\n';
}

}  // namespace bar
