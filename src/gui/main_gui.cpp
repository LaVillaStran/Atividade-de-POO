#include <QApplication>

#include "janela_bar.hpp"

int main(int argc, char* argv[]) {
    QApplication aplicacao(argc, argv);
    bar::JanelaBar janela;
    janela.show();
    return aplicacao.exec();
}
