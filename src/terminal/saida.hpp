#pragma once
#include <iosfwd>

#include "produto.hpp"

namespace bar {

std::ostream& operator<<(std::ostream& saida, const Produto& produto);

}  // namespace bar
