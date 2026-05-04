// main.cpp - Ponto de entrada do programa.
// Orquestra todo o fluxo: interpreta a linha de comando -> carrega o
// labirinto via Maze::loadFromFile -> cria um solver pela interface
// IMazeSolver -> imprime o resultado. Excecoes sao convertidas em codigos
// de retorno padronizados (0 sucesso, 1 erro de uso, 2 sem caminho, 3
// erro de carga do arquivo).
#include "BacktrackingMazeSolver.hpp"
#include "Maze.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <string_view>

namespace {

// Imprime na tela o texto de ajuda (-h / --help). Tambem aparece quando o
// usuario esquece de informar o arquivo de entrada.
void printUsage(const char* progName) {
    std::cout
        << "Uso: " << progName << " <arquivo_de_entrada> [opcoes]\n\n"
        << "Opcoes:\n"
        << "  -d, --directions <2|4|8>   Numero de direcoes (default: 4)\n"
        << "  -a, --all                  Procurar todas as solucoes\n"
        << "  -h, --help                 Mostra esta mensagem\n\n"
        << "Formato do arquivo de entrada:\n"
        << "  <linhas> <colunas>\n"
        << "  <celula(0,0)> ... <celula(0,colunas-1)>\n"
        << "  ...\n"
        << "Onde 1 = celula livre e 0 = celula bloqueada.\n";
}

// Estrutura simples que agrega os argumentos depois de parseados.
struct CliArgs {
    std::string inputFile;
    maze::DirectionSet directions = maze::DirectionSet::kFour;
    bool findAll = false;
    bool help = false;
};

// Le o vetor argv e devolve uma CliArgs preenchida. Aceita as formas curta
// (-d, -a, -h) e longa (--directions, --all, --help) das opcoes; o unico
// argumento posicional permitido e o caminho do arquivo de entrada.
// Lanca std::runtime_error em qualquer uso invalido para que o main converta
// em codigo de saida 1.
CliArgs parseArgs(int argc, char** argv) {
    CliArgs args;
    for (int i = 1; i < argc; ++i) {
        std::string_view a{argv[i]};
        if (a == "-h" || a == "--help") {
            args.help = true;
        } else if (a == "-a" || a == "--all") {
            args.findAll = true;
        } else if (a == "-d" || a == "--directions") {
            if (i + 1 >= argc) {
                throw std::runtime_error{"--directions requer um valor (2, 4 ou 8)."};
            }
            std::string_view v{argv[++i]};
            if      (v == "2") args.directions = maze::DirectionSet::kTwo;
            else if (v == "4") args.directions = maze::DirectionSet::kFour;
            else if (v == "8") args.directions = maze::DirectionSet::kEight;
            else throw std::runtime_error{"Valor invalido para --directions: " + std::string{v}};
        } else if (!a.empty() && a[0] == '-') {
            throw std::runtime_error{"Opcao desconhecida: " + std::string{a}};
        } else {
            if (!args.inputFile.empty()) {
                throw std::runtime_error{"Apenas um arquivo de entrada e permitido."};
            }
            args.inputFile = a;
        }
    }
    return args;
}

} // namespace

// Funcao principal. Toda a logica esta envelopada em um try/catch para que
// erros de carga (MazeLoadError) e demais excecoes (std::exception) virem
// codigos de retorno limpos para o shell que chamou o programa.
int main(int argc, char** argv) {
    try {
        const CliArgs args = parseArgs(argc, argv);

        if (args.help || args.inputFile.empty()) {
            printUsage(argv[0]);
            return args.help ? 0 : 1;
        }

        // Carrega e valida o tabuleiro a partir do arquivo informado.
        const maze::Maze board = maze::Maze::loadFromFile(args.inputFile);
        std::cout << "Labirinto carregado: " << board.rows()
                  << "x" << board.cols() << "\n\n";

        // Cria o solver via interface (Dependency Inversion: o main nao
        // conhece a classe concreta - so o tipo IMazeSolver).
        std::unique_ptr<maze::IMazeSolver> solver =
            std::make_unique<maze::BacktrackingMazeSolver>(args.directions);

        // Modo "todas as solucoes": enumera tudo e imprime cada uma.
        if (args.findAll) {
            const auto solutions = solver->solveAll(board);
            std::cout << "Total de solucoes encontradas: " << solutions.size() << "\n\n";
            for (std::size_t i = 0; i < solutions.size(); ++i) {
                std::cout << "===== Solucao " << (i + 1) << " =====\n";
                solutions[i].print(std::cout);
                std::cout << "\n";
            }
            return solutions.empty() ? 2 : 0;
        }

        // Modo padrao: tenta encontrar a primeira solucao.
        const auto maybe = solver->solve(board);
        if (!maybe) {
            std::cout << "Nenhum caminho encontrado da entrada (0,0) ate ("
                      << board.rows() - 1 << "," << board.cols() - 1 << ").\n";
            return 2;
        }
        std::cout << "Solucao encontrada:\n";
        maybe->print(std::cout);
        return 0;

    } catch (const maze::MazeLoadError& e) {
        std::cerr << "[ERRO de carga] " << e.what() << '\n';
        return 3;
    } catch (const std::exception& e) {
        std::cerr << "[ERRO] " << e.what() << '\n';
        return 1;
    }
}
