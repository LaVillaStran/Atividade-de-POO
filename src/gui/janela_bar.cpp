#include "janela_bar.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>

#include <string>

#include "exemplo.hpp"

namespace bar {

JanelaBar::JanelaBar(QWidget* parent)
    : QWidget(parent),
      codigo_(new QLineEdit(this)),
      quantidade_(new QLineEdit(this)),
      deposito_(new QLineEdit(this)),
      validar_(new QPushButton(tr("Validar baixa"), this)),
      exigir_(new QPushButton(tr("Exigir baixa"), this)),
      lista_(new QListWidget(this)),
      status_(new QLabel(tr("Informe código, quantidade e depósito. O depósito 9 está fechado."), this)) {
    setWindowTitle(tr("Estoque do Bar - Unidade III"));
    resize(860, 420);
    setMinimumSize(600, 300);

    codigo_->setObjectName("codigo");
    quantidade_->setObjectName("quantidade");
    deposito_->setObjectName("deposito");
    validar_->setObjectName("validar");
    exigir_->setObjectName("exigir");
    lista_->setObjectName("produtos");
    status_->setObjectName("status");

    codigo_->setPlaceholderText(tr("Código do produto"));
    quantidade_->setPlaceholderText(tr("Quantidade"));
    deposito_->setPlaceholderText(tr("Depósito"));
    codigo_->setAccessibleName(tr("Código do produto"));
    quantidade_->setAccessibleName(tr("Quantidade"));
    deposito_->setAccessibleName(tr("Depósito"));
    lista_->setAccessibleName(tr("Produtos do estoque"));
    status_->setAccessibleName(tr("Resultado da validação"));
    validar_->setToolTip(tr("Simula a baixa e mostra o resultado no status, sem alterar o estoque."));
    exigir_->setToolTip(tr("Simula a baixa; uma recusa do núcleo abre um diálogo de erro."));
    status_->setWordWrap(true);
    lista_->setAlternatingRowColors(true);

    auto* principal = new QVBoxLayout(this);
    auto* campos = new QHBoxLayout;
    campos->addWidget(codigo_);
    campos->addWidget(quantidade_);
    campos->addWidget(deposito_);
    auto* acoes = new QHBoxLayout;
    acoes->addWidget(validar_);
    acoes->addWidget(exigir_);
    principal->addLayout(campos);
    principal->addLayout(acoes);
    principal->addWidget(lista_, 1);
    principal->addWidget(status_);

    connect(validar_, &QPushButton::clicked, this, &JanelaBar::validar_baixa);
    connect(exigir_, &QPushButton::clicked, this, &JanelaBar::exigir_baixa);

    carregar_exemplo(estoque_);
    apresentar(estoque_);
}

void JanelaBar::apresentar(const Estoque& estoque) {
    exibido_ = &estoque;
    lista_->clear();
    std::size_t codigo = 1;
    const Colecao<Produto>& produtos = estoque.itens();
    for (const auto& produto : produtos) {
        lista_->addItem(QString::fromStdString(std::to_string(codigo) + " - " + produto->rotulo()));
        ++codigo;
    }
}

bool JanelaBar::ler_entrada(Entrada& entrada) {
    bool codigo_valido = false;
    bool quantidade_valida = false;
    bool deposito_valido = false;
    entrada.codigo = codigo_->text().toInt(&codigo_valido);
    entrada.quantidade = quantidade_->text().toInt(&quantidade_valida);
    entrada.deposito = deposito_->text().toInt(&deposito_valido);
    if (codigo_valido && quantidade_valida && deposito_valido) return true;

    const QString mensagem = tr("Preencha os três campos com números inteiros válidos.");
    status_->setText(mensagem);
    QMessageBox::warning(this, tr("Entrada inválida"), mensagem);
    return false;
}

void JanelaBar::validar_baixa() {
    Entrada entrada{};
    if (!ler_entrada(entrada)) return;
    const ResultadoBaixa resultado = exibido_->interpretar_baixa(
        entrada.codigo, entrada.quantidade, entrada.deposito);
    if (const auto* motivo = std::get_if<MotivoRecusa>(&resultado)) {
        status_->setText(QString::fromStdString(std::string(descrever(*motivo))));
    } else {
        status_->setText(QString::fromStdString(descrever(std::get<BaixaAprovada>(resultado))));
    }
}

void JanelaBar::exigir_baixa() {
    Entrada entrada{};
    if (!ler_entrada(entrada)) return;
    try {
        const BaixaAprovada baixa = exibido_->exigir_baixa(
            entrada.codigo, entrada.quantidade, entrada.deposito);
        status_->setText(QString::fromStdString(descrever(baixa)));
    } catch (const EntradaInvalida& erro) {
        mostrar_erro(erro);
    } catch (const DepositoIndisponivel& erro) {
        mostrar_erro(erro);
    } catch (const ErroDoBar& erro) {
        mostrar_erro_geral(erro);
    }
}

void JanelaBar::mostrar_erro(const EntradaInvalida& erro) {
    const QString mensagem = QString::fromStdString(erro.what()) +
        tr("\nCódigo do produto: %1\nMotivo: %2")
            .arg(erro.codigo())
            .arg(QString::fromStdString(std::string(descrever(erro.motivo()))));
    status_->setText(QString::fromStdString(std::string(descrever(erro.motivo()))));
    QMessageBox::warning(this, tr("Baixa recusada"), mensagem);
}

void JanelaBar::mostrar_erro(const DepositoIndisponivel& erro) {
    const QString mensagem = QString::fromStdString(erro.what()) +
        tr("\nNúmero do depósito: %1").arg(erro.deposito());
    status_->setText(QString::fromStdString(std::string(descrever(MotivoRecusa::deposito_fechado))));
    QMessageBox::warning(this, tr("Depósito indisponível"), mensagem);
}

void JanelaBar::mostrar_erro_geral(const ErroDoBar& erro) {
    const QString mensagem = QString::fromStdString(erro.what());
    status_->setText(mensagem);
    QMessageBox::warning(this, tr("Erro no estoque"), mensagem);
}

}  // namespace bar
