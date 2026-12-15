#pragma once

namespace bar {

class Estoque;

class Apresentacao {
public:
    virtual ~Apresentacao() = default;
    virtual void apresentar(const Estoque& estoque) = 0;
};

}  // namespace bar
