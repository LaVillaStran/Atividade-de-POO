# Validação da implementação — Unidade III

Data: 14/12/2026. Referência: o projeto principal de `Atividade-de-POO-main.zip`, complementado com os recursos da Unidade III que estavam no seu `bar.zip` interno. A hierarquia principal foi preservada. Este documento descreve a versão implementada, substituindo o diagnóstico de pendências feito antes de receber esse ZIP.

## Ambiente efetivamente testado

Linux Debian, g++ 14.2.0, CMake 4.5.1 e Qt 6.8.2. O Qt foi disponibilizado em diretório isolado de dependências do ambiente de validação; nenhum caminho desse diretório é exigido ou fixado no CMake do projeto. Na sua máquina, instalar Qt pelo gerenciador de pacotes, conforme o README.

A configuração sem GUI foi feita antes de disponibilizar Qt ao build e também recebeu `CMAKE_DISABLE_FIND_PACKAGE_Qt6=TRUE`. A procura de Qt não foi chamada. O núcleo e o terminal compilaram e passaram em dois testes. Na configuração com GUI, os dois executáveis compilaram, e os três testes passaram. A janela foi exercitada com o plugin `offscreen`, incluindo sinais, diálogos e redimensionamento; a aparência renderizada também foi inspecionada. A abertura numa área de trabalho do computador do autor ainda precisa ser confirmada localmente.

| Configuração | Resultado observado |
| --- | --- |
| `BUILD_GUI=OFF` | Compilação sem Qt; `nucleo` e `vivos_zero` aprovados: 2/2. |
| `BUILD_GUI=ON` | Compilação com Qt; `nucleo`, `vivos_zero` e `gui` aprovados: 3/3. |
| Portão | `-Werror` e os avisos do projeto em todas as unidades compiladas; cabeçalhos Qt como sistema. |
| Varredura do núcleo | Sem tipos/includes Qt e sem `iostream`, `ostream`, `cout` ou `cerr`. |
| Três quebras | Todas falharam pelas causas esperadas em cópias temporárias; logs completos preservados. |

## Requisitos do enunciado

| Item | Implementação e evidência |
| --- | --- |
| A1 | `include/` e os fontes da biblioteca não conhecem Qt ou terminal. `operator<<` passou a `src/terminal/`. |
| A2 | `bar_demo` preserva acervo, operadores, cálculo e contadores; acrescenta templates, recusas e exceções. Última linha verificada: `vivos=0`. |
| A3 | `bar_demo` e `bar_gui` ligam contra a mesma `bar_lib`. |
| A4 | `BUILD_GUI` condiciona `find_package`, `CMAKE_AUTOMOC` e os alvos Qt; OFF foi compilado sem Qt. |
| A5 | A função `aplicar_portao()` é chamada para núcleo, terminal, GUI e testes. |
| B1 | `JanelaBar` deriva de `QWidget` e tem `Q_OBJECT` em cabeçalho próprio. |
| B2 | Um `QVBoxLayout` contém dois `QHBoxLayout`; os widgets não usam posições fixas. |
| B3 | Três `QLineEdit`, dois `QPushButton`, um `QListWidget` e um `QLabel`. |
| B4 | Dois `connect` com ponteiros para membros, um por botão. |
| B5 | `QMessageBox` nos erros de entrada e nas exceções do núcleo. |
| C1 | A lista percorre diretamente a `Colecao<Produto>` do estoque. O teste também pede uma reapresentação com outro estoque e verifica que a lista reflete a coleção recebida. |
| C2 | Os quatro valores de `MotivoRecusa` são traduzidos por `descrever()`, a mesma função usada pelo terminal e pela GUI. |
| C3 | As duas folhas de `ErroDoBar` chegam ao diálogo com `what()` e código/motivo ou número do depósito. |
| C4 | `JanelaBar : public QWidget, public Apresentacao`; `TerminalBar` implementa a mesma interface sem Qt. |
| D | Os três experimentos foram executados; os trechos reais estão no DECISAO.md e os registros completos em `docs/erros/`. |
| E | Respostas 9–12 acrescentadas; justificativas anteriores ajustadas ao local do operador e à coleção genérica. Uso de IA documentado. |

## O que ainda depende do autor

1. Instalar ou confirmar Qt 6 no computador em que apresentará o projeto, compilar e abrir a janela numa sessão gráfica normal.
2. Repetir as três quebras com `python3 scripts/registrar_quebras.py` para gerar mensagens da própria máquina. Os registros iniciais deste pacote foram produzidos no ambiente do ChatGPT, conforme declarado no DECISAO.md.
3. Ler as respostas e relacioná-las às classes e funções antes de entregar. O enunciado anexado pede as respostas novas 9–12; ele não traz as perguntas anteriores 5–8. Não foram inventadas perguntas ou respostas intermediárias ausentes dos arquivos fornecidos.
4. Integrar os arquivos ao mesmo repositório das entregas anteriores, conferir o diff, criar o commit final e publicar a tag `v3.0` antes de 16/12/2026 às 19h00. Não houve publicação no GitHub nesta implementação.

## Limites de comportamento preservados

As baixas são consultas/simulações, como no exemplo anterior: não reduzem o estoque. O número do produto é a posição de inserção, de 1 em diante; não há remoção ou reordenação. O depósito 9 está fechado e o estoque não é separado por depósito. O cálculo de valor dos destilados mantém a regra original do projeto. Nenhuma dessas escolhas é apresentada como um sistema completo de vendas.

O pacote contém fontes e documentação; não contém `bar.zip`, builds antigos, executáveis de Windows, dependências Qt nem pastas Git copiadas de outro diretório. Compilar gera seus próprios artefatos.
