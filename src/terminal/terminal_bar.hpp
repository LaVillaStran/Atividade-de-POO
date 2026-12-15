#pragma once
#include <ostream>

#include "apresentacao.hpp"

namespace bar {

class TerminalBar final : public Apresentacao {
public:
    explicit TerminalBar(std::ostream& saida) : saida_(saida) {}
    void apresentar(const Estoque& estoque) override;

private:
    std::ostream& saida_;
};

}  // namespace bar
