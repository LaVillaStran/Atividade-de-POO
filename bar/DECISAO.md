# DECISAO

> RASCUNHO-GUIA: reescreva com as suas palavras e confira cada frase contra o codigo.

## 1. Por que a base e abstrata?
`Produto` nao sabe o preco de venda nem como se descrever: depende se e uma cerveja (preco fixo), uma dose de whisky (preco da garrafa dividido em doses) ou um petisco (desconto perto do vencimento). Com corpo padrao, um produto "generico" poderia ser vendido com preco inventado (por ex. 0) sem ninguem perceber.

## 2. Por que cada heranca e da forma que e?
- Publica (`Bebida`, `Destilado`, `Petisco` de `Produto`): sao produtos, e o estoque precisa trata-los como `Produto`.
- Multipla (`Petisco` de `Produto` e `Perecivel`): petisco e um produto e cumpre o contrato de ter validade; `Perecivel` nao tem dado, entao nao ha conflito de estado.
- Privada (`Estoque` do vector): o estoque e feito com um vector, mas nao e um vector. Exponho so `size`, `empty` e iteracao somente-leitura. Nao exponho `push_back`, `insert`, `erase`, `clear` nem `operator[]` nao-const: ninguem de fora deve inserir no meio, trocar ou apagar itens sem passar por `+=`.

## 3. Quem e dono de quê?
O `Estoque` e dono de todos os produtos: guarda `unique_ptr<Produto>`, e a destruicao do estoque destroi cada produto (o destrutor virtual de `Produto` garante o destrutor certo). Isso esta escrito no tipo: `unique_ptr` nao copia, so move; e `Produto` tem copia deletada.

## 4. Por que cada operador e membro ou livre?
- `operator<<` e livre porque o lado esquerdo e o `std::ostream`, que nao e minha classe.
- `Estoque::operator+=` e membro porque o lado esquerdo e o proprio estoque, que ele altera; devolve `Estoque&` para encadear.

## Uso de assistente de IA
<!-- Registre: qual assistente, para que usou, e o que ele errou. Isso conta a favor. -->
