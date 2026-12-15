#pragma once
#include <string>

namespace bar {

// R5: base abstrata. Um "produto" generico nao sabe o preco de venda nem se descrever.
class Produto {
public:
    virtual ~Produto() = default;
    Produto(const Produto&) = delete;
    Produto& operator=(const Produto&) = delete;

    virtual int preco_venda_centavos() const = 0;
    virtual std::string detalhe() const = 0;

    // R11: a moldura e da base; o conteudo vem das puras. Nenhuma derivada reescreve.
    std::string rotulo() const;

    const std::string& nome() const { return nome_; }
    int quantidade() const { return quantidade_; }

protected:
    Produto(std::string nome, int quantidade);

private:
    std::string nome_;
    int quantidade_;
};

}  // namespace bar
