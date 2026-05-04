// Solution.cpp - Representa o caminho corrente sendo construido pelo solver.
// Mantem duas vistas do mesmo estado: uma matriz 0/1 (rapida para verificar
// se uma celula ja foi visitada) e um vetor ordenado das posicoes (util
// para imprimir o caminho na ordem em que foi percorrido).
#include "Solution.hpp"

#include <stdexcept>

namespace maze {

// Cria uma Solution vazia com as mesmas dimensoes do tabuleiro: matriz toda
// zerada (nenhuma celula marcada) e vetor de caminho vazio.
Solution::Solution(int rows, int cols)
    : rows_{rows},
      cols_{cols},
      matrix_(static_cast<std::size_t>(rows), std::vector<int>(static_cast<std::size_t>(cols), 0)) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument{"Solution: dimensoes devem ser positivas."};
    }
}

// mark/unmark sao as duas operacoes-chave do Backtracking: mark e o passo
// de AVANCO (incluir a celula no caminho atual) e unmark e o passo de
// RETROCESSO (remove-la quando a tentativa nao deu certo). Trabalham em O(1).
void Solution::mark(const Position& p)   { matrix_[p.row][p.col] = 1; }
void Solution::unmark(const Position& p) { matrix_[p.row][p.col] = 0; }

// Consulta se a celula faz parte do caminho corrente. E o teste que evita
// que o solver entre em ciclo durante a recursao.
bool Solution::isMarked(const Position& p) const { return matrix_[p.row][p.col] == 1; }

// Imprime a solucao em dois formatos complementares: primeiro a matriz
// inteira (visualizacao espacial do caminho dentro do tabuleiro) e depois
// a sequencia ordenada das posicoes (caminho passo-a-passo da entrada
// ate o objetivo).
void Solution::print(std::ostream& os) const {
    os << "Matriz de solucao (" << rows_ << "x" << cols_ << "):\n";
    for (const auto& row : matrix_) {
        for (int v : row) os << v << ' ';
        os << '\n';
    }
    os << "\nCaminho (em ordem de visita), tamanho = " << path_.size() << ":\n";
    for (std::size_t i = 0; i < path_.size(); ++i) {
        os << "  [" << i << "] (" << path_[i].row << "," << path_[i].col << ")";
        if (i + 1 < path_.size()) os << " ->";
        os << '\n';
    }
}

} // namespace maze
