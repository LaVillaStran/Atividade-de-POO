#include <QApplication>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>

#include <cstdlib>
#include <iostream>

#include "exemplo.hpp"
#include "janela_bar.hpp"
#include "petisco.hpp"

namespace {

void conferir(bool condicao, const char* mensagem) {
    if (!condicao) {
        std::cerr << mensagem << '\n';
        std::exit(EXIT_FAILURE);
    }
}

template <typename T>
T* buscar(bar::JanelaBar& janela, const char* nome) {
    auto* objeto = janela.findChild<T*>(QString::fromUtf8(nome));
    conferir(objeto != nullptr, "Widget esperado nao encontrado");
    return objeto;
}

}  // namespace

int main(int argc, char* argv[]) {
    QApplication aplicacao(argc, argv);
    bar::JanelaBar janela;
    janela.show();
    aplicacao.processEvents();
    auto* codigo = buscar<QLineEdit>(janela, "codigo");
    auto* quantidade = buscar<QLineEdit>(janela, "quantidade");
    auto* deposito = buscar<QLineEdit>(janela, "deposito");
    auto* validar = buscar<QPushButton>(janela, "validar");
    auto* exigir = buscar<QPushButton>(janela, "exigir");
    auto* status = buscar<QLabel>(janela, "status");
    auto* lista = buscar<QListWidget>(janela, "produtos");
    conferir(lista->count() == 3, "A lista inicial deve refletir os tres produtos");

    const auto entrada = [&](const char* c, const char* q, const char* d) {
        codigo->setText(QString::fromUtf8(c));
        quantidade->setText(QString::fromUtf8(q));
        deposito->setText(QString::fromUtf8(d));
    };
    entrada("1", "0", "1");
    validar->click();
    conferir(status->text() == "quantidade invalida", "A recusa deve aparecer no status");
    entrada("99", "1", "1");
    validar->click();
    conferir(status->text() == "produto desconhecido", "Texto de produto incorreto");
    entrada("1", "500", "1");
    validar->click();
    conferir(status->text() == "estoque insuficiente", "Texto de saldo incorreto");
    entrada("1", "1", "9");
    validar->click();
    conferir(status->text() == "deposito fechado", "Texto de deposito incorreto");
    entrada("1", "3", "1");
    validar->click();
    conferir(status->text().contains("sobram 45"), "Resultado aprovado incorreto");
    exigir->click();
    conferir(status->text().contains("sobram 45"), "O segundo botao deve funcionar no sucesso");

    const auto conferir_dialogo = [&](const QString& trecho, QPushButton* botao) {
        bool apareceu = false;
        QTimer::singleShot(0, &janela, [&]() {
            auto* dialogo = qobject_cast<QMessageBox*>(QApplication::activeModalWidget());
            conferir(dialogo != nullptr, "O erro deveria abrir QMessageBox");
            apareceu = dialogo->text().contains(trecho);
            dialogo->accept();
        });
        botao->click();
        conferir(apareceu, "O dialogo deve conter a mensagem e os dados do erro");
    };
    entrada("99", "1", "1");
    conferir_dialogo(QString::fromUtf8("Código do produto: 99"), exigir);
    entrada("1", "1", "9");
    conferir_dialogo(QString::fromUtf8("Número do depósito: 9"), exigir);
    entrada("abc", "1", "1");
    conferir_dialogo(QString::fromUtf8("números inteiros válidos"), validar);

    bar::Estoque outro;
    bar::carregar_exemplo(outro);
    outro += std::make_unique<bar::Petisco>("Coxinha", 20, 4, 800);
    bar::Apresentacao& apresentacao = janela;
    apresentacao.apresentar(outro);
    conferir(lista->count() == 4 && lista->item(3)->text().contains("Coxinha"),
             "A interface comum deve redesenhar a colecao recebida");

    // A validacao passa a usar o estoque apresentado: o produto 4 so existe em `outro`.
    entrada("4", "1", "1");
    validar->click();
    conferir(status->text().contains("sobram 19"), "A validacao deve usar o estoque apresentado");

    const int largura_antes = lista->width();
    janela.resize(janela.width() + 120, janela.height() + 80);
    aplicacao.processEvents();
    conferir(lista->width() > largura_antes, "A lista deve acompanhar o redimensionamento");
    if (argc == 2) janela.grab().save(QString::fromUtf8(argv[1]));
    std::cout << "gui: OK\n";
}
