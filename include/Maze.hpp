// Maze.hpp - Declaracao da classe que representa o tabuleiro do labirinto.
// O tabuleiro e imutavel apos a carga: o solver le, mas nao escreve nele.
// Toda escrita de "caminho corrente" acontece no objeto Solution.
#pragma once

#include "Position.hpp"

#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

namespace maze {

// Constantes nomeadas para evitar numeros magicos espalhados pelo codigo.
inline constexpr int kCellOpen    = 1; // celula livre (caminho)
inline constexpr int kCellBlocked = 0; // celula bloqueada (parede)

// Excecao especifica de falhas durante a carga do arquivo. Permite ao main
// tratar erros de leitura separadamente das demais excecoes do programa.
class MazeLoadError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Classe Maze - tabuleiro do labirinto.
//
// Formato do arquivo de entrada esperado por loadFromFile:
//   linha 1:  <linhas> <colunas>
//   demais:   matriz com 1 (livre) ou 0 (parede)
//
// Convencao: a entrada e sempre (0,0) e o objetivo e (linhas-1, colunas-1),
// conforme a definicao classica do problema "Rato no Labirinto".
class Maze {
public:
    // Construtor a partir de uma matriz pronta (util em testes).
    explicit Maze(std::vector<std::vector<int>> grid);

    // Factory: le e valida o tabuleiro a partir de um arquivo texto.
    // Lanca MazeLoadError em qualquer inconsistencia.
    static Maze loadFromFile(const std::filesystem::path& path);

    // Dimensoes do tabuleiro.
    int rows() const noexcept { return rows_; }
    int cols() const noexcept { return cols_; }

    // Verifica se a posicao esta dentro dos limites do tabuleiro.
    bool inBounds(const Position& p) const noexcept;

    // Verifica se a celula esta nos limites E e livre. E o predicado usado
    // pelo solver para decidir se uma direcao candidata pode ser tentada.
    bool isOpen(const Position& p) const noexcept;

    // Acesso direto ao valor da celula. Lanca std::out_of_range se a posicao
    // estiver fora dos limites.
    int at(const Position& p) const;

    // Posicao de partida e posicao-objetivo do labirinto.
    Position start() const noexcept { return Position{0, 0}; }
    Position goal()  const noexcept { return Position{rows_ - 1, cols_ - 1}; }

    // Acesso somente-leitura a matriz interna (util para impressao/debug).
    const std::vector<std::vector<int>>& grid() const noexcept { return grid_; }

private:
    std::vector<std::vector<int>> grid_; // matriz original do labirinto
    int rows_{0};
    int cols_{0};

    // Valida a integridade do tabuleiro carregado. Chamado pelo construtor.
    void validate() const;
};

} // namespace maze
