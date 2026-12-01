# Decisão

## 1. Por que a base é abstrata?

A classe `Produto` é abstrata porque o cálculo do preço e a descrição dependem do tipo de produto. Uma cerveja tem preço fixo, uma dose de whisky depende do preço da garrafa e da quantidade de doses, e um petisco pode ter desconto perto do vencimento. Assim, cada classe derivada precisa implementar esses métodos, evitando criar um produto genérico sem uma regra de preço definida.

## 2. Por que cada herança é da forma que é?

A herança de `Bebida`, `Destilado` e `Petisco` para `Produto` é pública porque todos são produtos e precisam ser tratados dessa forma pelo estoque.

Em `Petisco`, a herança é múltipla porque ele é um produto e também possui validade, seguindo o contrato de `Perecivel`. Como `Perecivel` não possui atributos, não há conflito de dados entre as bases.

Já a herança de `Estoque` para `vector` é privada porque o estoque usa um vetor para guardar os produtos, mas precisa controlar as alterações. Por isso, disponibilizo apenas consultas de tamanho, verificação de vazio e iteração de leitura. A inclusão de produtos passa pelo `+=`, sem permitir acesso direto às operações de alteração do vetor.

## 3. Quem é dono de quê?

O estoque é responsável pelos produtos, que são armazenados com `unique_ptr<Produto>`. Quando o estoque é destruído, os produtos também são destruídos automaticamente. O destrutor virtual de `Produto` garante que o destrutor da classe derivada seja chamado corretamente.

O `unique_ptr` permite transferir a posse, mas não copiá-la. Além disso, a cópia de `Produto` está desabilitada.

## 4. Por que cada operador é membro ou livre?

O `operator<<` é livre porque recebe o `std::ostream` do lado esquerdo, e essa classe não pertence ao meu código.

O `operator+=` é membro de `Estoque` porque altera o próprio estoque, que fica do lado esquerdo da operação. Ele retorna `Estoque&` para permitir encadear operações.

## Uso de assistente de IA

Usei o Claude para gerar a primeira versão do código (hierarquia, CMake, Makefile, contrato) e um rascunho deste documento, que reescrevi e conferi contra o código. Usei o ChatGPT para estruturar textos. Pontos em que a IA precisou de ajuste: assumiu um tema (estoque de bar) sem confirmar; o enunciado pede três tipos no R10 mas a conta das cinco classes só dá duas concretas, e tive de decidir sobre isso; Um dos erros que percebi foi que foram erros na integração dos headers que não foram possíveis de primeira instância, além de me ajudar a compilar via Cmaker que eu estava tentando fazer via g++ mas só funcionou via CMaker.
