# Decisão

## 1. Por que a base é abstrata?

A classe `Produto` é abstrata porque o cálculo do preço e a descrição dependem do tipo de produto. Uma cerveja tem preço fixo, uma dose de whisky depende do preço da garrafa e da quantidade de doses, e um petisco pode ter desconto perto do vencimento. Assim, cada classe derivada precisa implementar esses métodos, evitando criar um produto genérico sem uma regra de preço definida.

## 2. Por que cada herança é da forma que é?

A herança de `Bebida`, `Destilado` e `Petisco` para `Produto` é pública porque todos são produtos e precisam ser tratados dessa forma pelo estoque.

Em `Petisco`, a herança é múltipla porque ele é um produto e também possui validade, seguindo o contrato de `Perecivel`. Como `Perecivel` não possui atributos, não há conflito de dados entre as bases.

Na versão atual, `Estoque` herda privadamente de `Colecao<Produto>`, que herda privadamente de `vector<unique_ptr<Produto>>`. O vetor continua sendo uma base privada indireta porque o estoque usa uma coleção para guardar os produtos e precisa controlar as alterações. Por isso, disponibilizo apenas consultas de tamanho, verificação de vazio e iteração de leitura. A inclusão de produtos passa pelo `+=`, sem permitir acesso direto às operações de alteração do vetor.

## 3. Quem é dono de quê?

O estoque é responsável pelos produtos, que são armazenados com `unique_ptr<Produto>`. Quando o estoque é destruído, os produtos também são destruídos automaticamente. O destrutor virtual de `Produto` garante que o destrutor da classe derivada seja chamado corretamente.

O `unique_ptr` permite transferir a posse, mas não copiá-la. Além disso, a cópia de `Produto` está desabilitada.

## 4. Por que cada operador é membro ou livre?

O `operator<<` é livre porque recebe o `std::ostream` do lado esquerdo, e essa classe não pertence ao meu código. Na Unidade III, a declaração e a implementação desse operador passaram para `src/terminal/saida.hpp` e `src/terminal/saida.cpp`.

O `operator+=` é membro de `Estoque` porque altera o próprio estoque, que fica do lado esquerdo da operação. Ele retorna `Estoque&` para permitir encadear operações.

## Uso de assistente de IA

Usei o Claude para gerar a primeira versão do código (hierarquia, CMake, Makefile, contrato) e um rascunho deste documento, que reescrevi e conferi contra o código. Usei o ChatGPT para estruturar textos. Pontos em que a IA precisou de ajuste: assumiu um tema (estoque de bar) sem confirmar; o enunciado pede três tipos no R10 mas a conta das cinco classes só dá duas concretas, e tive de decidir sobre isso; Um dos erros que percebi foi que foram erros na integração dos headers que não foram possíveis de primeira instância, além de me ajudar a compilar via Cmaker que eu estava tentando fazer via g++ mas só funcionou via CMaker.

## Recursos da Unidade III já reunidos no projeto

O `Historico<T>` aproveita os eventos numéricos e textuais da versão que estava em `bar.zip`. A nova `Colecao<T>` contém os objetos polimórficos e é a fonte da lista da janela. Os mecanismos de `optional`, `variant` com motivo e exceções foram integrados à classe `Estoque` já existente, preservando `Produto`, `Bebida`, `Destilado`, `Petisco`, `Perecivel`, o operador `+=` e os contratos anteriores. A baixa continua sendo uma simulação: devolve o saldo que resultaria da operação, sem alterar a quantidade armazenada.

## Unidade III — o segundo front-end

### 9. O que mudou de lugar no seu código para que a GUI fosse possível?

A criação dos produtos de exemplo saiu do `main` e foi para `carregar_exemplo()`, no núcleo, para os dois front-ends começarem com os mesmos dados. O `operator<<` saiu de `produto.hpp` e `produto.cpp` e foi para a camada de terminal, porque depende de `std::ostream`. A coleção polimórfica foi generalizada em `Colecao<T>`, e os resultados, as validações e os textos de recusa ficaram no núcleo. O `main` continua demonstrando o projeto; a nova `JanelaBar` só converte a entrada e apresenta o resultado. `TerminalBar` e `JanelaBar` implementam o contrato `Apresentacao`.

### 10. Como se liga e desliga a GUI, e o que acontece com o find_package quando ela está desligada?

A opção é `BUILD_GUI`, ligada por padrão. Desligo com `cmake -S . -B build-sem-gui -DBUILD_GUI=OFF` e compilo com `cmake --build build-sem-gui`; ligo com `cmake -S . -B build-com-gui -DBUILD_GUI=ON` e compilo com `cmake --build build-com-gui`. O `find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)`, o `CMAKE_AUTOMOC` e os alvos que usam Qt estão dentro de `if(BUILD_GUI)`. Com OFF, o Qt não é procurado e ficam disponíveis o núcleo, o terminal e seus testes. A validação desta entrega também configurou OFF com a procura de Qt desabilitada e antes de disponibilizar o Qt ao build.

### 11. O Qt cria widgets com new e você não escreve delete. Isso contradiz o que você aprendeu sobre posse?

Não contradiz, porque a posse continua definida. A `JanelaBar` é dona dos widgets criados com `this` como pai, e o Qt os destrói junto com a janela. Os layouts também fazem parte dessa árvore de objetos. No núcleo, o estoque interno é membro da janela, e sua `Colecao<Produto>` possui os produtos por `unique_ptr`. Quando `apresentar()` recebe um estoque externo, `exibido_` guarda apenas um ponteiro emprestado: a janela não assume sua posse nem o destrói, e ele precisa continuar vivo enquanto for utilizado pela apresentação. A fronteira está em `apresentar()`, que percorre a coleção e converte os rótulos para `QString`. A lista recebe somente a representação visual dos produtos, sem receber sua posse.

### 12. O Qt proíbe duas bases QObject em vez de resolvê-las com herança virtual. Por quê?

O C++ oferece herança virtual, mas o modelo de objetos e o `moc` do Qt exigem uma única base derivada de `QObject`, na primeira posição. Um `QObject` representa uma identidade com nome, pai, filhos e conexões; duas bases trariam dois caminhos de identidade e de gerenciamento para a mesma janela. A herança virtual não é uma correção que posso acrescentar às classes prontas do framework para mudar esse contrato. Por isso a `JanelaBar` herda primeiro de `QWidget` e depois de `Apresentacao`, que não tem `QObject`; os outros widgets entram por composição e pela árvore de posse, mantendo um só objeto Qt como identidade da janela.

## O que o compilador disse

As três quebras foram produzidas em cópias temporárias deste código durante a validação assistida por ChatGPT, em Linux, com g++ 14.2.0 e Qt 6.8.2. Os arquivos originais não foram quebrados. As mensagens abaixo são extraídas dos logs reais em `docs/erros/`; não são mensagens inventadas nem uma afirmação de que esses testes foram executados no computador do autor. O script `python3 scripts/registrar_quebras.py` permite repetir os experimentos no ambiente local e atualizar os logs.

<!-- INICIO_LOGS_REAIS -->
### Quebra 1: AUTOMOC desligado

Etapa: ligação. Os fontes compilam, mas faltam as definições geradas pelo moc.

```text
main_gui.cpp:(.text._ZN3bar9JanelaBarD2Ev[_ZN3bar9JanelaBarD5Ev]+0xf): undefined reference to `vtable for bar::JanelaBar'
```

Log completo: `docs/erros/1_sem_automoc.txt`.

### Quebra 2: interface antes de QWidget

Etapa: compilação do código gerado pelo moc. A primeira base deixou de ser a base Qt.

```text
/tmp/bar-quebras-g44hu15u/bases_invertidas/build/bar_gui_autogen/MXUWEOXILK/moc_janela_bar.cpp:63:48: error: ‘staticMetaObject’ is not a member of ‘bar::Apresentacao’
```

Log completo: `docs/erros/2_bases_invertidas.txt`.

### Quebra 3: duas bases Qt

O moc avisa que a herança não é suportada; o compilador identifica a base ambígua.

```text
AutoMoc: /tmp/bar-quebras-g44hu15u/duas_bases_qt/src/gui/duplo_qt.hpp:6:1: warning: Class DuploQt inherits from two QObject subclasses QWidget and QLabel. This is not supported!
/tmp/bar-quebras-g44hu15u/duas_bases_qt/build/bar_gui_autogen/MXUWEOXILK/moc_duplo_qt.cpp:78:41: error: ‘QObject’ is an ambiguous base of ‘DuploQt’
```

Log completo: `docs/erros/3_duas_bases_qt.txt`. O código entregue mantém AUTOMOC ligado e apenas QWidget como base Qt, antes de Apresentacao. As três alterações existiram somente nas cópias temporárias.
<!-- FIM_LOGS_REAIS -->

## Uso de assistente de IA nesta implementação
Contei com o ChatGPT para analisar o código, integrar os recursos internos, implementar Qt Widgets e ajustar CMake,rascunhar as respostas 9–12 com base no código (com compilação, testes e quebras rodando no ambiente do assistente). 
