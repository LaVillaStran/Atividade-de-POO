# Estoque do Bar (POO · UFPB · 2026.2)

<!-- Escreva aqui, com as suas palavras, o tema em dois paragrafos. -->

## Como compilar e rodar

    make          # configura e compila
    make roda     # compila e executa a demonstracao
    make verifica # portao: -Werror, roda e confere que a ultima linha e vivos=0
    make limpa    # apaga build/

Requisitos: CMake >= 3.16 e g++/clang++ com C++17 (no Windows, use WSL ou MinGW).

## As cinco classes

| Classe      | Papel                                             | Forma de heranca                                   |
|-------------|---------------------------------------------------|----------------------------------------------------|
| `Produto`   | base abstrata (preco e detalhe sao puras)         | —                                                  |
| `Perecivel` | interface pura: contrato de ter validade          | —                                                  |
| `Bebida`    | concreta final                                    | publica de `Produto`                               |
| `Destilado` | concreta final (venda por dose)                   | publica de `Produto`                               |
| `Petisco`   | concreta final, perecivel                         | multipla: publica de `Produto` e de `Perecivel`    |
| `Estoque`   | colecao polimorfica                               | privada de `std::vector<std::unique_ptr<Produto>>` |

## Saida de `make roda`

<!-- Cole aqui a saida real: make roda -->
