# Estoque do Bar — POO, Unidade III

O projeto mantém o tema e as classes das entregas anteriores: `Produto`, `Bebida`, `Destilado`, `Petisco`, `Perecivel` e `Estoque`. A coleção possui os produtos por `unique_ptr`, e a hierarquia continua responsável pelos preços e descrições de cada tipo.

Há dois front-ends sobre `bar_lib`: `bar_demo`, no terminal, e `bar_gui`, em Qt Widgets. A janela mostra a coleção do estoque e permite simular uma baixa. O botão **Validar baixa** apresenta o resultado do `variant` no status. **Exigir baixa** demonstra o mesmo contrato pelo caminho das exceções, com diálogo de erro. As operações simulam o saldo, sem efetuar uma venda ou reduzir as quantidades armazenadas.

## Dependências

CMake 3.16 ou superior e compilador C++17. A GUI requer Qt 6.2 ou superior, módulo Widgets. O Qt só é procurado se `BUILD_GUI=ON`.

Ubuntu, Debian, Mint e WSL2:

```sh
sudo apt update
sudo apt install build-essential cmake qt6-base-dev
```

No WSL2, a abertura da janela depende do WSLg. Se necessário, executar `wsl --update` e `wsl --shutdown` no PowerShell.

macOS:

```sh
brew install qt cmake
cmake -S . -B build-com-gui -DBUILD_GUI=ON -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
```

Windows nativo: instalar MSYS2 e usar o terminal **UCRT64**:

```sh
pacman -S mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-qt6-base
```

Não misturar um Qt compilado com MinGW/UCRT64 com o compilador MSVC. No UCRT64, selecionar o gerador do MinGW explicitamente:

```sh
cmake -S . -B build-com-gui -G "MinGW Makefiles" -DBUILD_GUI=ON
cmake --build build-com-gui
./build-com-gui/bar_gui.exe
```

Não reutilizar um diretório de build que foi configurado para outro gerador. Para desligar a GUI no Windows, usar o mesmo gerador em `build-sem-gui`, com `-DBUILD_GUI=OFF`.

## Compilar e executar

Com GUI, duas aplicações no mesmo build:

```sh
cmake -S . -B build-com-gui -DBUILD_GUI=ON
cmake --build build-com-gui
./build-com-gui/bar_demo
./build-com-gui/bar_gui
```

Sem GUI, inclusive em uma máquina que não tem Qt:

```sh
cmake -S . -B build-sem-gui -DBUILD_GUI=OFF
cmake --build build-sem-gui
./build-sem-gui/bar_demo
```

O Makefile da raiz também funciona: `make` compila as duas aplicações, `make roda` executa o terminal, `make janela` abre a GUI e `make verifica` roda o CTest. Para dispensar Qt, usar `make GUI=OFF BUILD=build-sem-gui`.

Os avisos do projeto, incluindo `-Werror`, são aplicados ao núcleo, ao terminal, à GUI e aos testes com GCC/Clang. O alvo importado `Qt6::Widgets` fornece os includes de sistema do Qt. Não há `.ui`, QML, Qt Designer ou modelo/view.

## Usar a janela

A lista inicial é preenchida diretamente de `Colecao<Produto>`, acessada por `Estoque::itens()`. O estoque é dono dos dados; a lista não é usada para consultar ou manter os produtos.

| Código | Produto | Quantidade inicial |
| --- | --- | --- |
| 1 | Cerveja long neck | 48 |
| 2 | Whisky | 6 |
| 3 | Porcao de batata | 10 |

Os códigos correspondem à posição de inserção, começando em 1. Não há remoção ou reordenação nesta versão. O depósito 9 começa fechado; os demais números são tratados como abertos, seguindo a regra simples do exemplo da Unidade III. O estoque é único: o campo depósito verifica a disponibilidade, sem representar inventários separados por depósito.

| Código, quantidade, depósito | Resultado ao clicar em Validar baixa |
| --- | --- |
| 1, 3, 1 | aprovada: produto 1, saem 3, sobram 45 |
| 1, 0, 1 | quantidade invalida |
| 99, 1, 1 | produto desconhecido |
| 1, 500, 1 | estoque insuficiente |
| 1, 1, 9 | deposito fechado |

Com `99, 1, 1`, **Exigir baixa** mostra `EntradaInvalida`, incluindo o código e o motivo. Com `1, 1, 9`, mostra `DepositoIndisponivel`, incluindo o número do depósito. Os dois diálogos incluem `what()`. Campos vazios, texto e inteiros fora do intervalo de `int` são rejeitados pela GUI antes da chamada ao núcleo. Se `apresentar()` receber outro `Estoque`, a lista e as validações passam a usar esse estoque, que precisa durar mais que a apresentação; qualquer outra `ErroDoBar` também abre um diálogo.

## Organização

| Caminho | Responsabilidade |
| --- | --- |
| `include/` e `src/*.cpp` exceto `main.cpp` | Núcleo; sem tipos Qt e sem saída de terminal. |
| `include/colecao.hpp` | Template que possui os produtos e fornece leitura da coleção. |
| `include/historico.hpp` | Template de eventos, usado com números e texto no terminal. |
| `include/erros.hpp` e `src/erros.cpp` | Enum, textos compartilhados e hierarquia de exceções. |
| `include/apresentacao.hpp` | Interface sem Qt implementada pelos dois front-ends. |
| `src/main.cpp` e `src/terminal/` | Demonstração preservada e saída por `std::ostream`. |
| `src/gui/` | Janela com sete widgets, layouts aninhados e dois `connect` modernos. |
| `tests/` | Verificações do núcleo, do terminal e das interações da GUI. |
| `scripts/registrar_quebras.py` | Geração dos três experimentos em cópias temporárias. |
| `docs/erros/` | Logs reais das quebras temporárias. |
| `DECISAO.md` | Justificativas anteriores, respostas 9–12, quebras e uso de IA. |

O antigo `bar.zip` e seus builds de Windows não fazem parte do pacote final. Os recursos relevantes foram integrados ao projeto principal; não é necessário extrair outro projeto dentro deste.

## Validar

```sh
ctest --test-dir build-sem-gui --output-on-failure
ctest --test-dir build-com-gui --output-on-failure
```

O teste `nucleo` verifica a coleção, os quatro motivos de recusa, os dados estruturados das exceções, os templates e a destruição dos produtos. `vivos_zero` executa a demonstração e exige a última linha `vivos=0`. `gui` testa os dois botões, os status, os diálogos, a lista e o redimensionamento, com o plugin Qt `offscreen`, sem precisar de monitor. Esse teste usa somente Widgets, sem adicionar dependência de Qt Test.

Para verificar que a configuração OFF não procura Qt, também é possível configurá-la com `-DCMAKE_DISABLE_FIND_PACKAGE_Qt6=TRUE`. O CMake pode avisar que a variável não foi usada, justamente porque nenhum `find_package(Qt6)` foi executado.

Para repetir as três quebras com Python 3, depois de instalar Qt:

```sh
python3 scripts/registrar_quebras.py
```

O script cria cópias em diretório temporário, exige que cada build falhe pelo motivo esperado e grava os logs em `docs/erros/`, atualizando também os trechos correspondentes no DECISAO.md. O código correto é preservado. Verifique o resumo em `VALIDACAO.md`.

## Antes de entregar

Abra a janela no seu computador, repita as entradas da tabela e leia as justificativas. As mensagens registradas no pacote foram geradas no ambiente de validação do ChatGPT, identificado no documento; repita o script para produzir os registros da sua própria máquina.

O enunciado exige o **mesmo repositório**, o **mesmo tema** e a tag **v3.0** no commit final, publicada até **16/12/2026 às 19h00**. A integração destes arquivos no repositório, o commit e a publicação da tag devem ser feitos na sua cópia Git após a revisão. Este ZIP não contém uma publicação no GitHub.

## Documentação oficial consultada

- [Qt com CMake](https://doc.qt.io/qt-6/cmake-get-started.html)
- [Signals e slots](https://doc.qt.io/qt-6/signalsandslots.html)
- [moc e limites da herança múltipla](https://doc.qt.io/qt-6/moc.html)
- [Árvore de objetos e posse](https://doc.qt.io/qt-6/objecttrees.html)
