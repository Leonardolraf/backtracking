// Maze.cpp - Carrega e consulta o tabuleiro do labirinto.
// Responsabilidade unica: ler o arquivo de entrada, validar e expor a matriz.
// NUNCA executa busca - quem resolve o labirinto e o BacktrackingMazeSolver.
#include "Maze.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace maze {

// Constroi um Maze a partir de uma matriz ja existente (usado por loadFromFile
// e tambem util em testes unitarios). Calcula linhas/colunas automaticamente
// a partir das dimensoes do vetor recebido e valida a consistencia ao final.
Maze::Maze(std::vector<std::vector<int>> grid)
    : grid_{std::move(grid)} {
    rows_ = static_cast<int>(grid_.size());
    cols_ = rows_ > 0 ? static_cast<int>(grid_[0].size()) : 0;
    validate();
}

// Le o tabuleiro de um arquivo texto e retorna um objeto Maze pronto para uso.
//
// Formato esperado:
//   linha 1: <linhas> <colunas>
//   linhas seguintes: matriz com 1 (livre) ou 0 (parede)
//
// Lanca MazeLoadError em qualquer inconsistencia (arquivo nao existe,
// cabecalho corrompido, dimensoes invalidas, valores fora de {0,1}, etc.).
// Esta e a porta de entrada do programa: tudo que vier daqui ja esta validado.
Maze Maze::loadFromFile(const std::filesystem::path& path) {
    if (!std::filesystem::exists(path)) {
        throw MazeLoadError{"Arquivo nao encontrado: " + path.string()};
    }
    std::ifstream in{path};
    if (!in) {
        throw MazeLoadError{"Falha ao abrir arquivo: " + path.string()};
    }

    int rows = 0;
    int cols = 0;
    if (!(in >> rows >> cols)) {
        throw MazeLoadError{"Cabecalho invalido: esperado <linhas> <colunas>."};
    }
    if (rows <= 0 || cols <= 0) {
        throw MazeLoadError{"Dimensoes devem ser positivas (recebido: "
                            + std::to_string(rows) + "x"
                            + std::to_string(cols) + ")."};
    }

    std::vector<std::vector<int>> grid(rows, std::vector<int>(cols, 0));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int value;
            if (!(in >> value)) {
                std::ostringstream oss;
                oss << "Faltam valores: posicao (" << r << "," << c << ").";
                throw MazeLoadError{oss.str()};
            }
            if (value != kCellOpen && value != kCellBlocked) {
                std::ostringstream oss;
                oss << "Valor invalido em (" << r << "," << c << "): " << value
                    << " (esperado 0 ou 1).";
                throw MazeLoadError{oss.str()};
            }
            grid[r][c] = value;
        }
    }
    return Maze{std::move(grid)};
}

// Verifica se a posicao esta dentro dos limites do tabuleiro.
// Usada pelo solver antes de cada tentativa de movimento.
bool Maze::inBounds(const Position& p) const noexcept {
    return p.row >= 0 && p.row < rows_ && p.col >= 0 && p.col < cols_;
}

// Verifica se a celula esta dentro dos limites E e livre (1). E o "passa
// nao passa" do criterio de validade da escolha parcial no Backtracking.
bool Maze::isOpen(const Position& p) const noexcept {
    return inBounds(p) && grid_[p.row][p.col] == kCellOpen;
}

// Acesso direto ao valor de uma celula. Lanca std::out_of_range se a posicao
// estiver fora dos limites - protege contra indexacao incorreta.
int Maze::at(const Position& p) const {
    if (!inBounds(p)) {
        throw std::out_of_range{"Posicao fora do tabuleiro."};
    }
    return grid_[p.row][p.col];
}

// Funcao auxiliar privada que confirma a integridade do tabuleiro carregado.
// E chamada pelo construtor para garantir que nenhum Maze invalido circule
// pelo programa: dimensoes positivas, todas as linhas com o mesmo tamanho,
// e celulas contendo apenas 0 ou 1.
void Maze::validate() const {
    if (rows_ <= 0 || cols_ <= 0) {
        throw MazeLoadError{"Tabuleiro vazio."};
    }
    for (const auto& row : grid_) {
        if (static_cast<int>(row.size()) != cols_) {
            throw MazeLoadError{"Linhas de tamanho inconsistente."};
        }
        for (int v : row) {
            if (v != kCellOpen && v != kCellBlocked) {
                throw MazeLoadError{"Valor invalido na matriz (esperado 0/1)."};
            }
        }
    }
}

} // namespace maze
