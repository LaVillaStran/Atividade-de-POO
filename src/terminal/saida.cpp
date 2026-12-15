#include "saida.hpp"

#include <ostream>

namespace bar {

std::ostream& operator<<(std::ostream& saida, const Produto& produto) {
    return saida << produto.rotulo();
}

}  // namespace bar
