#pragma once
#include <QWidget>

#include "apresentacao.hpp"
#include "estoque.hpp"

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

namespace bar {

class JanelaBar final : public QWidget, public Apresentacao {
    Q_OBJECT

public:
    explicit JanelaBar(QWidget* parent = nullptr);
    void apresentar(const Estoque& estoque) override;

private:
    struct Entrada {
        int codigo;
        int quantidade;
        int deposito;
    };

    bool ler_entrada(Entrada& entrada);
    void validar_baixa();
    void exigir_baixa();
    void mostrar_erro(const EntradaInvalida& erro);
    void mostrar_erro(const DepositoIndisponivel& erro);
    void mostrar_erro_geral(const ErroDoBar& erro);

    Estoque estoque_;
    // Estoque que a lista mostra e sobre o qual as baixas sao validadas. Comeca no estoque da
    // janela; apresentar() o troca, e o estoque apresentado precisa durar mais que a apresentacao.
    const Estoque* exibido_ = &estoque_;
    QLineEdit* codigo_;
    QLineEdit* quantidade_;
    QLineEdit* deposito_;
    QPushButton* validar_;
    QPushButton* exigir_;
    QListWidget* lista_;
    QLabel* status_;
};

}  // namespace bar
