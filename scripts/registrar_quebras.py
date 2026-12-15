"""Gera os tres erros exigidos em copias temporarias; nao altera o projeto."""
from pathlib import Path
import os
import platform
import re
import shutil
import subprocess
import tempfile


def executar(comando, pasta):
    resultado = subprocess.run(
        comando, cwd=pasta, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
        text=True, encoding='utf-8', errors='replace', timeout=180,
    )
    return resultado.returncode, '$ ' + subprocess.list2cmdline(comando) + '\n' + resultado.stdout


def atualizar_decisao(raiz, destino):
    textos = {n: (destino / nome).read_text(encoding='utf-8').splitlines() for n, nome in [
        (1, '1_sem_automoc.txt'), (2, '2_bases_invertidas.txt'), (3, '3_duas_bases_qt.txt')
    ]}
    erro1 = next(linha for linha in textos[1] if 'undefined reference' in linha and 'vtable' in linha)
    erro2 = next(linha for linha in textos[2] if 'error:' in linha and 'staticMetaObject' in linha)
    aviso3 = next(linha for linha in textos[3] if 'inherits from two QObject subclasses' in linha)
    erro3 = next(linha for linha in textos[3] if 'QObject' in linha and 'ambiguous base' in linha)
    trechos = (
        '<!-- INICIO_LOGS_REAIS -->\n'
        '### Quebra 1: AUTOMOC desligado\n\n'
        'Etapa: ligação. Os fontes compilam, mas faltam as definições geradas pelo moc.\n\n'
        '```text\n' + erro1 + '\n```\n\n'
        'Log completo: `docs/erros/1_sem_automoc.txt`.\n\n'
        '### Quebra 2: interface antes de QWidget\n\n'
        'Etapa: compilação do código gerado pelo moc. A primeira base deixou de ser a base Qt.\n\n'
        '```text\n' + erro2 + '\n```\n\n'
        'Log completo: `docs/erros/2_bases_invertidas.txt`.\n\n'
        '### Quebra 3: duas bases Qt\n\n'
        'O moc avisa que a herança não é suportada; o compilador identifica a base ambígua.\n\n'
        '```text\n' + aviso3 + '\n' + erro3 + '\n```\n\n'
        'Log completo: `docs/erros/3_duas_bases_qt.txt`. O código entregue mantém AUTOMOC ligado e apenas '
        'QWidget como base Qt, antes de Apresentacao. As três alterações existiram somente nas cópias temporárias.\n'
        '<!-- FIM_LOGS_REAIS -->'
    )
    decisao = raiz / 'DECISAO.md'
    if decisao.exists():
        texto = decisao.read_text(encoding='utf-8')
        if '<!-- LOGS_REAIS -->' in texto:
            texto = texto.replace('<!-- LOGS_REAIS -->', trechos)
        elif '<!-- INICIO_LOGS_REAIS -->' in texto:
            texto = re.sub(r'<!-- INICIO_LOGS_REAIS -->.*?<!-- FIM_LOGS_REAIS -->', lambda _: trechos,
                           texto, flags=re.DOTALL)
        decisao.write_text(texto, encoding='utf-8')


def main():
    raiz = Path(__file__).resolve().parents[1]
    destino = raiz / 'docs' / 'erros'
    destino.mkdir(parents=True, exist_ok=True)
    cabecalho = (
        'Registros reais de experimentos em copias temporarias.\n'
        'Projeto original preservado.\n'
        'Sistema: ' + platform.platform() + '\n'
    )
    for programa in [['cmake', '--version'], [os.environ.get('CXX', 'c++'), '--version']]:
        _, texto = executar(programa, raiz)
        cabecalho += texto + '\n'

    with tempfile.TemporaryDirectory(prefix='bar-quebras-') as temporario:
        for numero, nome in [(1, 'sem_automoc'), (2, 'bases_invertidas'), (3, 'duas_bases_qt')]:
            pasta = Path(temporario) / nome
            pasta.mkdir()
            for subpasta in ['include', 'src']:
                shutil.copytree(raiz / subpasta, pasta / subpasta)
            shutil.copy2(raiz / 'CMakeLists.txt', pasta)
            cmake = pasta / 'CMakeLists.txt'
            janela = pasta / 'src/gui/janela_bar.hpp'
            if numero == 1:
                cmake.write_text(cmake.read_text(encoding='utf-8').replace(
                    'set(CMAKE_AUTOMOC ON)', 'set(CMAKE_AUTOMOC OFF)'), encoding='utf-8')
            elif numero == 2:
                janela.write_text(janela.read_text(encoding='utf-8').replace(
                    'public QWidget, public Apresentacao', 'public Apresentacao, public QWidget'), encoding='utf-8')
            else:
                (pasta / 'src/gui/duplo_qt.hpp').write_text(
                    '#pragma once\n#include <QWidget>\n#include <QLabel>\n'
                    'class DuploQt : public QWidget, public QLabel {\n'
                    '    Q_OBJECT\n};\n'
                )
                with cmake.open('a', encoding='utf-8') as arquivo:
                    arquivo.write('\nif(BUILD_GUI)\n'
                                  '    target_sources(bar_gui PRIVATE src/gui/duplo_qt.hpp)\n'
                                  'endif()\n')

            codigo, configuracao = executar(
                ['cmake', '-S', '.', '-B', 'build', '-DBUILD_GUI=ON', '-DBUILD_TESTING=OFF'], pasta)
            if codigo != 0:
                raise RuntimeError('A configuracao deveria funcionar antes da quebra:\n' + configuracao)
            codigo, compilacao = executar(['cmake', '--build', 'build', '--parallel', '2'], pasta)
            if codigo == 0:
                raise RuntimeError('A quebra ' + nome + ' deveria impedir o build')
            marcadores = {
                1: ['vtable', 'JanelaBar'],
                2: ['Apresentacao', 'staticMetaObject'],
                3: ['inherits from two QObject subclasses', 'QObject', 'ambiguous'],
            }
            for marcador in marcadores[numero]:
                if marcador not in compilacao:
                    raise RuntimeError('Faltou a mensagem esperada ' + marcador + ':\n' + compilacao)
            saida = destino / (str(numero) + '_' + nome + '.txt')
            saida.write_text(cabecalho + configuracao + '\n' + compilacao, encoding='utf-8')
            print('Registrado:', saida.name, flush=True)

    atualizar_decisao(raiz, destino)


if __name__ == '__main__':
    main()
