# Estoque do Bar (POO · UFPB · 2026.2)

<!-- Escreva aqui, com as suas palavras, o tema em dois paragrafos. -->

## Como compilar e rodar

Requisitos: CMake >= 3.16 e g++/clang++ com C++17 (no Windows, MSVC tambem serve).

A pasta `build/` **nao vem no repositorio**: ela e gerada pelo CMake (e esta no `.gitignore`).
Por isso e preciso configurar e compilar antes de rodar ou testar.

### Linux / WSL / macOS (com `make`)

    make          # configura e compila
    make roda     # compila e executa a demonstracao
    make verifica # portao: -Werror, roda e confere que a ultima linha e vivos=0
    make limpa    # apaga build/

### Windows (PowerShell, sem `make`)

    cmake -S . -B build
    cmake --build build
    .\build\bar_demo.exe

Com Visual Studio (MSVC) o executavel fica em uma subpasta da configuracao:

    cmake --build build --config Debug
    .\build\Debug\bar_demo.exe

### Testes (`ctest`)

Depois de compilar, a partir da raiz do projeto:

    ctest --test-dir build --output-on-failure

Com Visual Studio, informe a configuracao usada na compilacao:

    ctest --test-dir build -C Debug --output-on-failure

    .\build\Debug\bar_demo.exe

O teste `vivos_zero` roda a demonstracao e confere que a ultima linha e `vivos=0`,
isto e, que todo produto criado foi destruido. Se aparecer "No tests were found" ou
o diretorio `build` nao existir, rode antes os comandos de configurar e compilar acima.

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

    === 1. o acervo polimorfico ===
      Cerveja long neck [355 ml] R$ 9,00 | em estoque: 48
      Whisky [garrafa 1000 ml, dose 50 ml] R$ 6,00 | em estoque: 6
      Porcao de batata [vence em 1 dia(s)] R$ 20,00 | em estoque: 10

    === 2. os operadores ===
      itens antes: 3
      itens depois de +=: 4
      Cerveja long neck [355 ml] R$ 9,00 | em estoque: 48
      Whisky [garrafa 1000 ml, dose 50 ml] R$ 6,00 | em estoque: 6
      Porcao de batata [vence em 1 dia(s)] R$ 20,00 | em estoque: 10
      Coxinha [vence em 4 dia(s)] R$ 8,00 | em estoque: 20
      valor total em estoque: R$ 828,00

    === 3. os contadores ===
      dentro do escopo: vivos=4 criados=4
      depois do escopo: vivos=0 criados=4
    vivos=0
